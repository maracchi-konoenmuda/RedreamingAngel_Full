/* character.c: reads a character's file or an outfit's, and checks what could lead out of it.
 * In:     a .character file, and an .outfit file that goes with it; form.h says how they are laid out
 * Out:    her bones, textures, materials, parts, face shapes and clips, and how she is driven; the same of her in the other outfit
 * Test:   tests/5_play/test_dance.c */
#include "bone_name.h"
#include "character_inside.h"
#include <stdlib.h>
#include <string.h>

/* The file holds these as they are. */
_Static_assert(sizeof(struct file_bone) == 108 && sizeof(struct file_texture) == 84, "as in the file");
_Static_assert(sizeof(struct file_material) == 876 && sizeof(struct stuff) == 128 && offsetof(struct file_material, stuffs) == 180, "as in the file");
_Static_assert(sizeof(struct vertex) == 92 && sizeof(struct file_joint) == 52 && sizeof(struct file_patch) == 12, "as in the file");
_Static_assert(sizeof(struct file_part) == 112 && sizeof(struct file_shape) == 72 && sizeof(struct file_shift) == 16, "as in the file");

enum { LARGEST_TEXTURE = 16384, MOST_MIPS = 15 };    /* pixels, what graphics cards allow; so often it can be halved down to 1, itself counted */

static bool read_bones(struct character *c, struct reader *r)
{
    if (!(c->bones = take(r, c->bone_count, sizeof *c->bones, "the bones"))) return false;
    for (uint32_t i = 0; i < c->bone_count; i++)
        if (!ends(c->bones[i].name, NAME_ROOM) || c->bones[i].parent < -1 || c->bones[i].parent >= (int32_t)i)
            return refuse(r->why, "bone %u hangs from a bone that does not come before it.", i);
    return true;
}

bool texture_is_packed(uint32_t format) { return format == PACKED_LINEAR || format == PACKED_SRGB || format == PACKED_BRIGHT; }

static uint64_t size_of_texture(const struct file_texture *t)    /* 0 if there can be no such texture */
{
    bool packed = texture_is_packed(t->format);
    if (!packed && t->format != COLORS_LINEAR && t->format != COLORS_SRGB) return 0;
    if (!t->width || !t->height || t->width > LARGEST_TEXTURE || t->height > LARGEST_TEXTURE || (packed && (t->width % 4 || t->height % 4))) return 0;
    if (!t->mips || t->mips > MOST_MIPS || !(max(t->width, t->height) >> (t->mips - 1))) return 0;
    uint64_t size = 0;
    for (uint32_t mip = 0; mip < t->mips; mip++) {
        uint64_t width = max(t->width >> mip, 1), height = max(t->height >> mip, 1);
        size += packed ? (width + 3) / 4 * ((height + 3) / 4) * 16 : width * height * 4;
    }
    return size;
}

static bool read_textures(struct character *c, struct reader *r)
{
    for (uint32_t i = 0; i < c->texture_count; i++) {
        c->textures[i].in_default = c->defaults ? c->textures_in_default[i] : -1;
        if (c->textures[i].in_default >= 0) {
            c->textures[i].head = c->defaults->textures[c->textures[i].in_default].head;
            c->textures[i].bytes = c->defaults->textures[c->textures[i].in_default].bytes;
            continue;
        }
        const struct file_texture *head = c->textures[i].head = take(r, 1, sizeof *head, "a texture");
        if (!head) return false;
        if (!head->size || size_of_texture(head) != head->size) return refuse(r->why, "texture %u is of no kind or size that can be.", i);
        if (!(c->textures[i].bytes = take(r, ((size_t)head->size + 3) / 4, 4, "a texture"))) return false;
    }
    return true;
}

static bool no_texture(const struct character *c, int32_t texture) { return texture < 0 || (uint32_t)texture >= c->texture_count; }

/* A drawn look needs its three textures, but not every stuff has a matcap; a face and eyes need the face's map. */
static bool lacks_texture(const struct character *c, const struct file_material *m)
{
    if ((m->texture != -1 && no_texture(c, m->texture)) || (m->look == LOOK_EYES && no_texture(c, m->eye_colors))) return true;
    if ((m->look == LOOK_FACE || m->look == LOOK_EYES) && no_texture(c, m->face_map)) return true;
    if (m->look != LOOK_DRAWN) return false;
    for (int i = 0; i < STUFFS; i++) if (m->matcaps[i] != -1 && no_texture(c, m->matcaps[i])) return true;
    return no_texture(c, m->normals) || no_texture(c, m->made_of) || no_texture(c, m->finish);
}

static bool read_materials(struct character *c, struct reader *r)
{
    if (!(c->materials = take(r, c->material_count, sizeof *c->materials, "the materials"))) return false;
    for (uint32_t i = 0; i < c->material_count; i++) {
        const struct file_material *m = &c->materials[i];
        if (m->look >= LOOKS) return refuse(r->why, "material %u is drawn in a way that is not known.", i);
        if (lacks_texture(c, m)) return refuse(r->why, "material %u has a texture that is not there.", i);
    }
    return true;
}

static bool read_part(const struct character *c, struct part *part, struct reader *r)
{
    const struct file_part *head = part->head = take(r, 1, sizeof *head, "a part");
    if (!head) return false;
    if (!ends(head->name, NAME_ROOM)) return refuse(r->why, "a part has no proper name.");
    part->shown = head->shown == PART_SHOWN;
    if (head->head != NO_BONE && head->head >= c->bone_count) return refuse(r->why, "part %s belongs to a head that is not there.", head->name);
    if (!(part->vertices = take(r, head->vertices, sizeof *part->vertices, "a part"))
        || !(part->joints = take(r, head->joints, sizeof *part->joints, "a part"))
        || !(part->indices = take(r, head->indices, sizeof *part->indices, "a part"))
        || !(part->patches = take(r, head->patches, sizeof *part->patches, "a part"))) return false;
    for (uint32_t i = 0; i < head->joints; i++)
        if (part->joints[i].bone >= c->bone_count) return refuse(r->why, "part %s hangs on a bone that is not there.", head->name);
    for (uint32_t i = 0; i < head->vertices; i++)
        for (int k = 0; k < 4; k++)
            if (part->vertices[i].joints.of[k] >= head->joints) return refuse(r->why, "part %s has a corner that hangs on nothing.", head->name);
    for (uint32_t i = 0; i < head->indices; i++)
        if (part->indices[i] >= head->vertices) return refuse(r->why, "part %s has a triangle with a corner that is not there.", head->name);
    for (uint32_t i = 0; i < head->patches; i++)
        if (part->patches[i].first > head->indices || part->patches[i].count > head->indices - part->patches[i].first)
            return refuse(r->why, "part %s has triangles that are not there.", head->name);
    return true;
}

static bool read_shape(const struct character *c, struct shape *shape, struct reader *r)
{
    const struct file_shape *head = shape->head = take(r, 1, sizeof *head, "a shape");
    if (!head) return false;
    if (head->part >= c->part_count) return refuse(r->why, "a shape is of a part that is not there.");
    if (!(shape->shifts = take(r, head->shifts, sizeof *shape->shifts, "a shape"))) return false;
    for (uint32_t i = 0; i < head->shifts; i++)
        if (shape->shifts[i].vertex >= c->parts[head->part].head->vertices) return refuse(r->why, "a shape moves what is not there.");
    return true;
}

bool character_read_body(struct character *c, struct reader *r)
{
    const uint32_t *counts = take(r, COUNTS, sizeof *counts, "its first numbers");
    if (!counts) return false;
    for (int i = 0; i < COUNTS; i++) if (counts[i] > MOST_THINGS) return refuse(r->why, "it claims to hold more than any character has.");
    c->bone_count = counts[0];
    c->texture_count = counts[1];
    c->material_count = counts[2];
    c->part_count = counts[3];
    c->shape_count = counts[4];
    c->clip_count = counts[5];
    c->cloth_count = counts[6];
    if (!c->bone_count) return refuse(r->why, "she has no bones.");
    c->textures = calloc((size_t)c->texture_count + 1, sizeof *c->textures);
    c->parts = calloc((size_t)c->part_count + 1, sizeof *c->parts);
    c->shapes = calloc((size_t)c->shape_count + 1, sizeof *c->shapes);
    c->clips = calloc((size_t)c->clip_count + 1, sizeof *c->clips);
    if (!c->textures || !c->parts || !c->shapes || !c->clips) return refuse(r->why, "there is no memory for it.");

    if (c->defaults && !outfit_read_shared(c, r)) return false;
    if (!read_bones(c, r) || !read_textures(c, r) || !read_materials(c, r)) return false;
    for (uint32_t i = 0; i < c->part_count; i++) if (!read_part(c, &c->parts[i], r)) return false;
    for (uint32_t i = 0; i < c->shape_count; i++) if (!read_shape(c, &c->shapes[i], r)) return false;
    return true;
}

static bool read_clip(struct character *c, uint32_t number, struct reader *r)
{
    const struct file_clip *head = take(r, 1, sizeof *head, "a clip");
    if (!head) return false;
    if (!ends(head->name, sizeof head->name)) return refuse(r->why, "a clip has no proper name.");
    char what[CALLED_ROOM];
    clip_call(what, head->name);
    struct clip *clip = &c->clips[number];
    *clip = (struct clip){ .head = head, .frames = head->frames, .rate = head->rate, .length = head->length, .goes_round = head->goes_round != 0,
                           .leaves_outfit = head->leaves_outfit != 0 };
    if (!clip_read_tracks(clip, head->tracks, c->bone_count, c->shape_count, what, r)) return false;

    if (!c->defaults) {
        if (head->use == CLIP_STAND && !c->stands) c->stands = clip;
        return true;
    }
    int32_t like = c->clips_in_default[number];
    if (like < 0) return true;
    const struct clip *in_default = &c->defaults->clips[like];
    if (strcmp(head->name, in_default->head->name) || head->use != in_default->head->use || head->goes_round != in_default->head->goes_round)
        return refuse(r->why, "%s is not that of the default outfit.", what);
    if (in_default == c->defaults->stands) c->stands = clip;
    if (head->use != CLIP_STAND && !clip_is_as_long(clip, in_default)) return true;    /* a movement of its own */
    return outfit_join_clip(c, clip, in_default, what, r->why);
}

static bool check_states(const struct character *c, char *why)
{
    const struct rest *rest = &c->rest, *in_default = c->defaults ? &c->defaults->rest : NULL;
    bool stands = false, same = !in_default || in_default->state_count == rest->state_count;
    for (uint32_t i = 0; same && in_default && i < rest->state_count; i++) same = !strcmp(rest->states[i]->name, in_default->states[i]->name);
    if (!same) return refuse(why, "she has other states in this outfit than in the default one.");    /* she can change while she is driven */
    for (uint32_t i = 0; i < rest->state_count; i++) {
        const struct file_state *state = rest->states[i];
        if (state->clip >= c->clip_count) return refuse(why, "state %s has a clip that is not there.", state->name);
        if (state->kind >= STATE_KINDS || state->pace >= PACES || !state->frames || state->frames > c->clips[state->clip].frames)
            return refuse(why, "state %s makes no sense.", state->name);
        if (state->kind != STATE_STANDS) continue;
        if (&c->clips[state->clip] != c->stands) return refuse(why, "state %s has another clip than the one in which she stands.", state->name);    /* or she would leap as she sets out */
        stands = true;
    }
    for (int i = 0; rest->state_count && i < _countof(rest->steps->bones); i++) {
        int32_t bone = rest->steps->bones[i];
        if (bone < 0 || (uint32_t)bone >= c->bone_count) return refuse(why, "a leg has a bone that is not there.");
        if (c->bones[bone].parent < 0) return refuse(why, "a leg hangs on nothing.");
    }
    return stands || !rest->state_count || refuse(why, "she has no state in which she stands.");
}

static bool check_moves(const struct rest *rest, char *why)
{
    for (uint32_t i = 0; i < rest->move_count; i++) {
        const struct file_move *move = &rest->moves[i];
        if (move->from >= rest->state_count || move->to >= rest->state_count) return refuse(why, "a move goes from or to a state that is not there.");
        if (move->first > move->last || move->last >= rest->states[move->from]->frames || !(move->fades > 0) || !isfinite(move->begins) || !isfinite(move->begins_by))
            return refuse(why, "a move from state %s makes no sense.", rest->states[move->from]->name);
    }
    return true;
}

static bool read_character(struct character *c, struct reader *r)
{
    c->name = take(r, 2, NAME_ROOM, "its name");
    if (!c->name) return false;
    if (!ends(c->name, NAME_ROOM) || !ends(c->name + NAME_ROOM, NAME_ROOM)) return refuse(r->why, "she has no proper name.");
    if (c->defaults) {
        const uint32_t *goes_with = take(r, 1, sizeof *goes_with, "its first numbers");
        if (!goes_with) return false;
        if (*goes_with != checksum_in_head(c->defaults->file) || strcmp(c->name, c->defaults->name))
            return refuse(r->why, "it was not made together with the file of her default outfit.");
    }
    if (!character_read_body(c, r)) return false;
    for (uint32_t i = 0; i < c->clip_count; i++) if (!read_clip(c, i, r)) return false;
    if (!c->stands) return refuse(r->why, "it holds no clip in which she stands.");
    return rest_read(&c->rest, c->cloth_count, 0, NULL, r) && rest_ends(r) && cloths_check(c, r->why) && check_states(c, r->why) && check_moves(&c->rest, r->why);
}

static bool open_either(const wchar_t *path, const struct character *defaults, struct character *c, char *why)
{
    struct reader r = { .why = why };
    *c = (struct character){ .defaults = defaults, .file = file_open(path, defaults ? &OUTFIT_FILE : &CHARACTER_FILE, &r) };
    if (c->file && read_character(c, &r)) return true;
    character_close(c);
    return false;
}

bool character_open(const wchar_t *path, struct character *c, char why[REASON_ROOM]) { return open_either(path, NULL, c, why); }

bool character_open_without(const wchar_t *path, const char *takes_off, struct character *c, char why[REASON_ROOM])
{
    if (!character_open(path, c, why)) return false;
    bool any = !*takes_off;
    for (uint32_t i = 0; i < c->part_count; i++) {
        struct part *part = &c->parts[i];
        if (!part->shown || !name_fits(part->head->name, takes_off)) continue;
        part->shown = false;
        any = true;
    }
    if (any) return true;
    character_close(c);
    return refuse(why, "she wears nothing called \"%s\", which a line \"takes-off\" names.", takes_off);
}

bool character_open_outfit(const wchar_t *path, const struct character *defaults, struct character *c, char why[REASON_ROOM])
{
    return open_either(path, defaults, c, why);
}

void character_close(struct character *c)
{
    free(c->textures);
    free(c->parts);
    free(c->shapes);
    for (uint32_t i = 0; c->clips && i < c->clip_count; i++) clip_free(&c->clips[i]);
    free(c->clips);
    free(c->bones_here);
    free(c->shapes_here);
    rest_free(&c->rest);
    file_close(c->file);
    *c = (struct character){ 0 };
}

int character_bone_of_body(const struct character *c, const char *name)
{
    for (uint32_t i = 0; i < c->bone_count; i++) { const char *is = name_on_body(c->bones[i].name); if (is && !strcmp(is, name)) return (int)i; }
    return -1;
}
