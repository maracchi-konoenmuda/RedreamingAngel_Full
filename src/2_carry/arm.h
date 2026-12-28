/* arm.h: bends one arm so that its palm comes somewhere: first the shoulder girdle helps a little, then the elbow bends, one way only.
 * In:     how somebody's bones go; where the palm is to be, which way it looks, and how much of the way there it goes in a frame
 * Out:    the same with that arm bent; and by how much it is too short
 * Test:   tests/2_carry/test_reach.c */
#pragma once
#include "bend.h"

struct goal { struct vec at, palm, elbow; };             /* in the room: where the middle of the palm is to be, which way the palm looks, and to where the elbow goes */

struct vec arm_grip(const struct skeleton *s, int side);    /* the middle of the palm, as the hand sees it */
struct vec palm_at(const struct posed *p, int side);
struct vec palm_looks(const struct posed *p, int side);

/* So hard it is for her wrist if the arm is bent for it, in that frame: 1 if the hand is turned about the forearm, or bent, as far as it goes well, and far more beyond. p is bent after it. */
double arm_strain(struct posed *p, int side, const struct goal *g);

/* One goes frame by frame from where the hand is held outwards, with the same way, which is not begun at first. p: that frame. share: of 1. */
enum { PARTS_OF_ARM = 4 };
struct arm_way { bool begun; struct quat by[PARTS_OF_ARM]; };
double arm_put(const struct skeleton *s, struct moves *m, struct posed *p, int side, int f, const struct goal *g, double share, struct arm_way *way);    /* by how much the arm is too short, m */
