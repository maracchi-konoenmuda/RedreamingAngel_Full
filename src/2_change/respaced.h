/* respaced.h: finds each way of her arms by itself, and at which moment of its own way an arm is to be shown in each frame, for the way to have a tsume or a tame.
 * In:     how she goes in the default outfit, in the frames of a line and some around them; how fast a tsume is to be, or how long a tame is and how far she creeps in it
 * Out:    of each arm and each frame the moment that is seen then; and what was done with each way
 * Test:   tests/2_change/test_change_spacing.c */
#pragma once
#include "kinds.h"

enum spaced { SPACED_TSUME, SPACED_TAME };
struct spacing { enum spaced for_a; double pace, beats, share; };    /* pace: of a tsume, its fastest speed over its mean one; beats, share: of a tame, how long it is, and which share of the way's length she creeps in it */
enum spaced_ends { STAYS_AS_IT_IS, IS_SPACED, IS_SHORT_OF_IT };     /* it has what was asked for, or never stood before; it has it now; it went as far as it could, or not at all */
struct spaced_way {
    int side;
    struct frames frames;                            /* of the timeline: the arm is in both where it was */
    enum spaced_ends ends;
    double was, is;                                  /* its pace */
    int tame;                                        /* frames right before the way in which she creeps now */
};
struct respaced {
    int count;
    struct spaced_way *ways;                         /* those longer than 0.15 legs that lie in the line, side by side */
    int rest, reach_out;                             /* how many more stay as the hand rests on her there, and as they begin before the line or end after it */
    double *seen[SIDES];                             /* which moment is seen in each frame of the line, both counted from its first; NULL for a side that is not asked for */
};

void respaced_find(const struct change *c, struct spacing asked, struct respaced *r);    /* all of it is worked out at once: no frame asks for the one before */
void respaced_free(struct respaced *r);
