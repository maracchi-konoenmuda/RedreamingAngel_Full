/* feet.h: keeps a foot that stands where it is on the floor, however she turns and goes over from one clip into the next.
 * In:     her pose, and how much of each foot stands in it
 * Out:    her legs bent so that the foot stays
 * Test:   tests/5_play/test_feet.c */
#pragma once
#include "pose.h"

enum { LEFT, RIGHT, FEET };
struct foot {
    bool held;
    float x, z;                      /* where the ball of the foot is held */
    float aside_x, aside_z;          /* m, that it is moved by from where the clips have it */
};

struct vector feet_ball(const struct character *her, const struct pose *pose, int foot);    /* on the stage */

/* stands: how much of what she does has a foot on the floor, from 0 to 1. lands: the clip that she goes over into, or is in, has it there. */
struct footing { float stands[FEET]; bool lands[FEET]; };

/* So much time has passed. pose: placed, by the clips alone. */
void feet_pass(struct foot feet[FEET], const struct character *her, const struct pose *pose, const struct footing *footing, float seconds);
void feet_bend_legs(const struct foot feet[FEET], const struct character *her, struct spot spot, struct pose *pose);    /* and places her anew */
