/* joint_ways.h: the ways of a dancer's joints, and how each goes: how far it bows, how evenly it is spaced, and its tame, tsume and settle.
 * In:     where her joints are and how fast, and the frames that are asked for
 * Out:    a list of ways with their numbers
 * Test:   tests/7_ways/test_ways.c */
#pragma once
#include "goes.h"

struct joint_way {
    int dancer, joint, side;
    struct frames frames;            /* of the timeline */
    double length, chord;            /* legs: along the way, and straight from its first place to its last */
    double bow;                      /* how far it is off that straight line at the most, as a share of it */
    double over;                     /* of an elbow and a knee: by how much that is more than the bow of the shortest turn round shoulder or hip */
    double pace, fastest_at;         /* its fastest speed over its mean one; after which share of its time that is */
    int slow;                        /* frames right before the tsume in which it is slow, but goes on */
    int tame;                        /* the same if they are enough for a tame; 0 if it has none */
    double slowest;                  /* the slowest it gets right before the tsume, as a share of its fastest */
    struct frames tsume;
    double tsume_time, tsume_length; /* shares of the way */
    int settle;                      /* frames */
};
struct joint_ways { int count; struct joint_way *all; };    /* all 0 at first */

/* Adds the ways whose fastest moment lies in these frames, joint by joint. beat: in frames. */
void joint_ways_add(struct joint_ways *ways, int dancer, const struct goes *goes, struct frames asked, double beat);
