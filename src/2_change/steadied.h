/* steadied.h: what the two halves of the kind "steady" tell each other: the ways of hips, trunk and arms, and the legs, which are steadied by themselves.
 * In:     the change that is being made, and by how many degrees at most
 * Out:    her legs on the calmest way, written into the change
 * Test:   tests/2_change/test_change_steady.c */
#pragma once
#include "calmest_way.h"
#include "kinds.h"

enum { AROUND = 40 };                                /* frames beyond both ends of the line that are looked at too, as a way could go anywhere in the ball at a free end; a ripple is shorter than 24 */

/* The way of each bone that is steadied, from AROUND frames before the line to as many after it. In the room; but that of a finger against what it hangs on, as hands stay shaped however arms go.
 * All of it as she goes in the default outfit. In another one each bone goes on being turned against that as it was: some bones of an arm have a movement of their own there and others borrow theirs,
 * and would not fit any more if one were steadied by itself. */
struct ways {
    struct change in_default;
    int frames;
    struct danced was; bool owns_was;        /* as she was in all of them: frames of the block, or a copy where they reach beyond it */
    struct otherwise will;                   /* as she will be, but for her legs, which hang on her hips as they did; followed */
    double **turns, *hips, *may;             /* of each bone; NULL if it is not steadied. hips: NULL, or their place. may: times */
    bool *is_finger;
    int *itself;                             /* of each bone, which one it is */
};

double leg_may_reach(const struct danced *was, int f, int side);    /* m from hip to ankle: no straighter than it was, or than a leg that is well bent */

/* The legs, in three steps, as each one builds on what came before: first the feet, then the hips as their leashes say, then the knees. */
struct steady_legs;
enum { WAYS_OF_LEGS = 14 };                          /* that are steadied: three numbers of a foot, three of its toes and one of a knee, on either side */
struct steady_legs *steady_legs_feet(const struct ways *w, double degrees, struct known_way *known);    /* steadies how her feet are turned; NULL if no leg is asked for, or by 0 degrees. known: NULL, or of each way of the legs */
bool steady_legs_ankle(const struct steady_legs *l, int side, int f, struct vec *ankle);    /* false, and ankle as it was, if that leg is not steadied */
void steady_legs_knees(struct steady_legs *l, const struct ways *w);    /* steadies how far her knees are swung round, once her hips are */
void steady_legs_free(struct steady_legs *l);        /* l may be NULL, here and in the next and the last one */
/* What was made is laid on her in one outfit after another: begun with her in it. */
void steady_legs_begin(struct steady_legs *l, const struct body *hers);
/* Puts her legs so into frame f of the change. p: the same frame with hips and trunk wholly as they will be. share: how much of the change is there. Several cores may lay a frame each. */
void steady_legs_lay(struct steady_legs *l, const struct ways *w, struct change *c, const struct posed *p, int f, double share);
void steady_legs_end(struct steady_legs *l, struct change *c);    /* tells what was done */
