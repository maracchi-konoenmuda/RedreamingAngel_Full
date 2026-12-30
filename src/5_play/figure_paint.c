/* figure_paint.c: what characters are painted with, on the graphics card: their materials and textures, with the game's own colors and with the cleaned ones.
 * In:     characters
 * Out:    of each material that is seen its numbers and its sets of textures
 * Test:   tests/5_play/test_look.c */
#include "figure_inside.h"
#include "cleaned.h"
#include "report.h"
#include <stdlib.h>
#include <string.h>

_Static_assert(COLORS_LINEAR == DXGI_FORMAT_R8G8B8A8_UNORM && COLORS_SRGB == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB && PACKED_BRIGHT == DXGI_FORMAT_BC6H_UF16
               && PACKED_LINEAR == DXGI_FORMAT_BC7_UNORM && PACKED_SRGB == DXGI_FORMAT_BC7_UNORM_SRGB, "a character's file has Direct3D's numbers");
_Static_assert(TEXTURES_OF_MATERIAL == GPU_TEXTURES, "as many as the shaders get");

static int white, clear;

bool figure_shows(const struct character *her, const struct part *part, const struct file_patch *patch)
{
    return part->shown && patch->material < her->material_count && patch->count;
}

static int take_texture(struct figure *f, int32_t number, int if_none)
{
    if (number < 0) return if_none;
    if (f->textures[number] == NOT_TAKEN) {
        const struct texture *texture = &f->her->textures[number];
        if (f->in_default && texture->in_default >= 0) return f->textures[number] = take_texture(f->in_default, texture->in_default, if_none);
        const struct file_texture *t = texture->head;
        f->textures[number] = gpu_texture(texture->bytes, (DXGI_FORMAT)t->format, t->width, t->height, t->mips, texture_is_packed(t->format));
    }
    return f->textures[number];
}

/* The colors of a material as they were cleaned. If they were not, those that the game has: then both sets are one. */
static int take_cleaned(struct figure *f, int32_t number)
{
    if (f->cleaned[number] == NOT_TAKEN) {
        const struct texture *texture = &f->her->textures[number];
        struct clean_colors c;
        if (f->in_default && texture->in_default >= 0) return f->cleaned[number] = take_cleaned(f->in_default, texture->in_default);
        f->cleaned[number] = take_texture(f, number, white);
        if (!cleaned_open(texture, &c)) return f->cleaned[number];
        f->cleaned[number] = gpu_texture(c.colors, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, c.head->wide, c.head->high, c.head->sizes, false);
        colors_close(&c);
    }
    return f->cleaned[number];
}

static void take_material(struct figure *f, uint32_t number, struct paint *paint)
{
    const struct file_material *m = &f->her->materials[number];
    *paint = (struct paint){
        .color = m->color, .piece = m->piece, .has_back = m->look < LOOK_FACE,    /* faces and eyes keep other things there */
        .skin = m->skin, .glows = m->glows, .matcaps_painted = m->matcaps_painted,
        .bumps = m->bumps, .metallic = m->metallic, .glossiness = m->glossiness, .highlights = m->highlights,
        .line_width = m->line_width, .line_back = m->line_back, .nose_line = m->nose_line,
    };
    memcpy(paint->stuffs, m->stuffs, sizeof paint->stuffs);
    int set[GPU_TEXTURES];
    for (int i = 0; i < GPU_TEXTURES; i++) set[i] = white;
    set[TEXTURE_COLORS] = take_texture(f, m->texture, white);
    if (m->look == LOOK_FACE || m->look == LOOK_EYES) set[TEXTURE_FACE_MAP] = take_texture(f, m->face_map, white);
    if (m->look == LOOK_EYES) set[TEXTURE_EYE_COLORS] = take_texture(f, m->eye_colors, white);
    if (m->look == LOOK_DRAWN) {
        set[TEXTURE_NORMALS] = take_texture(f, m->normals, white);
        set[TEXTURE_MADE_OF] = take_texture(f, m->made_of, white);
        set[TEXTURE_FINISH] = take_texture(f, m->finish, white);
        for (int i = 0; i < STUFFS; i++) set[TEXTURE_MATCAPS + i] = take_texture(f, m->matcaps[i], clear);    /* clear: it changes nothing */
    }
    f->clean_sets[number] = f->texture_sets[number] = gpu_texture_set(set);
    const int own = set[TEXTURE_COLORS];
    f->worn[number] = (struct worn_paint){ .paint = *paint, .cleaned_colors = own };
    memcpy(f->worn[number].textures, set, sizeof set);
    if (m->look != LOOK_DRAWN || m->texture < 0 || (set[TEXTURE_COLORS] = take_cleaned(f, m->texture)) == own) return;
    f->worn[number].cleaned_colors = set[TEXTURE_COLORS];
    f->clean_sets[number] = gpu_texture_set(set);
}

void figure_take_materials(struct figure *f)
{
    const struct character *her = f->her;
    bool *seen = calloc((size_t)her->material_count + 1, sizeof *seen);
    struct placed_paint *paints = calloc((size_t)her->material_count + 1, sizeof *paints);
    if (!seen || !paints) report_stop("There is no memory for a character.");
    for (uint32_t i = 0; i < her->part_count; i++)
        for (uint32_t k = 0; k < her->parts[i].head->patches; k++)
            if (figure_shows(her, &her->parts[i], &her->parts[i].patches[k])) seen[her->parts[i].patches[k].material] = true;
    for (uint32_t i = 0; i < her->material_count; i++) if (seen[i]) take_material(f, i, &paints[i].paint);
    f->paints = gpu_buffer(paints, ((size_t)her->material_count + 1) * sizeof *paints);
    free(seen);
    free(paints);
}

void figure_paint_start(void)
{
    static const uint8_t ONE_WHITE_PIXEL[4] = { 255, 255, 255, 255 }, ONE_CLEAR_PIXEL[4] = { 0 };
    white = gpu_texture(ONE_WHITE_PIXEL, DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, 1, false);
    clear = gpu_texture(ONE_CLEAR_PIXEL, DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, 1, false);
}
