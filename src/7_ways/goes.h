/* goes.h: where eight joints of a dancer are in each frame, and how fast they go: elbows and wrists against her chest, knees against her pelvis, ankles against the stage.
 * In:     a dancer with her dance, and the frames
 * Out:    a row of places and one of speeds for each joint
 * Test:   tests/7_ways/test_ways.c */
#pragma once
#include "dancer.h"
#include "exact.h"

enum joint { ELBOW, WRIST, KNEE, ANKLE, JOINTS };
extern const char *const JOINT_WORDS[JOINTS];
struct goes {
    struct frames frames;            /* as the timeline counts them; no more than the dance has */
    int count;
    struct vec *at[JOINTS][SIDES];   /* m, as they are */
    double *legs[JOINTS][SIDES];     /* three of each frame, evened out, in lengths of her own leg */
    double *speeds[JOINTS][SIDES];   /* legs a second */
};

/* begins: the frame of the timeline in which the dance's first one is shown. False if the dance has none of these frames, or she lacks a bone, and why. */
bool goes_take(const struct dancer *her, int begins, struct frames frames, struct goes *goes, char why[REASON_ROOM]);
void goes_free(struct goes *goes);
