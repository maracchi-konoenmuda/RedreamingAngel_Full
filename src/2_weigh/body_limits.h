/* body_limits.h: every limit of what a body can, and how firmly each thing holds when not all can be had at once; and why it is that much.
 * In:     nothing
 * Out:    the numbers, each with a name
 * Test:   tests/2_weigh/test_weigh.c
 *
 * What goes by the size of a figure is told in legs, the length from hip to ankle along the bones: 0.68 m of the smallest, 0.86 of the tallest with her heels. */
#pragma once
#include "weighed.h"

/* The most by which a place on her changes its way from one frame to the next, and by which it goes, in legs: about the most in Drop 1, which the game's animators made. */
static const double HIPS_CHANGE = 0.0145, HIPS_FAST = 0.045, NOSE_CHANGES = 0.02, NOSE_FAST = 0.06, ELBOW_CHANGES = 0.044, ELBOW_FAST = 0.075, HAND_CHANGES = 0.035, HAND_FAST = 0.12,
                    TIP_CHANGES = 0.045, TIP_FAST = 0.15, KNEE_CHANGES = 0.045, KNEE_FAST = 0.09, FOOT_CHANGES = 0.057, FOOT_FAST = 0.13;

/* So deep the round pieces may be in each other at the least, m: they are only about as thick as she is, and skin gives way. What her own clips have deeper, she may too. */
static const double ARM_MAY_BE_IN_BODY = 0.04, HANDS_MAY_BE_IN = 0.02, LIMB_MAY_BE_IN = 0.01;

/* What counts as much as any other fault does: hips that go that much elsewhere, m. One camera sees surely where somebody is across its picture and how high, and badly how far away. */
static const double HIPS_STAY_ACROSS = 0.03, HIPS_STAY_UP = 0.03, HIPS_STAY_AWAY = 0.12;
static const double HIPS_EVEN = 0.0003;      /* m from one frame to the next by which that begins or ends: so it comes and goes over some ten frames */

/* The same of each bone that is turned further, radians, about its own three axes as the bone before it sees them. Back and head hold the pose and give least; arms and legs follow. */
struct stays { double x, y, z; };
static const struct stays STAYS[W_CLAVICLE + W_OF_A_SIDE] = {
    { 0.1, 0.1, 0.1 }, { 0.08, 0.08, 0.08 }, { 0.08, 0.08, 0.08 }, { 0.08, 0.08, 0.08 }, { 0.12, 0.12, 0.12 }, { 0.2, 0.2, 0.2 },
    { 0.1, 0.1, 0.1 }, { 0.35, 0.35, 0.35 }, { 0.2, 0.05, 0.4 }, { 0.25, 0.25, 0.25 },
    { 0.6, 0.6, 0.6 }, { 0.03, 0.03, 0.8 }, { 0.4, 0.4, 0.4 }, { 0.2, 0.2, 0.2 },    /* a knee bends about its z alone, and an elbow all but so */
};
static const double EVEN_OF_STAY = 0.01;     /* of that, from one frame to the next: as with the hips */

#define ON_THE_FLOOR 0.015                   /* m; a sole whose lowest corner is no higher than that carries her */
enum { FLIES_FOR = 7 };                      /* frames; who is off the floor for less has only changed feet */

/* Why three of these are not less. flies, 0.002 m or 7 m/s2: in the small hops of Drop 1 a single frame, 5294, is up to 6.8 m/s2 off the way of a stone.
 * bent, 0.2 or 11 degrees beyond what was learned, which has 7 to spare already: of the game's clips, each held against all the others of the same dancer, 185 of 47503 frames go further than that, and 1554
 * further than 0.05; one that goes further, by 0.24, is no more than standing about, MC_Stand_Idle01_Loop. And for folded arms: W_FOLDED in src/shared/weighed_pulls.h. */
/* From where on something is a fault, and how far it is brought back once it is one: a little further, so that it does not stop right where it is still seen.
 * falls no further than 0.05: around a fault sound frames are brought back as far, and with 0.03 a raised leg swung out by 10 cm as a counterweight that nobody needed. */
static const struct w_limits SEEN = { .slides = 0.012, .in_floor = 0.01, .falls = 0.06, .flies = 0.002, .pushed = 0.0045, .through = 0.012, .bent = 0.2, .changed = 1.25, .fast = 1.2, .floats = ON_THE_FLOOR },
                             PULLED = { .slides = 0, .in_floor = 0.004, .falls = 0.05, .flies = 0.0001, .pushed = 0.0035, .through = 0.002, .bent = 0.1, .changed = 1, .fast = 1, .floats = 0.01 };

/* 1 over what counts as much as any other fault does: m; m; m; m from one frame to the next three times; m; radians; m; m. */
static const struct w_firm FIRM = { .spot = 1 / 0.001, .heel = 1 / 0.004, .floor = 1 / 0.002, .changed = 1 / 0.001, .fast = 1 / 0.003, .falls = 1 / 0.006, .flies = 1 / 0.0002, .through = 1 / 0.003, .bent = 1 / 0.05, .tie = 1 / 0.003, .looks = 1 / 0.01 };
