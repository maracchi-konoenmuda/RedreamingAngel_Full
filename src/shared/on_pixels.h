/* on_pixels.h: works on all pixels of a painted picture: asks the graphics card, or does it on all cores.
 * In:     pictures, triangles on them, which pixels are asked for
 * Out:    of each pixel or tile what painted.h makes of it: the same bytes either way
 * Test:   tests/9_clean/test_pixels.c */
#pragma once
#include "card_asks.h"

void cover_of(const rgba *on_black, const rgba *on_white, size_t pixels, rgba *to);
void nearest_to_marked(const uint8_t *marked, int wide, int high, struct way_there *to);
enum { NOBODY = 0x7FFFFFFF };                /* the first triangle where there is none */
void triangles_on(const struct flat_triangle *those, int count, int wide, int high, int *first, int *how_many, uint8_t *turned);
void smoothed_along(const struct painted *of, rgba *to);
void smoothed_even(const struct painted *of, rgba *to);
int tiles_of(int pixels);                    /* in a row or column of so many */
void flaws_in(const struct painted *of, const rgba *smoothed, struct tile_flaws *to);
void moved_by(const struct painted *before, const struct painted *after, int64_t (*apart)[WAYS_MOVED]);
void tones_of(const struct painted *before, const struct painted *after, const uint8_t *asked, struct tile_tones *to);
void smaller_of(const rgba *was_large, const rgba *is_large, const rgba *was_small, struct sizes of, rgba *to);    /* colors as the eye sees them (sRGB) */
