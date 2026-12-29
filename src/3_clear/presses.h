/* presses.h: a side of a dancer's chest gives way to an arm that comes against it: set back as one piece, or turned inwards, no further than the arm asks and than it may.
 * In:     a dancer's body, chest and arms in each frame of a section
 * Out:    how far each side gives way in each frame, laid on these poses
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "shots.h"

struct at_press;                                             /* room for all frames, and what came of each so far */
struct at_press *press_begin(const struct shots *shots);
void press_end(struct at_press *at);
void press_anew(struct at_press *at, int frame);             /* what came of that frame no longer holds, as an arm lies otherwise in it */
enum { PRESS_TRIES = 4, PRESS_AT_LAST = 20 };              /* times: while arms are still being tried, where roughly is enough; and for what stays */
void press_all(struct shots *shots, struct at_press *at, int tries);    /* anew in all frames, from where the arms are now. tries: how often at most what evening out took is asked for again */
void press_none(struct shots *shots);                       /* her chest only lags behind, in all frames */
double too_deep(const struct shots *shots, const struct within *within);    /* m; how much deeper a point of an arm is in her than it may touch her */
void bell(int reach, double *weights);                       /* 2 reach + 1 weights that come to 1, by which what gives way comes and goes softly */
