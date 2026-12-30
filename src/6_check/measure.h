/* measure.h: goes over a dance once and measures all that the checks ask of one dancer, frame by frame.
 * In:     a dancer in one outfit with her dance, and her mark
 * Out:    where her joints and soles are in each frame, how far her feet are bent, and how deep her arms are in her clothes
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "body.h"

struct measured {
    int frames;
    struct vector *joints[JOINTS];   /* m, on the stage, in each frame */
    struct vector built[JOINTS];     /* as she was built */
    double ball_stands[SIDES], ankle_stands[SIDES];    /* m; how high the ball of a foot is while it stands, and how high over it the ankle is then: a heel may be high */
    float *soles[SIDES];             /* m; how high the lowest point of each shoe is. NULL if she has none */
    float *bends[SIDES];             /* degrees; how far each foot is turned on its shin from how she was built */
    float *arms[SIDES];              /* m; how deep each forearm with its hand is in her clothes or body. NULL if there is no such arm, or nothing it could be in */
};

void measure(const struct body *body, struct spot mark, struct measured *measured);
void measured_free(struct measured *measured);
