/* onto_stored.h: step 1: a reading goes onto the skeleton that the movement is stored on, and gives way at both ends to what is there.
 * In:     what was read of all dancers in a stretch; the movement as it is
 * Out:    the movement in that stretch
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "beside.h"
#include "stances.h"
#include "movement.h"
#include "taken.h"

/* Frames in which it goes over into the movement as it is: the reading comes in after the first, over the second; it goes out from so many before the end on, and is gone so many before it. */
enum { IN_FROM = 2, IN_OVER = 34, OUT_FROM = 42, OUT_BEFORE = 8 };

struct on_stage {                        /* one dancer */
    struct vec mark;                     /* m */
    double larger;                       /* than the stored figure, by her legs */
    double shoulders;                    /* degrees; so much higher they are to go */
    struct skeleton skeleton;            /* her own */
    struct moves stands;                 /* how she stands in the game; its first frame counts */
    struct taken taken;
    struct movement movement;            /* the movement as it is */
    struct said_of_feet said;
    struct moves moves;                  /* what comes out, of the whole stretch */
    struct stance_off stance;            /* how far the feet had to stand otherwise to each other than the dancer's */
    bool *moved;                         /* of each bone of the stored skeleton, whether it goes otherwise than before */
};

void onto_stored(struct on_stage *all, int count, const struct stored *stored, const struct beside *beside, struct stretch of, const struct dance_text *text);
