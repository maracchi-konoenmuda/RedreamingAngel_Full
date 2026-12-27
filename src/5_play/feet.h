/* feet.h: keeps a planted foot where it is on the floor, however she turns and goes over from one clip into the next.
 * In:     her pose, and which feet are planted in it
 * Out:    her legs bent so that the foot stays
 * Test:   tests/5_play/test_feet.c */
#pragma once
#include "pose.h"

enum { LEFT, RIGHT, FEET };
struct foot {
    bool planted;
    struct vector at;                /* where the ball of the foot is to be. While it is planted, x and z stay as they are */
    float aside_x, aside_z;          /* m, that this is from where the mix of the clips has it */
    float lifts;                     /* m of that, to come back through the air */
    float sinks;                     /* m, that her hips go down so that the leg reaches it */
};

struct vector feet_ball(const struct character *her, const struct pose *pose, int foot);    /* on the stage */

/* What the clips that are mixed say of her feet, each by its share. stands: how much of them has a foot on the floor, from 0 to 1. lands: the last has it there.
 * high: m, how high the ball is. In the mix of the bones it comes lower than in any of the clips: halfway between a leg before her and one behind her is one straight down. */
struct footing { float stands[FEET]; bool lands[FEET]; float high[FEET]; };

/* So much time has passed. pose: the mix of the clips, placed. */
void feet_pass(struct foot feet[FEET], const struct character *her, const struct pose *pose, const struct footing *footing, float seconds);
/* As the feet are between two passes that follow each other, a share of the way from the one to the other. Nothing is decided there: planted is a foot that is so in both. */
void feet_between(const struct foot before[FEET], const struct foot after[FEET], float share, struct foot between[FEET]);
void feet_bend_legs(const struct foot feet[FEET], const struct character *her, struct spot spot, struct pose *pose);    /* and places her anew */
