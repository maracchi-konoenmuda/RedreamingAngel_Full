/* agreed.h: numbers that several programs go by alike: limits of the check, so that nobody makes what it then calls a fault, and what else has to be the same in two of them.
 * In:     nothing
 * Out:    the numbers. Why each limit is that much is said in src/6_check/limits.h; how deep an arm may be in clothes stands in clothes.h
 * Test:   tests/6_check/test_check.c */
#pragma once

enum { SOLE_MAY_BE_IN = 10 };       /* mm, in the floor */
enum { FOOT_MAY_BEND = 60 };        /* degrees by which a foot is turned on its shin from how she was built, all ways together */
enum { TURN_MAY_JUMP = 50 };        /* degrees by which a bone turns further from one frame to the next than from the one before to it */
enum { PLACE_MAY_JUMP = 50 };       /* mm; the same of where it is */

static const double FOOT_SLOW = 0.17, FOOT_LOW = 0.08;   /* legs a second, and legs above where the ball of a standing foot is: what is slower and lower is a planted foot */
static const double BENT_LEAST = 4, BENT_MOST = 150;    /* degrees that an elbow or a knee is bent at least and at most, as in the earlier project's held hands */
static const double STRETCHED = 0.998;                  /* of a leg's length: so far the hips let it be stretched */
/* Where the audience's eyes are, for the three to look at: they look at the middle of the stage, 1 m up, from so far away and down by so much. The review room's camera starts on the same line, but farther back. */
#define LOOKED_AT_UP 1.0f           /* m */
#define AUDIENCE_TILT 0.09f         /* radians */
#define AUDIENCE_DISTANCE 8.0f      /* m */
enum { OVER_AT_ENDS = 12 };         /* frames in which a section goes over at both ends into what is there, where that does not go slower by itself */
enum { ARM_GIVES_WAY = 24 };        /* frames before and after in which an arm gives way more and more, and less and less; 0.4 s */
