/* swung.h: finds each way of her elbows or her knees by itself, and how far the joint has to swing on it for the way to bow by so much more than the shortest turn does.
 * In:     how she goes in the default outfit, in the frames of a line and some around them; which joint, and by how much more the ways are to bow
 * Out:    of each frame by how many radians the joint is swung round the line from shoulder to hand, or from hip to ankle; and what was done with each way
 * Test:   tests/2_change/test_change_round_ways.c */
#pragma once
#include "kinds.h"

enum swung_joint { SWUNG_ELBOWS, SWUNG_KNEES };
enum way_ends { WAS_ROUND, IS_BOWED, FALLS_SHORT };  /* it bows enough by itself, and stays; it bows as far as was asked; it went as far as it may, or not at all */
struct swung_way {
    int side;
    struct frames frames;                            /* of the timeline: both stay */
    enum way_ends ends;
    bool does_not_pay;                               /* it falls short and stays, as a swing would move the joint far and hardly bow the way */
    double swing, moved;                             /* radians, in its middle, and by how many m the joint is moved where that is most; 0 if it stays */
    double over, over_now;                           /* by how much more than the shortest turn it bowed, and bows, as a share of the straight line */
};
struct swung {
    int count;
    struct swung_way *ways;                          /* those longer than 0.15 legs that lie in the line, side by side */
    int reach_out;                                   /* how many more begin before the line or end after it, and so stay */
    double *by[SIDES];                               /* radians, of each frame of the line; NULL for a side that is not asked for */
};

extern const double MOST_SWUNG[];                    /* radians, of each joint */
void swung_find(const struct change *c, enum swung_joint joint, double least, struct swung *swung);    /* all of it is worked out at once: no frame asks for the one before */
void swung_free(struct swung *swung);
