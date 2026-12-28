/* warp.h: time that goes otherwise: which moment of a movement is seen in each frame. It only ever goes forwards, and never changes its pace at once.
 * In:     some moments, and in which frames they are to be seen; a movement
 * Out:    the moment that is seen in any frame; and how a bone is at a moment between two frames
 * Test:   tests/2_change/test_change.c */
#pragma once
#include "skeleton.h"

enum { MOST_KNOTS = 8 };
struct warp { int count; double at[MOST_KNOTS], seen[MOST_KNOTS], pace[MOST_KNOTS]; };    /* at: frames; seen: the moment that is seen then; pace: how fast it goes there, 1 as before */

/* at_ends: how fast it goes at both ends: 1 if it goes on from there and into what follows as before; 0 if that does not matter. names: which frame the first is, for what it says. */
bool warp_make(struct warp *w, double at_ends, int names, char why[REASON_ROOM]);
double warp_at(const struct warp *w, double frame);

struct vec place_seen(const struct vec *row, int count, double at);    /* on the curve through the frames around it */
struct quat turn_seen(const struct quat *row, int count, double at);   /* the same of turns, by the lines about which they go */
