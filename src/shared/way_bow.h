/* way_bow.h: how far a way of a joint bows, how fast the joint goes on it, and how far it would bow by the shortest turn round the joint that carries it.
 * In:     where the joint is in each frame, m; how long her leg is; the first and the last frame of a way
 * Out:    the places in lengths of her own leg, evened out; speeds; the bow as a share of the straight line between both ends
 * Test:   tests/7_ways/test_ways.c
 *
 * What measures a way (7_ways) and what bows one (round_ways.c of 2_change) both go by this, so that a way that was bowed is measured as it was meant. */
#pragma once
#include "point_ways.h"

enum { BOW_REACH = 4 };                              /* frames: a place is evened by so many to both sides */

void joint_legs(const struct vec *at, int count, double leg, double *legs);      /* three numbers of each frame */
void joint_speeds(const double *legs, int count, double *speeds);                /* legs a second: from the frame before to the one after */
/* A way without the frames at its ends in which the joint stands. */
struct point_way way_moving(const double *speeds, struct point_way way);

double way_long(const double *legs, int from, int to);                           /* legs, along the way */
double way_straight(const double *legs, int from, int to);                       /* legs, from its first place to its last */
double way_bow(const double *legs, int from, int to);                            /* how far it is off that straight line at the most, as a share of it */
double shortest_bow(double straight, double reach);                              /* the bow of the shortest turn on a ball; reach: how long what carries the joint is, in legs */
