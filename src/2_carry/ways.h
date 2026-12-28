/* ways.h: where each dancer goes on our stage: her own way as read, and what is added slowly, so that each is on the whole where the studio's floor has her there,
 *         and none comes too near to another.
 * In:     where the hips of all of them are, frame by frame; where the present movement has them at both ends; the lines "elsewhere" of the dance's text
 * Out:    what is added for each
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "taken.h"

struct way {
    int dancer;                          /* which of dance_text.dancers */
    const struct vec *hips;              /* as read, m, as if her leg were READ_LEG long */
    double strides;                      /* so many times as long hers are on the stage */
    double legs, larger;                 /* how long the dancer's own legs are, see taken.h; and how large she is against the figure that the movement is stored on */
    struct vec before, after;            /* m on the stage; where her hips are at the first frame, and at the one after the last */
    struct vec *added;                   /* what comes out; m on the stage. Up nothing is added */
    struct vec *elsewhere;               /* and how much of that is by lines "elsewhere" */
};
void ways_find(struct way *ways, int count, struct stretch of, const struct dance_text *text);
