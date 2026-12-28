/* on_texture.h: what decides which triangles of somebody lie on a pixel of her texture, and which way round.
 * In:     triangles as they lie on the picture
 * Out:    the same from C and from the graphics card, in whole numbers
 * Test:   tests/9_clean/test_pixels.c
 *
 * Read by C and by CUDA. */
#pragma once
#include "both_ways.h"
#include <stdint.h>

#define PARTS_AS_BITS 8
#define PARTS_OF_PIXEL (1 << PARTS_AS_BITS)
#define NOBODY 0x7FFFFFFF                    /* the first triangle on a pixel where there is none: the largest int, so that any other is less */
struct flat_triangle { int32_t at[3][2]; };  /* its corners on the picture, in PARTS_OF_PIXEL; what goes beyond the picture's edge comes in again on the other side */
enum { TURNS_RIGHT = 1, TURNS_LEFT = 2 };

BOTH_WAYS int64_t side_of_edge(const int32_t *a, const int32_t *b, int64_t x, int64_t y) { return (int64_t)(b[0] - a[0]) * (y - a[1]) - (int64_t)(b[1] - a[1]) * (x - a[0]); }
BOTH_WAYS int way_it_turns(const struct flat_triangle *t) { const int64_t all = side_of_edge(t->at[0], t->at[1], t->at[2][0], t->at[2][1]); return all > 0 ? TURNS_RIGHT : all < 0 ? TURNS_LEFT : 0; }

/* Whether the middle of a pixel is in it. On an edge that two triangles share it is in one of them alone. */
BOTH_WAYS bool lies_on(const struct flat_triangle *t, int x, int y)
{
    const int64_t mx = (int64_t)x * PARTS_OF_PIXEL + PARTS_OF_PIXEL / 2, my = (int64_t)y * PARTS_OF_PIXEL + PARTS_OF_PIXEL / 2;
    const int way = way_it_turns(t);
    if (!way) return false;
    for (int k = 0; k < 3; k++) {
        const int32_t *a = t->at[way == TURNS_RIGHT ? k : (3 - k) % 3], *b = t->at[way == TURNS_RIGHT ? (k + 1) % 3 : (5 - k) % 3];
        const int64_t side = side_of_edge(a, b, mx, my);
        if (side < 0 || (side == 0 && !(b[1] < a[1] || (b[1] == a[1] && b[0] > a[0])))) return false;
    }
    return true;
}
BOTH_WAYS int pixel_under(int32_t at) { return (int)((at - PARTS_OF_PIXEL / 2) >> PARTS_AS_BITS); }    /* the last whose middle is not beyond it */
struct box_on { int left, top, right, bottom; };    /* pixels, the last ones too */
BOTH_WAYS struct box_on box_round(const struct flat_triangle *t)
{
    struct box_on b;
    int32_t least[2], most[2];
    for (int k = 0; k < 2; k++) {
        least[k] = most[k] = t->at[0][k];
        for (int i = 1; i < 3; i++) { least[k] = t->at[i][k] < least[k] ? t->at[i][k] : least[k]; most[k] = t->at[i][k] > most[k] ? t->at[i][k] : most[k]; }
    }
    b.left = pixel_under(least[0]); b.top = pixel_under(least[1]); b.right = pixel_under(most[0]); b.bottom = pixel_under(most[1]);
    return b;
}
BOTH_WAYS int come_in_again(int at, int size) { at %= size; return at < 0 ? at + size : at; }
