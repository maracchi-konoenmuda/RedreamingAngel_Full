/* goes_along.h: has a dancer's chest go along with a dance: it lags behind, gives way to an arm that comes against it, and what of the arm is too deep even so goes out at the elbow;
 *               and what is too deep even then comes out, hand and all, until it rests on her clothes.
 * In:     a dancer in all her outfits, her own clips, and some frames of her dance
 * Out:    the same dance with other keys for her chest in those frames, and for an arm whose elbow goes out or whose hand comes out; how far that went, and what is left
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "arms.h"
#include "own_clips.h"
#include "worn.h"

struct went_along {
    double set_back, turned[SIDES], elbow[SIDES];            /* at most; m, and rad */
    double ahead[SIDES], up[SIDES], wrist[SIDES];            /* m, at most; how far each hand comes ahead of her and up; and rad, by which that bends the wrist otherwise */
    double was_in, *is_in;                                   /* m; how deep a forearm or hand was in her clothes at most, and is in each frame. To be freed */
};

/* worn: in the default outfit, and then in others whose dances borrow from that; own and went: one for each of them. own: NULL for whom no chest goes along: then only her arms
 * keep clear. asked: of each arm; the hand of one that is to stay does not come out. first, count: counted from the first that worn looks at.
 * False if she has no bones or no keys for it, or no clip of hers moves them; then nothing is changed. */
bool chest_goes_along(struct worn *worn, int outfits, const struct own_clips *own, const struct arm_asked *asked, int first, int count, struct went_along *went, char why[REASON_ROOM]);
