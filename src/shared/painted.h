/* painted.h: what decides about each pixel of a painted picture: how much of it a figure covers, where something drawn is near, and what a change makes of it, in the smaller sizes too.
 * In:     pictures: red, green, blue and alpha, a byte each, row by row from the top
 * Out:    the same from C and from the graphics card, bit by bit: whole numbers wherever they do, and else doubles as in both_ways.h
 * Test:   tests/9_clean/test_pixels.c
 *
 * Read by C and by CUDA. A picture is worked on piece by piece, as it is cut up on a texture: nothing is taken over from one piece into another, and what is of no piece stays as it is. */
#pragma once
#include "both_ways.h"
#include <stdint.h>
#include <stdlib.h>

typedef uint8_t rgba[4];
struct painted { const rgba *colors; const uint16_t *pieces; int wide, high; };    /* pieces: of each pixel the number of its piece, from 1 on, or 0 if it is not to be touched; NULL if all is one */

BOTH_WAYS int whole_between(int low, int n, int high) { return n < low ? low : n > high ? high : n; }
BOTH_WAYS double between_ends(double n) { return n < 0 ? 0 : n > 1 ? 1 : n; }
BOTH_WAYS bool is_on(const struct painted *p, int x, int y) { return x >= 0 && y >= 0 && x < p->wide && y < p->high; }
BOTH_WAYS int piece_at(const struct painted *p, int x, int y) { return !is_on(p, x, y) ? 0 : p->pieces ? p->pieces[(size_t)y * p->wide + x] : 1; }
BOTH_WAYS const uint8_t *color_at(const struct painted *p, int x, int y) { return p->colors[(size_t)whole_between(0, y, p->high - 1) * p->wide + whole_between(0, x, p->wide - 1)]; }

#define LEVEL 256                            /* brightness is counted in so many parts of one of the 255 levels */
/* So much of it is red, green and blue, as the eye takes them (the weights of BT.601, in 256ths). */
BOTH_WAYS int brightness_of(const uint8_t *c) { return 77 * c[0] + 150 * c[1] + 29 * c[2]; }
BOTH_WAYS int brightness(const struct painted *p, int x, int y) { return brightness_of(color_at(p, x, y)); }

#define TILE 32                              /* pixels, each way, of a tile in which something is counted: eight packed blocks, so that one of them does not decide */
BOTH_WAYS int tiles_of(int pixels, int side) { return (pixels + side - 1) / side; }    /* in a row or column of so many, the last of them cut off */

/* ---- Color and cover ---- */

/* Of what was drawn on black and once more on white: the more of the ground is seen, the further the two are apart. Both were rounded to whole levels, so the color comes from both:
 * from one alone the layer would be off by 2 levels here and there once it lies on another ground. */
BOTH_WAYS void color_and_cover(const uint8_t *on_black, const uint8_t *on_white, uint8_t *to)
{
    int ground = 0;
    for (int k = 0; k < 3; k++) ground += on_white[k] - on_black[k];
    const int cover = 255 - whole_between(0, (2 * ground + 3) / 6, 255);
    for (int k = 0; k < 3; k++) {
        const int twice = whole_between(0, on_black[k] + on_white[k] - 255 + cover, 2 * 255);    /* what it adds to a black ground */
        to[k] = (uint8_t)(cover ? whole_between(0, (255 * twice + cover) / (2 * cover), 255) : 0);
    }
    to[3] = (uint8_t)cover;
}

/* What is seen of a layer that lies over a picture. share: of 255 */
BOTH_WAYS uint8_t laid_over_by(int below, int above, int share) { return (uint8_t)((2 * (below * (255 - share) + above * share) + 255) / 510); }

/* ---- The nearest of the pixels that are marked ---- */

#define REACHES 8                            /* pixels; what is further away than that is far */
struct way_there { int8_t x, y; };           /* from the pixel to the nearest that is marked: FAR in x if there is none */
#define FAR_AWAY 127
BOTH_WAYS bool is_far(struct way_there w) { return w.x == FAR_AWAY; }

/* Of two that are equally near the upper one counts, and in one row the left one. */
BOTH_WAYS struct way_there nearest_marked(const uint8_t *marked, int wide, int high, int x, int y)
{
    struct way_there best;
    int nearest = REACHES * REACHES + 1;
    best.x = FAR_AWAY; best.y = 0;
    if (marked[(size_t)y * wide + x]) { best.x = 0; return best; }
    for (int dy = -REACHES; dy <= REACHES; dy++) for (int dx = -REACHES; dx <= REACHES; dx++) {
        const int away = dx * dx + dy * dy;
        if (away >= nearest || x + dx < 0 || y + dy < 0 || x + dx >= wide || y + dy >= high || !marked[(size_t)(y + dy) * wide + x + dx]) continue;
        nearest = away;
        best.x = (int8_t)dx; best.y = (int8_t)dy;
    }
    return best;
}

/* ---- Lines and edges of the drawing ---- */

#define INK_DARKER (20 * LEVEL)              /* a line of ink is at least so much darker than what lies on both its sides */
#define HARD_EDGE (32 * LEVEL)               /* from one pixel to the second next */
struct drawn_by { int ink, step; };          /* in LEVEL: how much darker it is than both its sides, and how much changes from one side to the other; the most of four ways through it */
BOTH_WAYS struct drawn_by drawn_at(const struct painted *p, int x, int y)
{
    const int here = brightness(p, x, y);
    struct drawn_by most;
    most.ink = most.step = 0;
    for (int k = 0; k < 4; k++) {
        const int dx = k == 1 ? 0 : 1, dy = k == 0 ? 0 : k == 3 ? -1 : 1;
        int one = 0, other = 0;
        for (int away = 2; away <= 3; away++) {
            const int a = brightness(p, x - away * dx, y - away * dy), b = brightness(p, x + away * dx, y + away * dy);
            one = a > one ? a : one; other = b > other ? b : other;
        }
        const int ink = (one < other ? one : other) - here, step = abs(brightness(p, x + dx, y + dy) - brightness(p, x - dx, y - dy));
        most.ink = ink > most.ink ? ink : most.ink; most.step = step > most.step ? step : most.step;
    }
    return most;
}
/* Where a soft edge has to stop, as beyond it something else is painted. */
BOTH_WAYS bool is_drawn_border(const struct painted *p, int x, int y) { const struct drawn_by d = drawn_at(p, x, y); return d.ink >= INK_DARKER || d.step >= HARD_EDGE; }

/* How much of a change is laid on, of 255: all of it where it is asked for, and round that less from pixel to pixel; but nothing beyond something drawn. to_asked: the way to the nearest
 * pixel that is asked for; stops: of each pixel, whether something is drawn there. */
#define FADES_OVER 3                         /* pixels; the owner's text allows 2 to 4 */
BOTH_WAYS uint8_t share_of_change(struct way_there to_asked, const uint8_t *stops, const uint16_t *pieces, int wide, int x, int y)
{
    const size_t here = (size_t)y * wide + x;
    if (!pieces[here] || is_far(to_asked) || pieces[(size_t)(y + to_asked.y) * wide + x + to_asked.x] != pieces[here]) return 0;
    if (!to_asked.x && !to_asked.y) return 255;
    const double away = sqrt((double)(to_asked.x * to_asked.x + to_asked.y * to_asked.y));
    if (away > FADES_OVER || stops[here]) return 0;
    const int steps = abs(to_asked.x) > abs(to_asked.y) ? abs(to_asked.x) : abs(to_asked.y);
    for (int k = 1; k < steps; k++) {
        const int sx = (2 * k * to_asked.x + (to_asked.x > 0 ? steps : -steps)) / (2 * steps), sy = (2 * k * to_asked.y + (to_asked.y > 0 ? steps : -steps)) / (2 * steps);
        const size_t there = (size_t)(y + sy) * wide + x + sx;
        if (stops[there] || pieces[there] != pieces[here]) return 0;
    }
    return (uint8_t)(255 * (1 - away / (FADES_OVER + 1)) + 0.5);
}

/* ---- The smaller sizes of a texture ---- */

/* Each pixel of the next smaller size is made of four. What changes in these four is added to it, in light and not in the bytes, as the eye sees the mean of light. So where nothing
 * changes it stays as the game has it, whatever filter that was made by. light: of each byte, from 0 to 65535. */
BOTH_WAYS uint8_t byte_of_light(const uint16_t *light, int is)
{
    int low = 0, high = 255;
    while (low < high) { const int middle = (low + high + 1) / 2; if (light[middle] <= is) low = middle; else high = middle - 1; }
    return (uint8_t)(low < 255 && light[low + 1] - is < is - light[low] ? low + 1 : low);
}
struct sizes { int large_wide, large_high, wide, high; };
BOTH_WAYS void make_smaller(const rgba *was_large, const rgba *is_large, const rgba *was_small, const uint16_t *light, struct sizes of, int x, int y, uint8_t *to)
{
    const uint8_t *was = was_small[(size_t)y * of.wide + x];
    for (int k = 0; k < 4; k++) to[k] = was[k];
    for (int k = 0; k < 3; k++) {
        int more = 0;
        bool changed = false;
        for (int i = 0; i < 4; i++) {
            const size_t at = (size_t)whole_between(0, 2 * y + i / 2, of.large_high - 1) * of.large_wide + whole_between(0, 2 * x + i % 2, of.large_wide - 1);
            changed = changed || is_large[at][k] != was_large[at][k];
            more += light[is_large[at][k]] - light[was_large[at][k]];
        }
        if (changed) to[k] = byte_of_light(light, whole_between(0, light[was[k]] + (more + (more < 0 ? -2 : 2)) / 4, 65535));
    }
}
