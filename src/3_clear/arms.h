/* arms.h: takes a dancer's arms out of her clothes and body: finds where one is too deep, has shoulder, elbow and wrist give way there, and lays that on her dance
 *         in all her outfits.
 * In:     a dancer in all her outfits, with her dance; where a hand touches something, and where an arm is to be left alone
 * Out:    the same dance with other keys for her arms in those frames; and what was done and what is left
 * Test:   tests/3_clear/test_clear.c */
#pragma once
#include "worn.h"

/* What is asked of one arm, for each frame that is looked at. */
struct arm_asked {
    double *held;                            /* how much of 1 the palm touches something, and is to stay where it is */
    struct vec *free;                        /* which way it may go all the same, 1 long as her pelvis was built; 0 long if none */
    bool *alone;                             /* the arm is not to be changed */
};

/* One run of frames in which an arm gave way. */
struct gave { struct frames of; double was_deep, is_deep, shoulder, elbow, wrist, quickest, palm_off; };    /* counted as worn does; m; rad, at most; quickest: from one frame to the next; palm_off: m, at most while it is wholly held, but for the way that is free */

/* worn: in the default outfit, and then in others whose dances borrow from that. Gives back how many runs there were; gave is to be freed. */
int arms_clear(struct worn *worn, int outfits, int side, const struct arm_asked *asked, struct gave **gave);
