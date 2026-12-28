/* wardrobe.c: the color textures of the clothes that the dancers wear, and which of their pixels are clothes.
 * In:     the characters' files, in both outfits
 * Out:    of each texture its pixels, cut up into the pieces that hang together, without skin, hair, faces and eyes; and where on whom a pixel is seen
 * Test:   tests/9_clean/test_clean.c
 *
 * Skin and cloth lie side by side in the same textures. What is skin the game says itself: in the texture that says what each pixel is made of. Hair is marked in the vertices. */
#include "wardrobe.h"
#include "bone_name.h"
#include "memory.h"
#include "result.h"
#include "unpack.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Which there are ---- */

static bool is_drawn(const struct file_material *m) { return m->look == LOOK_DRAWN && m->texture >= 0; }
static bool uses(const struct file_material *m, const struct character *c, const struct texture *t) { return m->texture >= 0 && c->textures[m->texture].bytes == t->bytes; }
static const struct file_material *material_of(const struct character *c, const struct file_patch *p) { return p->material < c->material_count ? &c->materials[p->material] : NULL; }

static void take_garment(struct wardrobe *w, const struct texture *t, struct worn worn)
{
    for (int i = 0; i < w->count; i++) if (w->garments[i].texture->bytes == t->bytes) { w->garments[i].in_both |= w->garments[i].worn.outfit != worn.outfit; return; }
    if (t->head->format != PACKED_SRGB) return;    /* small ones of a single color, unpacked: there is nothing to clean */
    w->garments = more_room(w->garments, w->count, sizeof *w->garments);
    w->garments[w->count++] = (struct garment){ t->head->name, t, worn, false, (int)t->head->width, (int)t->head->height };
}

bool wardrobe_open(const struct dance_text *text, const wchar_t *data, struct wardrobe *w, char why[REASON_ROOM])
{
    *w = (struct wardrobe){ .text = text };
    for (int i = 0; i < text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const wchar_t *file = outfit ? text->dancers[i].outfit : text->dancers[i].file;
        struct character *her = &w->characters[i][outfit];
        wchar_t path[PATH_ROOM];
        char because[REASON_ROOM];
        if (!file) continue;
        if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, file) < 0) return refuse(why, "The path of %ls is too long.", file);
        if (!(outfit ? character_open_outfit(path, &w->characters[i][OUTFIT_DEFAULT], her, because) : character_open(path, her, because))) return refuse(why, "%ls: %s", path, because);
        for (uint32_t p = 0; p < her->part_count; p++) for (uint32_t k = 0; k < her->parts[p].head->patches; k++) {
            const struct file_material *m = material_of(her, &her->parts[p].patches[k]);
            if (her->parts[p].head->shown == PART_SHOWN && m && is_drawn(m)) take_garment(w, &her->textures[m->texture], (struct worn){ i, (enum outfit)outfit });
        }
    }
    return true;
}

void wardrobe_close(struct wardrobe *w)
{
    for (int i = 0; i < MOST_DANCERS; i++) for (int outfit = OUTFITS - 1; outfit >= 0; outfit--) if (w->characters[i][outfit].file) character_close(&w->characters[i][outfit]);
    free(w->garments);
    *w = (struct wardrobe){ 0 };
}

int wardrobe_find(const struct wardrobe *w, const char *name)
{
    for (int i = 0; i < w->count; i++) if (!strcmp(w->garments[i].name, name)) return i;
    return -1;
}

/* ---- Where her triangles lie on it ---- */

struct flat_list { struct flat_triangle *all; int count; };
static float2 on_piece(const struct file_material *m, float2 uv) { return (float2){ uv.x * m->piece.x + m->piece.z, uv.y * m->piece.y + m->piece.w }; }

static bool lay_flat(const struct file_material *m, const struct part *part, const uint32_t *corners, bool from_behind, int wide, int high, struct flat_triangle *to)    /* false if it lies elsewhere than any does */
{
    static const double FURTHEST = 64;       /* times the texture; so often none is repeated */
    for (int k = 0; k < 3; k++) {
        const struct vertex *v = &part->vertices[corners[k]];
        const float2 at = on_piece(m, from_behind ? v->back_uv : v->uv);
        if (!(fabs(at.x) < FURTHEST && fabs(at.y) < FURTHEST)) return false;
        to->at[k][0] = (int32_t)floor(at.x * (double)wide * PARTS_OF_PIXEL + 0.5);
        to->at[k][1] = (int32_t)floor(at.y * (double)high * PARTS_OF_PIXEL + 0.5);
    }
    return true;
}

/* How large a pixel is on her, in mm: by how large the triangle is, and how many pixels it has. */
static float mm_of(const struct part *part, const uint32_t *corners, const struct flat_triangle *t)
{
    const struct vector a = part->vertices[corners[0]].position, b = part->vertices[corners[1]].position, c = part->vertices[corners[2]].position;
    const double pixels = fabs((double)side_of_edge(t->at[0], t->at[1], t->at[2][0], t->at[2][1])) / ((double)PARTS_OF_PIXEL * PARTS_OF_PIXEL);
    return pixels > 0 ? (float)(1000 * sqrt(vector_length(cross(way_between(a, b), way_between(a, c))) / pixels)) : 0;
}

static bool is_hair(const struct part *part, const uint32_t *corners) { int hair = 0; for (int k = 0; k < 3; k++) hair += (part->vertices[corners[k]].marks.of[2] & MARK_HAIR) != 0; return hair > 1; }

/* All triangles of hers that take their color from this texture. front: as she is seen from outside; behind: as the lining is, where that is painted elsewhere. */
struct laid_out { struct flat_list front, behind; const struct file_material **materials; bool *hair; };
static void put_flat(struct flat_list *to, const struct flat_triangle *t) { to->all = more_room(to->all, to->count, sizeof *to->all); to->all[to->count++] = *t; }
static int triangles_with(const struct character *her, const struct texture *texture)
{
    int count = 0;
    for (uint32_t p = 0; p < her->part_count; p++) for (uint32_t k = 0; k < her->parts[p].head->patches; k++) {
        const struct file_material *m = material_of(her, &her->parts[p].patches[k]);
        if (her->parts[p].head->shown == PART_SHOWN && m && uses(m, her, texture)) count += (int)her->parts[p].patches[k].count / 3;
    }
    return count;
}
static void lay_all(struct cloth_table *t, struct laid_out *to)
{
    const struct character *her = t->her;
    const int count = triangles_with(her, t->of->texture);
    t->triangles = room_for(count, sizeof *t->triangles);
    to->materials = room_for(count, sizeof *to->materials);
    to->hair = room_for(count, sizeof *to->hair);
    to->front.all = room_for(count, sizeof *to->front.all);
    for (uint32_t p = 0; p < her->part_count; p++) for (uint32_t k = 0; k < her->parts[p].head->patches; k++) {
        const struct part *part = &her->parts[p];
        const struct file_patch *patch = &part->patches[k];
        const struct file_material *m = material_of(her, patch);
        if (part->head->shown != PART_SHOWN || !m || !uses(m, her, t->of->texture)) continue;
        for (uint32_t i = 0; i + 3 <= patch->count; i += 3) {
            const uint32_t *corners = part->indices + patch->first + i;
            struct flat_triangle flat, behind;
            if (!lay_flat(m, part, corners, false, t->of->wide, t->of->high, &flat)) continue;
            const int n = t->triangle_count++;
            to->front.all[n] = flat;
            to->front.count = t->triangle_count;
            to->materials[n] = m;
            to->hair[n] = is_hair(part, corners);
            t->triangles[n] = (struct seen_triangle){ part, corners, mm_of(part, corners, &flat) };
            if (m->both_sides && lay_flat(m, part, corners, true, t->of->wide, t->of->high, &behind) && memcmp(&flat, &behind, sizeof flat)) put_flat(&to->behind, &behind);
        }
    }
}

/* ---- What of it is cloth ---- */

/* The stuff of each pixel of the texture that says it, by its number, as the shader has it (look.hlsl). */
static uint8_t *stuffs_of(const struct texture *made_of)
{
    const int wide = (int)made_of->head->width, high = (int)made_of->head->height;
    const size_t pixels = (size_t)wide * high;
    uint8_t *stuff = room_for(pixels, 1);
    float *red = room_for(pixels, sizeof *red);
    rgba *colors = made_of->head->format == PACKED_BRIGHT ? NULL : room_for(pixels, sizeof *colors);
    if (!colors) unpack_brightness(made_of->bytes, wide, high, red);
    else if (texture_is_packed(made_of->head->format)) unpack_colors(made_of->bytes, wide, high, colors);
    else memcpy(colors, made_of->bytes, pixels * sizeof *colors);
    for (size_t i = 0; i < pixels; i++) {
        const double is = between_ends(colors ? colors[i][0] / 255.0 : red[i]);
        stuff[i] = (uint8_t)max(0, STUFFS - 1 - (int)floor(STUFFS * is));
    }
    free(red); free(colors);
    return stuff;
}

/* Takes out what a material has as skin, and one pixel more all round, as between two pixels the shader mixes them. In a gap it is only marked, whosever that is. */
static void leave_skin(struct cloth_table *t, const struct file_material *m, const int *first, const struct laid_out *l)
{
    const struct file_texture *head = t->her->textures[m->made_of].head;
    uint8_t *stuff = stuffs_of(&t->her->textures[m->made_of]);
    const int wide = (int)head->width, high = (int)head->height;
    int y;
#pragma omp parallel for
    for (y = 0; y < t->of->high; y++) for (int x = 0; x < t->of->wide; x++) {
        const size_t at = (size_t)y * t->of->wide + x;
        if (first[at] != NOBODY && l->materials[first[at]] != m) continue;
        const int mx = (int)((2LL * x + 1) * wide / (2LL * t->of->wide)), my = (int)((2LL * y + 1) * high / (2LL * t->of->high));
        for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) if (stuff[(size_t)come_in_again(my + dy, high) * wide + come_in_again(mx + dx, wide)] == m->skin) { if (first[at] == NOBODY) t->skin_in_gap[at] = 1; else t->pieces[at] = 0; }
    }
    free(stuff);
}

/* ---- Its pieces ---- */

static int find_top(int *up, int i) { while (up[i] != i) i = up[i] = up[up[i]]; return i; }
static void join(int *up, int a, int b) { a = find_top(up, a); b = find_top(up, b); if (a != b) up[max(a, b)] = min(a, b); }

/* Two triangles hang together if they have a corner on the same spot, or lie on the same pixel. */
struct corner_at { int32_t x, y; int triangle; };
static int by_spot(const void *a, const void *b)
{
    const struct corner_at *p = a, *q = b;
    return p->x != q->x ? (p->x > q->x ? 1 : -1) : p->y != q->y ? (p->y > q->y ? 1 : -1) : (p->triangle > q->triangle) - (p->triangle < q->triangle);
}
static int *hang_together(const struct flat_list *l, int wide, int high, const int *first)
{
    int *up = room_for(l->count, sizeof *up);
    struct corner_at *corners = room_for((size_t)l->count * 3, sizeof *corners);
    for (int i = 0; i < l->count; i++) { up[i] = i; for (int k = 0; k < 3; k++) corners[3 * i + k] = (struct corner_at){ l->all[i].at[k][0], l->all[i].at[k][1], i }; }
    qsort(corners, (size_t)l->count * 3, sizeof *corners, by_spot);
    for (int i = 1; i < 3 * l->count; i++) if (corners[i].x == corners[i - 1].x && corners[i].y == corners[i - 1].y) join(up, corners[i].triangle, corners[i - 1].triangle);
    free(corners);
    for (int i = 0; i < l->count; i++) {
        const struct flat_triangle *t = &l->all[i];
        const struct box_on box = box_round(t);
        for (int y = box.top; y <= box.bottom; y++) for (int x = box.left; x <= box.right; x++) if (lies_on(t, x, y)) join(up, i, first[(size_t)come_in_again(y, high) * wide + come_in_again(x, wide)]);
    }
    return up;
}

/* Gives each piece its number, by its first triangle. Pixels that are only seen as lining are left as they are: nobody knows of them where they go on. */
static void number_pieces(struct cloth_table *t, const struct laid_out *l)
{
    int *up = hang_together(&l->front, t->of->wide, t->of->high, t->first), *number = room_for(l->front.count, sizeof *number);
    for (int i = 0; i < l->front.count; i++) if (up[i] == i && t->piece_count < UINT16_MAX) number[i] = ++t->piece_count;
    for (size_t at = 0, all = (size_t)t->of->wide * t->of->high; at < all; at++) if (t->first[at] != NOBODY) t->pieces[at] = (uint16_t)number[find_top(up, t->first[at])];
    free(up); free(number);
}

/* The gap round a piece goes with it, as far as it reaches: whatever is painted there goes on from the piece, and would show from afar if it did not change along. */
static void take_gaps(struct cloth_table *t)
{
    const size_t all = (size_t)t->of->wide * t->of->high;
    struct way_there *ways = room_for(all, sizeof *ways);
    uint16_t *with_gaps = room_for(all, sizeof *with_gaps);
    nearest_to_marked(t->drawn, t->of->wide, t->of->high, ways);
    for (size_t at = 0; at < all; at++) with_gaps[at] = is_far(ways[at]) ? 0 : t->pieces[at + (ptrdiff_t)ways[at].y * t->of->wide + ways[at].x];
    memcpy(t->pieces, with_gaps, all * sizeof *with_gaps);
    free(ways); free(with_gaps);
}

void cloth_lay_out(const struct wardrobe *w, int garment, struct cloth_table *t)
{
    const struct garment *g = &w->garments[garment];
    const size_t all = (size_t)g->wide * g->high;
    struct laid_out l = { 0 };
    *t = (struct cloth_table){ .of = g, .her = &w->characters[g->worn.dancer][g->worn.outfit], .colors = room_for(all, sizeof(rgba)), .pieces = room_for(all, sizeof(uint16_t)), .drawn = room_for(all, 1), .skin_in_gap = room_for(all, 1),
                               .first = room_for(all, sizeof(int)), .how_many = room_for(all, sizeof(int)), .turned = room_for(all, 1) };
    unpack_colors(g->texture->bytes, g->wide, g->high, t->colors);
    lay_all(t, &l);

    int *first = room_for(all, sizeof *first), *how_many = room_for(all, sizeof *how_many);
    uint8_t *turned = room_for(all, 1);
    triangles_on(l.behind.all, l.behind.count, g->wide, g->high, first, how_many, turned);
    for (size_t at = 0; at < all; at++) t->drawn[at] = first[at] != NOBODY;
    triangles_on(l.front.all, l.front.count, g->wide, g->high, t->first, t->how_many, t->turned);
    for (size_t at = 0; at < all; at++) t->drawn[at] |= t->first[at] != NOBODY;
    number_pieces(t, &l);

    /* What is hair or no cloth at all goes out wherever one such triangle lies, and skin by the stuffs of each material. */
    for (uint32_t i = 0; i < t->her->material_count; i++) {
        const struct file_material *m = &t->her->materials[i];
        struct flat_list no_cloth = { room_for(l.front.count, sizeof(struct flat_triangle)), 0 }, *here = &no_cloth;
        for (int k = 0; k < l.front.count; k++) if (l.materials[k] == m && (l.hair[k] || !is_drawn(m))) here->all[here->count++] = l.front.all[k];
        if (here->count) {
            triangles_on(here->all, here->count, g->wide, g->high, first, how_many, turned);
            for (size_t at = 0; at < all; at++) if (first[at] != NOBODY) t->pieces[at] = 0;
        }
        free(no_cloth.all);
        if (is_drawn(m) && uses(m, t->her, g->texture) && m->skin < STUFFS) leave_skin(t, m, t->first, &l);
    }
    take_gaps(t);
    free(first); free(how_many); free(turned); free(l.front.all); free(l.behind.all); free((void *)l.materials); free(l.hair);
}

void cloth_leave(struct cloth_table *t, int x, int y, int wide, int high)
{
    for (int row = max(y, 0); row < min(y + high, t->of->high); row++) for (int column = max(x, 0); column < min(x + wide, t->of->wide); column++) t->pieces[(size_t)row * t->of->wide + column] = 0;
}

bool cloth_leave_piece(struct cloth_table *t, int x, int y)
{
    const uint16_t piece = t->pieces[(size_t)y * t->of->wide + x];
    for (size_t at = 0, all = (size_t)t->of->wide * t->of->high; piece && at < all; at++) if (t->pieces[at] == piece) t->pieces[at] = 0;
    return piece != 0;
}

void cloth_put_away(struct cloth_table *t)
{
    free(t->colors); free(t->pieces); free(t->drawn); free(t->skin_in_gap); free(t->first); free(t->how_many); free(t->turned); free(t->triangles);
    *t = (struct cloth_table){ 0 };
}

struct how_used cloth_how_used(const struct cloth_table *t, int x, int y, int wide, int high)
{
    int there = 0, shared = 0, mirrored = 0;
    for (int py = y; py < y + high; py++) for (int px = x; px < x + wide; px++) {
        const size_t at = (size_t)py * t->of->wide + px;
        if (!t->pieces[at] || t->first[at] == NOBODY) continue;
        there++;
        shared += t->how_many[at] > 1;
        mirrored += t->turned[at] == (TURNS_LEFT | TURNS_RIGHT);
    }
    return (struct how_used){ 2 * shared > there, 2 * mirrored > there };
}
const char *cloth_used_words(struct how_used how) { return how.mirrored ? ", used twice, once mirrored" : how.shared ? ", used in several places" : ""; }

int cloth_piece_in(const struct cloth_table *t, int x, int y, int wide, int high)
{
    int *pixels = room_for((size_t)t->piece_count + 1, sizeof *pixels), most = 0;
    for (int py = y; py < y + high; py++) for (int px = x; px < x + wide; px++) pixels[t->pieces[(size_t)py * t->of->wide + px]]++;
    pixels[0] = 0;                           /* what is no cloth, or must be left */
    for (int k = 1; k <= t->piece_count; k++) if (pixels[k] > pixels[most]) most = k;
    free(pixels);
    return most;
}

struct painted cloth_painted(const struct cloth_table *t) { return (struct painted){ (const rgba *)t->colors, t->pieces, t->of->wide, t->of->high }; }

const char *cloth_place(const struct cloth_table *t, int x, int y)
{
    const int triangle = t->first[(size_t)y * t->of->wide + x];
    if (triangle == NOBODY) return NULL;
    const struct part *part = t->triangles[triangle].part;
    const struct vertex *v = &part->vertices[t->triangles[triangle].corners[0]];
    int most = 0;
    for (int k = 1; k < 4; k++) if ((&v->weights.x)[k] > (&v->weights.x)[most]) most = k;
    for (int32_t bone = (int32_t)part->joints[v->joints.of[most]].bone; bone >= 0; bone = t->her->bones[bone].parent) { const char *is = name_on_body(t->her->bones[bone].name); if (is) return is; }
    return NULL;
}
