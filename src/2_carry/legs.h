/* legs.h: bends legs so that the feet come where they are to be, and has the hips come down where a leg is too short.
 * In:     where hips and ankles are to be, frame by frame, on a skeleton
 * Out:    how thighs and calves are turned; where the hips are then
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "skeleton.h"

/* ankles, offs: of each side; offs: from the hips to where the thigh begins. Over a few frames, so that nothing snaps. */
void hips_within_reach(const struct skeleton *s, struct vec *hips, struct vec *const offs[SIDES], struct vec *const ankles[SIDES], int count);

/* The knee bends about its own axis, which is its z, and the thigh is turned no further than that takes. thigh: how it is turned before, and then. */
void leg_bend(const struct skeleton *s, int side, struct quat *thigh, struct quat *calf, struct vec begins, struct vec ends);

/* Where a leg is stretched and drawn in again within one frame the foot goes there more softly: for a few frames the ankle is a little nearer to the hip. */
void knee_soften(const struct skeleton *s, int side, const struct vec *hip, struct vec *ankle, int count);

/* Weights of a bell that ends in 0: so many of them, an odd number. */
void bell(double *weights, int count);
