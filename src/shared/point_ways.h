/* point_ways.h: the ways that one point goes, such as a hand or a knee: from where it all but stands, turns off or turns back to where it does so next.
 * In:     where the point is in each frame, m; seen from whatever it is to go against
 * Out:    the first and the last frame of each way
 * Test:   tests/2_change/test_change_curve.c
 *         Of other joints than hands it is tested by tests/7_ways/test_ways.c. */
#pragma once
#include "exact.h"

enum { WAY_SHORTEST = 8 };                           /* frames; what is shorter is a hit, and is left out */
struct point_way { int from, to; };                  /* its first and its last frame */

void point_even(const struct vec *at, int count, struct vec *even);                       /* evened over a few frames, as its ways are looked for */
static inline double point_pace(const struct vec *at, int f) { return long_is(minus(at[f], at[f - 1])); }    /* m a frame */
/* A way begins and ends where the point is slowest. even: from point_even; ways: with room for as many as there are frames. How many there are. */
int point_ways(const struct vec *even, int count, struct point_way *ways);
