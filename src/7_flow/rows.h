/* rows.h: how a dancer goes in a stretch of her dance, frame by frame: where each part of her is and how fast it goes, and how all that hangs lies and turns.
 * In:     a dancer with her dance, and the frames
 * Out:    rows of numbers, one for each frame
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "dancer.h"

static const double DEGREES = 57.29577951308232;   /* in a radian */

struct hanging {                     /* of one thing; NULL where the dance keys nothing of it */
    double *turns, *carried;         /* degrees a second: how fast its strands turn, and the bones that carry them; the mean of them all */
    struct vector *lies;             /* of each strand in each frame, the way from where it hangs to its end, on the stage and 1 long */
};
struct rows {
    struct frames frames;            /* as the timeline counts them; no more than the dance has */
    int count;
    double *places[BODY_PARTS][SIDES];    /* legs; three of each frame, evened out */
    double *speeds[BODY_PARTS][SIDES];    /* legs a second */
    double *turns[PART_HEAD + 1];    /* degrees a second: how fast hips, chest and head turn */
    double *whole;                   /* legs a second: the whole body, each part by its weight */
    double *slides[SIDES], *heights[SIDES];    /* of the balls of her feet: legs a second, and legs above where one that stands is */
    int thing_count;
    struct hanging *things;
};

/* begins: the frame of the timeline in which the dance's first one is shown. False if the dance has none of these frames. */
bool rows_take(const struct dancer *her, int begins, struct frames frames, struct rows *rows);
void rows_free(struct rows *rows);
