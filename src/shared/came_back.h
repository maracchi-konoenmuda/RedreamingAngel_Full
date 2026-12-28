/* came_back.h: what decides, tile by tile, about a picture that came back from somewhere: whether it still lies where it did, has the same tones, and lines as sharp as before.
 * In:     the picture that was sent, the one that came back, and which pixels were asked for
 * Out:    of each tile how far they are apart. The same from C and from the graphics card, in whole numbers
 * Test:   tests/9_clean/test_pixels.c
 *
 * Read by C and by CUDA. */
#pragma once
#include "painted.h"

#define MOST_MOVED 4                         /* pixels, each way, that are looked at */
#define WAYS_MOVED ((2 * MOST_MOVED + 1) * (2 * MOST_MOVED + 1))
/* How far the two are apart in a tile if the second lies that much further right and down, in LEVEL for all its pixels. Whatever would be taken from beyond the edge stays out. */
BOTH_WAYS int64_t apart_if_moved(const struct painted *before, const struct painted *after, int tile_x, int tile_y, int way)
{
    const int dx = way % (2 * MOST_MOVED + 1) - MOST_MOVED, dy = way / (2 * MOST_MOVED + 1) - MOST_MOVED;
    int64_t sum = 0;
    for (int y = tile_y * TILE + MOST_MOVED; y < (tile_y + 1) * TILE - MOST_MOVED; y++) for (int x = tile_x * TILE + MOST_MOVED; x < (tile_x + 1) * TILE - MOST_MOVED; x++)
        if (is_on(before, x, y)) sum += abs(brightness(after, x + dx, y + dy) - brightness(before, x, y));
    return sum;
}

enum { NOT_ASKED = 0, ASKED = 1, NEAR_ASKED = 2 };    /* of each pixel. Near what was asked for a model may touch it, as its makers say: that counts for neither side */
struct tones { int64_t before[3], after[3]; int pixels; };    /* levels of red, green and blue, for all these pixels */
struct tile_tones {
    struct tones asked, beside;              /* of the pixels that were asked for, and of those that were not */
    int64_t beside_by;                       /* how many levels these others are apart in all */
    int64_t lines_before, lines_after;       /* how much stands out, in LEVEL, where a line or a hard edge was drawn in what was asked for */
    int on_lines;                            /* pixels that this is of */
};
BOTH_WAYS void add_tones(struct tones *to, const uint8_t *was, const uint8_t *is) { to->pixels++; for (int k = 0; k < 3; k++) { to->before[k] += was[k]; to->after[k] += is[k]; } }
BOTH_WAYS int stands_out(const struct painted *p, int x, int y) { const struct drawn_by d = drawn_at(p, x, y); return d.ink > d.step ? d.ink : d.step; }

/* side: pixels, each way, of the tiles, which are counted from the upper left corner. asked: of each pixel ASKED, NEAR_ASKED or NOT_ASKED */
BOTH_WAYS struct tile_tones tones_of_tile(const struct painted *before, const struct painted *after, const uint8_t *asked, int side, int tile_x, int tile_y)
{
    struct tile_tones t;
    for (int k = 0; k < 3; k++) t.asked.before[k] = t.asked.after[k] = t.beside.before[k] = t.beside.after[k] = 0;
    t.asked.pixels = t.beside.pixels = t.on_lines = 0;
    t.beside_by = t.lines_before = t.lines_after = 0;
    for (int y = tile_y * side; y < (tile_y + 1) * side; y++) for (int x = tile_x * side; x < (tile_x + 1) * side; x++) {
        if (!is_on(before, x, y) || asked[(size_t)y * before->wide + x] == NEAR_ASKED) continue;
        const uint8_t *was = color_at(before, x, y), *is = color_at(after, x, y);
        const bool was_asked = asked[(size_t)y * before->wide + x] == ASKED;
        add_tones(was_asked ? &t.asked : &t.beside, was, is);
        if (!was_asked) { for (int k = 0; k < 3; k++) t.beside_by += abs(is[k] - was[k]); continue; }
        if (!is_drawn_border(before, x, y)) continue;
        t.on_lines++;
        t.lines_before += stands_out(before, x, y);
        t.lines_after += stands_out(after, x, y);
    }
    return t;
}
