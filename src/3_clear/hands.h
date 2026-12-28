/* hands.h: brings a dancer's hands out of her clothes: finds the shortest way ahead of her and up on which hand and forearm only rest on her, for all her outfits at once.
 * In:     a dancer in all her outfits, in each frame of a section, with her chest as it gives way; where a hand is to stay
 * Out:    how far each hand comes ahead and up in each frame, laid on these poses, and her chest as it gives way then
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "arms.h"
#include "presses.h"

/* A dancer in one outfit, and what her chest does. */
struct wears { struct shots s; struct at_press *press; };

void set_arms(struct wears *wears);                          /* as far as the elbows and the hands go now, in all frames */

struct coming;                                               /* how far each hand has to come out in each frame, and how far it may */
struct coming *hands_begin(const struct shots *shots, const struct arm_asked *asked, int first);    /* asked: of each arm; the hand of one that is to stay does not come out. first: the section's first frame, as asked counts */
void hands_find_way(struct wears *all, int outfits, struct coming *coming);    /* from where the arms are in the dance, with the elbows as they are now */
void hands_rest(struct wears *all, int outfits, struct coming *coming);        /* what is still too deep goes on a little, until all only rests on her */
const double *hands_as_one(const struct coming *coming);        /* of 1, in each frame: how much both hands go as one */
void hands_end(struct coming *coming);
