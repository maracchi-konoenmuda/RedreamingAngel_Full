/* put_on.c: puts together the bytes of an outfit's file: the character's own things, with one part changed for the new clothes.
 * In:     a character in her default outfit, what the text of the clothes says, their shape and their textures
 * Out:    the file. All of hers that is not changed is the same in it, bit by bit, or is named as hers
 * Test:   tests/0_dress/test_dress.c */
#include "put_on.h"
#include "memory.h"
#include <string.h>

/* ---- What the text says of her ---- */

static bool find_part(const struct character *her, const char *name, uint32_t *part, char *why)
{
    for (*part = 0; *part < her->part_count; ++*part) if (!strcmp(her->parts[*part].head->name, name)) return true;
    return refuse(why, "she has no part called \"%s\".", name);
}

/* The one material of the part, which the new textures go into. Nothing else of hers may be drawn by it, or that would change too. */
static bool find_material(const struct character *her, struct place_of_clothes *place, char *why)
{
    const struct part *part = &her->parts[place->part];
    if (!part->head->patches) return refuse(why, "nothing is seen of the part \"%s\", so nothing can take its place.", part->head->name);
    place->material = part->patches[0].material;
    for (uint32_t i = 0; i < part->head->patches; i++)
        if (part->patches[i].material != place->material || place->material >= her->material_count) return refuse(why, "the part \"%s\" is not of one material alone.", part->head->name);
    const struct file_material *m = &her->materials[place->material];
    if (m->look != LOOK_DRAWN) return refuse(why, "the part \"%s\" is drawn without normals, made-of and finish, so new ones would not be seen.", part->head->name);
    for (uint32_t p = 0; p < her->part_count; p++) for (uint32_t i = 0; !place->goes[p] && i < her->parts[p].head->patches; i++)
        if (her->parts[p].patches[i].material == place->material) return refuse(why, "the part \"%s\" is drawn by the same material as \"%s\", and would change with it.", her->parts[p].head->name, part->head->name);
    return true;
}

bool put_on_find(const struct character *her, const struct clothes_text *text, struct place_of_clothes *place, char why[REASON_ROOM])
{
    *place = (struct place_of_clothes){ 0 };
    if (!find_part(her, text->instead_of, &place->part, why)) return false;
    place->goes[place->part] = true;
    for (int i = 0; i < text->left_off_count; i++) {
        uint32_t part;
        if (!find_part(her, text->leaves_off[i], &part, why)) return false;
        if (place->goes[part]) return refuse(why, "\"%s\" is named twice among what goes.", text->leaves_off[i]);
        place->goes[part] = true;
    }
    for (uint32_t i = 0; i < her->shape_count; i++)
        if (place->goes[her->shapes[i].head->part]) return refuse(why, "the part \"%s\" cannot go: the shape \"%s\" of her face moves it.", her->parts[her->shapes[i].head->part].head->name, her->shapes[i].head->name);
    return find_material(her, place, why);
}

/* ---- The file ---- */

static void put(struct bytes *b, const void *from, size_t size) { if (!bytes_put(b, from, size)) stop_for_memory(); }
static void put_number(struct bytes *b, uint32_t number) { put(b, &number, sizeof number); }

/* Of so many things, that each is the one of the same number in her default outfit; and then so many new ones. */
static void put_shared(struct bytes *b, uint32_t shared, uint32_t of_its_own)
{
    for (uint32_t i = 0; i < shared; i++) put_number(b, i);
    for (uint32_t i = 0; i < of_its_own; i++) put_number(b, UINT32_MAX);
}

static void put_textures(struct bytes *b, const struct picture pictures[CLOTHES_PICTURES])
{
    static const uint8_t NOTHING[4] = { 0 };
    for (int i = 0; i < CLOTHES_PICTURES; i++) {
        put(b, &pictures[i].head, sizeof pictures[i].head);
        put(b, pictures[i].bytes, pictures[i].head.size);
        put(b, NOTHING, (4 - pictures[i].head.size % 4) % 4);
    }
}

static void put_materials(struct bytes *b, const struct character *her, uint32_t changed)
{
    for (uint32_t i = 0; i < her->material_count; i++) {
        struct file_material m = her->materials[i];
        if (i == changed) {
            const int32_t first = (int32_t)her->texture_count;    /* the new ones stand behind hers */
            m.texture = first;
            m.normals = first + FILE_NORMALS - FILE_COLORS;
            m.made_of = first + FILE_MADE_OF - FILE_COLORS;
            m.finish = first + FILE_FINISH - FILE_COLORS;
        }
        put(b, &m, sizeof m);
    }
}

static void put_part(struct bytes *b, const struct part *part)    /* as it is */
{
    const struct file_part *head = part->head;
    put(b, head, sizeof *head);
    put(b, part->vertices, head->vertices * sizeof *part->vertices);
    put(b, part->joints, head->joints * sizeof *part->joints);
    put(b, part->indices, head->indices * sizeof *part->indices);
    put(b, part->patches, head->patches * sizeof *part->patches);
}

static void put_parts(struct bytes *b, const struct character *her, const struct place_of_clothes *place, const struct mesh *mesh)
{
    for (uint32_t i = 0; i < her->part_count; i++) {
        if (i == place->part) {
            struct file_part head = *her->parts[i].head;
            const struct file_patch all = { 0, mesh->index_count, place->material };
            head.vertices = mesh->vertex_count;
            head.indices = mesh->index_count;
            head.patches = 1;
            put_part(b, &(struct part){ .head = &head, .vertices = mesh->vertices, .joints = her->parts[i].joints, .indices = mesh->indices, .patches = &all });
        } else if (!place->goes[i]) put_part(b, &her->parts[i]);
    }
}

static void put_shapes(struct bytes *b, const struct character *her, const struct place_of_clothes *place)
{
    for (uint32_t i = 0; i < her->shape_count; i++) {
        struct file_shape head = *her->shapes[i].head;
        const uint32_t was = head.part;
        for (uint32_t p = 0; p < was; p++) head.part -= place->goes[p] && p != place->part;
        put(b, &head, sizeof head);
        put(b, her->shapes[i].shifts, head.shifts * sizeof *her->shapes[i].shifts);
    }
}

void put_on(const struct character *her, const char *outfit, const struct place_of_clothes *place, const struct mesh *mesh, const struct picture pictures[CLOTHES_PICTURES], struct bytes *b)
{
    char name[NAME_ROOM] = "";
    uint32_t parts = 0;
    strcpy_s(name, sizeof name, outfit);
    for (uint32_t i = 0; i < her->part_count; i++) parts += !place->goes[i] || i == place->part;
    put(b, her->name, NAME_ROOM);
    put(b, name, sizeof name);
    put_number(b, checksum_in_head(her->file));
    const uint32_t counts[] = { her->bone_count, her->texture_count + CLOTHES_PICTURES, her->material_count, parts, her->shape_count, her->clip_count, her->cloth_count };
    put(b, counts, sizeof counts);
    put_shared(b, her->bone_count, 0);
    put_shared(b, her->texture_count, CLOTHES_PICTURES);
    put_shared(b, her->shape_count, 0);
    put_shared(b, her->clip_count, 0);
    put(b, her->bones, her->bone_count * sizeof *her->bones);
    put_textures(b, pictures);
    put_materials(b, her, place->material);
    put_parts(b, her, place, mesh);
    put_shapes(b, her, place);
    for (uint32_t i = 0; i < her->clip_count; i++) {
        struct file_clip head = *her->clips[i].head;
        head.tracks = 0;    /* it moves nothing but what the default outfit's moves */
        put(b, &head, sizeof head);
    }
    const uint8_t *rest = (const uint8_t *)her->rest.swing, *end = her->file + ((const struct file_head *)her->file)->length;
    put(b, rest, (size_t)(end - rest));    /* for swinging, looking and driving: no number in there changes, as bones and clips keep theirs */
}
