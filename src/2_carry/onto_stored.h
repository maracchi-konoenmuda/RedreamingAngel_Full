/* onto_stored.h: step 1: a reading goes onto the skeleton that the movement is stored on, and gives way at both ends to what is there.
 * In:     what was read of all dancers in a stretch; the movement as it is
 * Out:    the movement in that stretch
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "beside.h"
#include "movement.h"
#include "taken.h"

struct on_stage {                        /* one dancer */
    struct vec mark;                     /* m */
    double larger;                       /* than the stored figure, by her legs */
    double shoulders;                    /* degrees; so much higher they are to go */
    struct skeleton skeleton;            /* her own */
    struct moves stands;                 /* how she stands in the game; its first frame counts */
    struct taken taken;
    struct movement movement;            /* the movement as it is */
    const struct foot_text *said;        /* of her feet, in frames of the movement */
    int said_count;
    struct moves moves;                  /* what comes out, of the whole stretch */
    bool *moved;                         /* of each bone of the stored skeleton, whether it goes otherwise than before */
};

void onto_stored(struct on_stage *all, int count, const struct stored *stored, const struct beside *beside, struct stretch of, const struct dance_text *text);
