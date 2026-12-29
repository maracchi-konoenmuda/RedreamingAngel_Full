/* steadied.h: what the two halves of the kind "steady" tell each other: the ways of hips, trunk and arms, and the legs, which are steadied by themselves.
 * In:     the change that is being made, and by how many degrees at most
 * Out:    her legs on the calmest way, written into the change
 * Test:   tests/2_change/test_change_steady.c */
#pragma once
#include "kinds.h"

enum { AROUND = 40 };                                /* frames beyond both ends of the line that are looked at too, as a way could go anywhere in the ball at a free end; a ripple is shorter than 24 */

/* The way of each bone that is steadied, from AROUND frames before the line to as many after it. In the room; but that of a finger against what it hangs on, as hands stay shaped however arms go.
 * All of it as she goes in the default outfit. In another one each bone goes on being turned against that as it was: some bones of an arm have a movement of their own there and others borrow theirs,
 * and would not fit any more if one were steadied by itself. */
struct ways { struct change in_default; int frames; double **turns, *hips, *may; bool *is_finger; };    /* of each bone; NULL if it is not steadied. hips: NULL, or their place. may: times */

/* Frame f of the ways in the default outfit: as it was, and in p as she will be but for her legs, which hang on her hips as they did. round: room for all her bones. */
void ways_pose(const struct ways *w, int f, struct posed *was, struct posed *p, struct quat *round);
double leg_bent_by(const struct skeleton *s, int side, double degrees);    /* m from hip to ankle */

/* The legs, in three steps, as each one builds on what came before: first the feet, then the hips as their leashes say, then the knees. */
struct steady_legs;
struct steady_legs *steady_legs_feet(const struct ways *w, const struct body *hers, double degrees);    /* steadies how her feet are turned; NULL if no leg is asked for, or by 0 degrees. hers: she in the outfit that is changed */
bool steady_legs_ankle(const struct steady_legs *l, int side, int f, struct vec *ankle);    /* false, and ankle as it was, if that leg is not steadied */
void steady_legs_knees(struct steady_legs *l, const struct ways *w);    /* steadies how far her knees are swung round, once her hips are */
/* Puts her legs so into frame f of the change. p: the same frame with hips and trunk wholly as they will be. share: how much of the change is there. */
void steady_legs_lay(struct steady_legs *l, const struct ways *w, struct change *c, const struct posed *p, int f, double share);
void steady_legs_end(struct steady_legs *l, struct change *c);    /* tells what was done; l may be NULL */
