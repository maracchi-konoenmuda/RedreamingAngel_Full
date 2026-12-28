/* mend.c: carries out what the text says about one color texture: smooths where it is asked for, and leaves every other pixel as it is.
 * In:     a garment on the table, and the lines of the text
 * Out:    its colors in all sizes, changed only inside of what is asked for and in a soft edge round it
 * Test:   tests/9_clean/test_clean.c */
#include "mend.h"
#include "colors_file.h"
#include "memory.h"
#include "returned.h"
#include "unpack.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

static size_t pixels_of(const struct cloth_table *t) { return (size_t)t->of->wide * t->of->high; }

void lay_over(const struct cloth_table *t, const rgba *made, const uint8_t *asked, rgba *colors)
{
    const int wide = t->of->wide, high = t->of->high;
    struct way_there *ways = room_for(pixels_of(t), sizeof *ways);
    uint8_t *stops = room_for(pixels_of(t), 1);
    const struct painted p = { (const rgba *)t->colors, t->pieces, wide, high };
    nearest_to_marked(asked, wide, high, ways);
    int y;
#pragma omp parallel for schedule(dynamic)
    for (y = 0; y < high; y++) for (int x = 0; x < wide; x++) { const size_t at = (size_t)y * wide + x; stops[at] = !is_far(ways[at]) && !asked[at] && is_drawn_border(&p, x, y); }
#pragma omp parallel for schedule(dynamic)
    for (y = 0; y < high; y++) for (int x = 0; x < wide; x++) {
        const size_t at = (size_t)y * wide + x;
        const int share = share_of_change(ways[at], stops, t->pieces, wide, x, y);
        if (share) for (int k = 0; k < 3; k++) colors[at][k] = laid_over_by(colors[at][k], made[at][k], share);
    }
    free(ways); free(stops);
}

static bool is_of(const struct look_line *l, const struct cloth_table *t) { return !strcmp(l->texture, t->of->name); }
static bool lies_there(const struct look_line *l, const struct cloth_table *t, char *why)
{
    if (l->x + max(l->wide, 1) <= t->of->wide && l->y + max(l->high, 1) <= t->of->high) return true;
    return refuse(why, "\"%s\" of %s goes beyond its %d by %d pixels.", l->what, l->texture, t->of->wide, t->of->high);
}

bool mend_leave(const struct look_text *text, struct cloth_table *t, char why[REASON_ROOM])
{
    for (int i = 0; i < text->count; i++) {
        const struct look_line *l = &text->lines[i];
        if (!is_of(l, t)) continue;
        if (!lies_there(l, t, why)) return false;
        if (l->does == LOOK_LEAVES) cloth_leave(t, l->x, l->y, l->wide ? l->wide : t->of->wide, l->wide ? l->high : t->of->high);
        if (l->does == LOOK_LEAVES_PIECE && !cloth_leave_piece(t, l->x, l->y)) return refuse(why, "\"%s\" of %s: at pixel %d, %d lies no cloth, or it is left alone already.", l->what, l->texture, l->x, l->y);
    }
    return true;
}

static void ask_for(const struct look_line *l, const struct cloth_table *t, uint8_t *asked, long long *count)
{
    const int right = l->wide ? l->x + l->wide : t->of->wide, bottom = l->wide ? l->y + l->high : t->of->high;
    for (int y = l->y; y < bottom; y++) for (int x = l->x; x < right; x++) {
        const size_t at = (size_t)y * t->of->wide + x;
        if (!t->pieces[at] || asked[at]) continue;
        asked[at] = 1;
        ++*count;
    }
}

/* One kind of smoothing after another, each over what the one before made; and then the painted pictures. */
static void smooth_by(enum look_does how, const struct look_text *text, const struct cloth_table *t, struct mended *m)
{
    uint8_t *asked = room_for(pixels_of(t), 1);
    long long here = 0;
    for (int i = 0; i < text->count; i++) if (text->lines[i].does == how && is_of(&text->lines[i], t)) ask_for(&text->lines[i], t, asked, &here);
    if (here) {
        const struct painted is = { (const rgba *)m->is, t->pieces, t->of->wide, t->of->high };
        rgba *made = room_for(pixels_of(t), sizeof *made);
        if (how == LOOK_MENDS_ALONG) smoothed_along(&is, made); else smoothed_even(&is, made);
        lay_over(t, (const rgba *)made, asked, m->is);
        free(made);
    }
    m->asked += here;
    free(asked);
}

static bool take_painted(const struct look_text *text, const wchar_t *data, const struct cloth_table *t, struct mended *m, char *why)
{
    for (int i = 0; i < text->count; i++) {
        const struct look_line *l = &text->lines[i];
        if (l->does == LOOK_TAKES_PAINTED && is_of(l, t) && !returned_lay_in(t, l, data, m->is, &m->asked, why)) return false;
    }
    return true;
}

bool mend_carry_out(const struct look_text *text, const wchar_t *data, const struct cloth_table *t, struct mended *m, char why[REASON_ROOM])
{
    const size_t size = pixels_of(t) * sizeof(rgba);
    *m = (struct mended){ .was = room_for(pixels_of(t), sizeof(rgba)), .is = room_for(pixels_of(t), sizeof(rgba)) };
    memcpy(m->was, t->colors, size);
    memcpy(m->is, t->colors, size);
    smooth_by(LOOK_MENDS_EVEN, text, t, m);
    smooth_by(LOOK_MENDS_ALONG, text, t, m);
    if (!take_painted(text, data, t, m, why)) return false;
    for (size_t at = 0; at < pixels_of(t); at++) m->changed += memcmp(m->was[at], m->is[at], sizeof(rgba)) != 0;
    return true;
}

void mend_free(struct mended *m)
{
    free(m->was); free(m->is);
    *m = (struct mended){ 0 };
}

uint8_t *mend_all_sizes(const struct texture *of, const struct mended *m)
{
    const struct file_texture *head = of->head;
    uint8_t *all = room_for(colors_size(head->width, head->height, head->mips), 1), *is = all;
    rgba *was_large = room_for((size_t)head->width * head->height, sizeof *was_large);
    const uint8_t *packed = of->bytes;
    memcpy(was_large, m->was, (size_t)head->width * head->height * sizeof *was_large);
    memcpy(is, m->is, (size_t)head->width * head->height * sizeof(rgba));
    for (uint32_t i = 1; i < head->mips; i++) {
        const struct sizes s = { max((int)head->width >> (i - 1), 1), max((int)head->height >> (i - 1), 1), max((int)head->width >> i, 1), max((int)head->height >> i, 1) };
        const size_t large = (size_t)s.large_wide * s.large_high;
        rgba *was_small = room_for((size_t)s.wide * s.high, sizeof *was_small);
        packed += (size_t)((s.large_wide + 3) / 4) * ((s.large_high + 3) / 4) * 16;
        unpack_colors(packed, s.wide, s.high, was_small);
        smaller_of((const rgba *)was_large, (const rgba *)is, (const rgba *)was_small, s, (rgba *)(is + large * sizeof(rgba)));
        is += large * sizeof(rgba);
        free(was_large);
        was_large = was_small;
    }
    free(was_large);
    return all;
}
