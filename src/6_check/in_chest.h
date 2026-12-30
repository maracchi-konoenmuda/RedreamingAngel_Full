/* in_chest.h: how deep an arm is still in a dancer's chest once that has given way as far as it can, in every frame of her dance.
 * In:     a dancer in one outfit with her dance
 * Out:    of each frame how deep, by which bone and of which arm
 * Test:   tests/6_check/test_check_chest.c */
#pragma once
#include "body.h"

struct in_chest {
    int frames;                      /* 0 if she has no chest that gives way */
    float *deep;                     /* m, in what is drawn, of the arm that is deepest; 0 if none is */
    const char **bone;               /* which of its bones, by the name in her file; NULL if none is */
    int8_t *side;                    /* LEFT or RIGHT; -1 if none is */
};

void in_chest_measure(const struct body *body, struct in_chest *in);    /* her files have to stay open as long as in. It takes a second or two */
void in_chest_take_over(const struct in_chest *from, struct in_chest *in);    /* of the same dance, which has to stay open as long as in */
void in_chest_free(struct in_chest *in);
