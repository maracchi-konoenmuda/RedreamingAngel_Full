/* steady_number.h: steadies one number that is a thing of its own, such as how far a heel is lifted or a knee is swung out.
 * In:     the number, frame by frame, and how far it may go elsewhere at most
 * Out:    it on the calmest way: ripples are gone, and what is meant goes as far as it did, and when it did
 * Test:   tests/2_change/test_change_steady.c */
#pragma once
#include <stdbool.h>

/* way: overwritten. within: more than 0. has_rest: 0 is where it lies at rest, as a shoe that is flat on the floor: there it stays. */
void steady_number(double *way, int frames, double within, bool has_rest);

/* Has what is needed in single frames be there from so many frames before each of them until as many after it, and come and go softly. */
void widen_softly(double *by, int frames, int ahead);
