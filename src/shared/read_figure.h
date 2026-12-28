/* read_figure.h: the figure of the AI model that read the dancers: how high its feet are as it stands, and what lays it on the studio's floor.
 * In:     joints in the studio, picture by picture: m, y up from the floor, seen by a camera that stands so high over 0, 0
 * Out:    the same joints, so large and so far away that the feet are on the floor
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "bone_name.h"
#include "exact.h"

extern const double READ_LEG, READ_ANKLE, READ_BALL, READ_TIPS;    /* m: from hip to ankle, and how high ankle, ball of the foot and tips of the toes are over the floor */

enum { FEET_JOINTS = 3 };    /* of one foot, in this order: ankle, ball, tips */

/* Moves all the joints, which hold those of the feet too. Gives back how many times as large as before she is. */
double read_onto_floor(struct vec *const *joints, int joint_count, struct vec *const feet[SIDES][FEET_JOINTS], int pictures, double camera_high);
