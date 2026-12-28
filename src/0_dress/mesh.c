/* mesh.c: turns the shape of the clothes, as the mods of this game bring it, into corners and triangles of ours.
 * In:     the files of places, weights, uvs and triangles, and which pieces of the triangles are taken
 * Out:    the corners that these have, and the triangles; or in plain words what cannot be right
 * Test:   tests/0_dress/test_dress.c */
#include "mesh.h"
#include "memory.h"
#include "whole_file.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What the three files hold of each corner, one after the other without gaps. */
struct in_places { float3 position, normal; float4 tangent; };
struct in_weights { float4 weights; uint32_t joints[4]; };
struct in_uvs { four_of_8_bits marks; uint16_t uv[2]; float2 line_normal; uint16_t back_uv[2]; };    /* the uvs as numbers of 16 bits */
_Static_assert(sizeof(struct in_places) == 40 && sizeof(struct in_weights) == 32 && sizeof(struct in_uvs) == 20, "as in the files");

static const float WEIGHTS_OFF = 0.01f;    /* so far from 1 the four together may be; those of the first mod are off by the rounding alone */

enum { SHAPE_FILES = FILE_TRIANGLES + 1 };
struct shape_files { uint8_t *bytes[SHAPE_FILES]; size_t sizes[SHAPE_FILES]; };

static float2 two_of_16_bits(const uint16_t *of)    /* a sign, 5 bits for how large it is, 10 for its digits */
{
    float to[2];
    for (int i = 0; i < 2; i++) {
        const int size = of[i] >> 10 & 31, digits = of[i] & 1023;
        const float value = size == 31 ? INFINITY : size ? ldexpf((float)(1024 + digits), size - 25) : ldexpf((float)digits, -24);
        to[i] = of[i] >> 15 ? -value : value;
    }
    return (float2){ to[0], to[1] };
}

static bool read_files(const struct clothes_text *text, const wchar_t *folder, struct shape_files *f, char *why)
{
    char because[REASON_ROOM];
    for (int i = 0; i < SHAPE_FILES; i++) {
        wchar_t path[PATH_ROOM];
        if (!path_in(folder, text->files[i], path, why)) return false;
        if (!(f->bytes[i] = whole_file(path, &f->sizes[i], because))) return refuse(why, "%ls: %s", text->files[i], because);
    }
    return true;
}

/* All three have to be of the same corners. */
static bool count_corners(const struct clothes_text *text, const struct shape_files *f, uint32_t *corners, char *why)
{
    static const size_t EACH[] = { sizeof(struct in_places), sizeof(struct in_weights), sizeof(struct in_uvs) };
    const size_t count = f->sizes[FILE_PLACES] / EACH[FILE_PLACES];
    if (!count || count > UINT32_MAX || f->sizes[FILE_PLACES] % EACH[FILE_PLACES])
        return refuse(why, "%ls: it is of a wrong size: it has %zu bytes, and each corner takes %zu.", text->files[FILE_PLACES], f->sizes[FILE_PLACES], EACH[FILE_PLACES]);
    for (int i = FILE_WEIGHTS; i <= FILE_UVS; i++)
        if (f->sizes[i] != count * EACH[i]) return refuse(why, "%ls: it is of a wrong size: it has %zu bytes, and the %zu corners of %ls need %zu.", text->files[i], f->sizes[i], count, text->files[FILE_PLACES], count * EACH[i]);
    if (f->sizes[FILE_TRIANGLES] % sizeof(uint32_t)) return refuse(why, "%ls: it is of a wrong size: it has %zu bytes, and each number takes 4.", text->files[FILE_TRIANGLES], f->sizes[FILE_TRIANGLES]);
    *corners = (uint32_t)count;
    return true;
}

static bool are_numbers(const float *all, size_t count)
{
    for (size_t i = 0; i < count; i++) if (!isfinite(all[i])) return false;
    return true;
}

/* What makes no sense is said of the file that it stands in. */
static bool is_sound(const struct clothes_text *text, const struct in_places *place, uint32_t corner, const struct vertex *v, char *why)
{
    static const char NO_NUMBER[] = "%ls: corner %u makes no sense: a number of it is none.";
    const float on_textures[] = { v->uv.x, v->uv.y, v->back_uv.x, v->back_uv.y, v->line_normal.x, v->line_normal.y };
    if (!are_numbers((const float *)place, sizeof *place / sizeof(float))) return refuse(why, NO_NUMBER, text->files[FILE_PLACES], corner);
    if (!are_numbers(on_textures, _countof(on_textures))) return refuse(why, NO_NUMBER, text->files[FILE_UVS], corner);
    return fabsf(v->weights.x + v->weights.y + v->weights.z + v->weights.w - 1) <= WEIGHTS_OFF    /* never, if one of them is no number */
        || refuse(why, "%ls: corner %u makes no sense: its weights are not 1 together.", text->files[FILE_WEIGHTS], corner);
}

static bool take_corner(const struct clothes_text *text, const struct shape_files *f, uint32_t corner, uint32_t joints, struct vertex *to, char *why)
{
    const struct in_places *place = (const struct in_places *)f->bytes[FILE_PLACES] + corner;
    const struct in_weights *weight = (const struct in_weights *)f->bytes[FILE_WEIGHTS] + corner;
    const struct in_uvs *uv = (const struct in_uvs *)f->bytes[FILE_UVS] + corner;
    *to = (struct vertex){ .position = place->position, .uv = two_of_16_bits(uv->uv), .back_uv = two_of_16_bits(uv->back_uv), .weights = weight->weights, .normal = place->normal,
                           .tangent = place->tangent, .marks = uv->marks, .line_normal = uv->line_normal };
    for (int k = 0; k < 4; k++) {
        if (weight->joints[k] >= joints) return refuse(why, "%ls: corner %u hangs on joint %u, and %s has only %u.", text->files[FILE_WEIGHTS], corner, weight->joints[k], text->instead_of, joints);
        to->joints.of[k] = (uint16_t)weight->joints[k];
    }
    return is_sound(text, place, corner, to, why);
}

/* The triangles one piece after the other, still with the numbers of the file; and marks the corners that they have. */
static bool take_triangles(const struct clothes_text *text, const struct shape_files *f, uint32_t corners, struct mesh *m, uint32_t *is_used, char *why)
{
    const uint32_t *all = (const uint32_t *)f->bytes[FILE_TRIANGLES];
    const size_t there = f->sizes[FILE_TRIANGLES] / sizeof *all;
    size_t count = 0;
    for (int i = 0; i < text->piece_count; i++) {
        const struct piece *p = &text->pieces[i];
        if (p->first > there || p->count > there - p->first) return refuse(why, "%ls: the piece \"%s\" goes from %u on over %u numbers, and there are only %zu.", text->files[FILE_TRIANGLES], p->what, p->first, p->count, there);
        count += p->count;
    }
    if (count > UINT32_MAX) return refuse(why, "all pieces together are too large.");
    m->indices = room_for(count, sizeof *m->indices);
    for (int i = 0; i < text->piece_count; i++) for (uint32_t k = 0; k < text->pieces[i].count; k++) {
        const uint32_t corner = all[text->pieces[i].first + k];
        if (corner >= corners) return refuse(why, "%ls: the piece \"%s\" has a triangle with corner %u, and there are only %u.", text->files[FILE_TRIANGLES], text->pieces[i].what, corner, corners);
        is_used[corner] = 1;
        m->indices[m->index_count++] = corner;
    }
    return true;
}

static bool turn_into_ours(const struct clothes_text *text, const struct shape_files *f, uint32_t joints, struct mesh *m, uint32_t *numbers, char *why)
{
    if (!take_triangles(text, f, m->in_file, m, numbers, why)) return false;
    for (uint32_t i = 0; i < m->in_file; i++) m->vertex_count += numbers[i];
    m->vertices = room_for(m->vertex_count, sizeof *m->vertices);
    uint32_t next = 0;
    for (uint32_t i = 0; i < m->in_file; i++) {
        if (!numbers[i]) continue;
        if (!take_corner(text, f, i, joints, &m->vertices[next], why)) return false;
        numbers[i] = next++;    /* from now on: which it is among those that are taken */
    }
    for (uint32_t i = 0; i < m->index_count; i++) m->indices[i] = numbers[m->indices[i]];
    return true;
}

bool mesh_read(const struct clothes_text *text, const wchar_t *folder, uint32_t joints, struct mesh *m, char why[REASON_ROOM])
{
    struct shape_files f = { 0 };
    *m = (struct mesh){ 0 };
    bool right = read_files(text, folder, &f, why) && count_corners(text, &f, &m->in_file, why);
    if (right) {
        uint32_t *numbers = room_for(m->in_file, sizeof *numbers);
        right = turn_into_ours(text, &f, joints, m, numbers, why);
        free(numbers);
    }
    for (int i = 0; i < SHAPE_FILES; i++) free(f.bytes[i]);
    return right;
}

void mesh_free(struct mesh *m)
{
    free(m->vertices);
    free(m->indices);
    *m = (struct mesh){ 0 };
}
