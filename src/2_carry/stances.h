/* stances.h: where on the floor each foot stands, for all stands of a section at once, so that the feet stand to each other as the dancer's do.
 * In:     where the balls of the dancer's feet are, frame by frame; from when until when each foot stands; and the spots that are settled already, at the ends
 * Out:    a spot for each stand
 * Test:   tests/2_carry/test_stances.c */
#pragma once
#include "stands.h"

/* One foot: its stands, and for each where it is. settled: the dance beyond the end has it there. */
struct stood { struct stands stands; struct vec *spots; bool *settled; };

extern const double MOST_OFF;                                /* m; so far they may at most, unless there are too few steps for it */

/* How far the feet stand otherwise to each other than the dancer's at most, and since which frame. */
struct stance_off { double by; int frame; };                 /* m */

/* Fills in the spots that are not settled, x and z of them; y stays. balls: as large as the stage has them. */
struct stance_off stances_find(struct vec *const balls[SIDES], struct stood feet[SIDES]);
