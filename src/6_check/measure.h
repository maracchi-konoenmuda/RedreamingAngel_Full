/* measure.h: goes over a dance once and measures all that the checks ask of one dancer, frame by frame.
 * In:     a dancer in one outfit with her dance, and her mark
 * Out:    where her joints and soles are in each frame, how far her feet are bent and where they point, where face and eyes look, how far her hands are closed, and how deep her arms are in her clothes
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
    float *points[SIDES];            /* degrees; where each foot points on the stage, by the line across its sole: from its ankle to its toes would flip on tiptoe. 0 is to the audience, more is to the audience's right */
    struct vector *face_left;        /* the way to her own left through her head, 1 long, on the stage: her face looks square to it */
    float *face_up;                  /* degrees; how far her head is tipped back, 0 is level */
    float *eyes_aside;               /* degrees; how far her eyes are turned in her head from how she was built, to her left. NULL if she has none */
    float *closed[SIDES];            /* degrees; how far the four fingers of each hand are bent at root and middle together, in the mean: 0 is flat, a fist some 170. NULL if they have not all joints */
    struct vector *palms[SIDES];     /* the way out of each palm, 1 long, on the stage, by the wrist and the roots of index and little finger. NULL if she has not all of these */
    float *arms[SIDES];              /* m; how deep each forearm with its hand is in her clothes or body. NULL if there is no such arm, or nothing it could be in */
};

/* Another dance of the same dancer in the same outfit and on the same mark, measured already: where both are alike frame by frame, what was measured is taken over. */
struct like { const struct body *body; const struct measured *measured; };
void measure(const struct body *body, struct spot mark, const struct like *like, struct measured *measured);    /* like: NULL if there is none */
void measured_free(struct measured *measured);
