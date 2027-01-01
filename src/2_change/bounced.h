/* bounced.h: how somebody's hips go up and down on the beat, for the kinds that make more of that or less.
 * In:     a change that is being made
 * Out:    of each frame how high her hips are against their own middle over a beat, and how far that goes as a rule
 * Test:   tests/2_change/test_change_bounce.c */
#pragma once
#include "kinds.h"

enum { A_BEAT = 11, SEEN_AROUND = 3 * A_BEAT };      /* frames; the middle is that of a bell so wide: a bounce on each beat of 23 frames counts wholly against it, one on every other by two thirds, and a slow way down not at all */
enum { A_WHILE = 30 };                               /* frames; how high she bounces as a rule is asked of so wide a bell */

double *evened(const double *way, int count, int wide);    /* by a bell; beyond the ends it stays as it is there. To be freed, as the next two */
double *hips_off(const struct change *c);            /* m above their own middle; below 0 under it */
double *as_a_rule(const double *off, int count);     /* how far off its middle a wave goes that is as strong as this one is around each frame */
