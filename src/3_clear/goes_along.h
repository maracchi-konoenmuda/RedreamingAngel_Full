/* goes_along.h: has a dancer's chest go along with a dance: it lags behind, gives way to an arm that comes against it, and what of the arm is too deep even so goes out at the elbow.
 * In:     a dancer in one outfit, her own clips, and some frames of her dance
 * Out:    the same dance with other keys for her chest in those frames, and for an arm whose elbow goes out; and how far that went
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "own_clips.h"
#include "worn.h"

struct went_along { double set_back, turned[SIDES], elbow[SIDES]; };    /* at most; m, and rad */

/* first, count: counted from the first that worn looks at. False if she has no bones or no keys for it, or no clip of hers moves them; then nothing is changed. */
bool chest_goes_along(struct worn *worn, const struct own_clips *own, int first, int count, struct went_along *went, char why[REASON_ROOM]);
