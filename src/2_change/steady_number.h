/* steady_number.h: steadies one number that is a thing of its own, such as how far a heel is lifted or a knee is swung out.
 * In:     the number, frame by frame, and how far it may go elsewhere at most
 * Out:    it on the calmest way: ripples are gone, and what is meant goes as far as it did, and when it did
 * Test:   tests/2_change/test_change_steady.c */
#pragma once
#include "calmest_way.h"
#include <stdbool.h>

/* way: radians, overwritten. within: more than 0. has_rest: at 0, and at each whole round, it lies at rest, as a shoe that is flat on the floor: there it stays. known: as calmest_way has it. */
void steady_number(double *way, int frames, double within, bool has_rest, struct known_way *known);

/* Has what is needed in single frames come and go softly: it begins twice so many frames before each of them, is wholly there in it, and is gone twice as many after it. */
void widen_softly(double *by, int frames, int ahead);
