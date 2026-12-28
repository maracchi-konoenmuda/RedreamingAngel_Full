/* on_pixels.c: works on all pixels of a painted picture: asks the graphics card, or does it on all cores.
 * In:     pictures, triangles on them, which pixels are asked for
 * Out:    of each pixel or tile what painted.h makes of it: the same bytes either way
 * Test:   tests/9_clean/test_pixels.c */
#include "on_pixels.h"
#include "card.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

/* Whether the card has answered; if it fails on the way, it is not asked again. */
#define ASK_CARD(question) (card() && has_answered((card_is_asked(), card()->paints.question)))
static bool has_answered(bool did)
{
    card_has_answered();
    if (!did) card_failed();
    return did;
}

void cover_of(const rgba *on_black, const rgba *on_white, size_t pixels, rgba *to)
{
    if (ASK_CARD(cover(on_black, on_white, pixels, to))) return;
    long long i;
#pragma omp parallel for
    for (i = 0; i < (long long)pixels; i++) color_and_cover(on_black[i], on_white[i], to[i]);
}

void nearest_to_marked(const uint8_t *marked, int wide, int high, struct way_there *to)
{
    if (ASK_CARD(nearest(marked, wide, high, to))) return;
    int y;
#pragma omp parallel for schedule(dynamic)
    for (y = 0; y < high; y++) for (int x = 0; x < wide; x++) to[(size_t)y * wide + x] = nearest_marked(marked, wide, high, x, y);
}

static int least(int a, int b, int c) { return min(min(a, b), c); }
static int most(int a, int b, int c) { return max(max(a, b), c); }

/* Each core has some rows of the picture, and goes over all triangles for these. */
void triangles_on(const struct flat_triangle *those, int count, int wide, int high, int *first, int *how_many, uint8_t *turned)
{
    if (ASK_CARD(triangles(those, count, wide, high, first, how_many, turned))) return;
    enum { ROWS = 16 };
    const size_t pixels = (size_t)wide * high;
    for (size_t i = 0; i < pixels; i++) first[i] = NOBODY;
    memset(how_many, 0, pixels * sizeof *how_many);
    memset(turned, 0, pixels);
    int part;
#pragma omp parallel for schedule(dynamic)
    for (part = 0; part < (high + ROWS - 1) / ROWS; part++) for (int i = 0; i < count; i++) {
        const struct flat_triangle *t = &those[i];
        const uint8_t way = (uint8_t)way_it_turns(t);
        const int left = pixel_under(least(t->at[0][0], t->at[1][0], t->at[2][0])), right = pixel_under(most(t->at[0][0], t->at[1][0], t->at[2][0]));
        const int top = pixel_under(least(t->at[0][1], t->at[1][1], t->at[2][1])), bottom = pixel_under(most(t->at[0][1], t->at[1][1], t->at[2][1]));
        for (int y = top; y <= bottom; y++) {
            const int row = come_in_again(y, high);
            if (row / ROWS != part) continue;
            for (int x = left; x <= right; x++) {
                if (!lies_on(t, x, y)) continue;
                const size_t at = (size_t)row * wide + come_in_again(x, wide);
                first[at] = min(first[at], i);
                how_many[at]++;
                turned[at] |= way;
            }
        }
    }
}

void smoothed_along(const struct painted *of, rgba *to)
{
    if (ASK_CARD(along(of, to))) return;
    struct edge_way *ways = room_for((size_t)of->wide * of->high, sizeof *ways);
    int y;
#pragma omp parallel for schedule(dynamic)
    for (y = 0; y < of->high; y++) for (int x = 0; x < of->wide; x++) ways[(size_t)y * of->wide + x] = way_of_edge(of, x, y);
#pragma omp parallel for schedule(dynamic)
    for (y = 0; y < of->high; y++) for (int x = 0; x < of->wide; x++) smooth_along(of, ways, x, y, to[(size_t)y * of->wide + x]);
    free(ways);
}

void smoothed_even(const struct painted *of, rgba *to)
{
    if (ASK_CARD(even(of, to))) return;
    int y;
#pragma omp parallel for schedule(dynamic)
    for (y = 0; y < of->high; y++) for (int x = 0; x < of->wide; x++) smooth_even(of, x, y, to[(size_t)y * of->wide + x]);
}

int tiles_of(int pixels) { return (pixels + TILE - 1) / TILE; }

void flaws_in(const struct painted *of, const rgba *smoothed, struct tile_flaws *to)
{
    if (ASK_CARD(flaws(of, smoothed, to))) return;
    const int across = tiles_of(of->wide), count = across * tiles_of(of->high);
    int i;
#pragma omp parallel for schedule(dynamic)
    for (i = 0; i < count; i++) {
        struct tile_flaws found = { 0 };
        for (int y = i / across * TILE; y < min((i / across + 1) * TILE, of->high); y++) for (int x = i % across * TILE; x < min((i % across + 1) * TILE, of->wide); x++) add_flaws(of, smoothed, x, y, &found);
        to[i] = found;
    }
}

void moved_by(const struct painted *before, const struct painted *after, int64_t (*apart)[WAYS_MOVED])
{
    if (ASK_CARD(moved(before, after, apart))) return;
    const int across = tiles_of(before->wide), count = across * tiles_of(before->high);
    int i;
#pragma omp parallel for schedule(dynamic)
    for (i = 0; i < count; i++) for (int way = 0; way < WAYS_MOVED; way++) apart[i][way] = apart_if_moved(before, after, i % across, i / across, way);
}

void tones_of(const struct painted *before, const struct painted *after, const uint8_t *asked, struct tile_tones *to)
{
    if (ASK_CARD(tones(before, after, asked, to))) return;
    const int across = tiles_of(before->wide), count = across * tiles_of(before->high);
    int i;
#pragma omp parallel for schedule(dynamic)
    for (i = 0; i < count; i++) to[i] = tones_of_tile(before, after, asked, i % across, i / across);
}

/* How much light a byte stands for, as graphics cards have it. Worked out here alone, as pow is not the same everywhere; the card is given the table. */
static const uint16_t *light_of_bytes(void)
{
    static uint16_t light[256];
    if (!light[255]) for (int i = 0; i < 256; i++) { const double c = i / 255.0; light[i] = (uint16_t)(65535 * (c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4)) + 0.5); }
    return light;
}
void smaller_of(const rgba *was_large, const rgba *is_large, const rgba *was_small, struct sizes of, rgba *to)
{
    const uint16_t *light = light_of_bytes();
    if (ASK_CARD(smaller(was_large, is_large, was_small, light, of, to))) return;
    int y;
#pragma omp parallel for
    for (y = 0; y < of.high; y++) for (int x = 0; x < of.wide; x++) make_smaller(was_large, is_large, was_small, light, of, x, y, to[(size_t)y * of.wide + x]);
}
