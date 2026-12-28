/* wrists.h: keeps a hand from going round about its forearm: what turns further than a wrist can is made narrower, and the bones in the forearm go along.
 * In:     how the hand and those bones are turned, frame by frame, as their parents see them
 * Out:    the same, calmed. The hand stays where it is
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "skeleton.h"
#include "touch.h"

/* which: of the two bones in a forearm that go along with a hand that turns, the upper one first. */
int wrist_part(const struct skeleton *s, int side, int which);    /* -1 if she has none */

/* built: how the hand was built. along: those two; NULL for one that she has not. */
void wrist_calm(struct quat *hand, struct quat built, struct quat *const along[PARTS_OF_WRIST], int frames);

double wrist_round(struct quat hand, struct quat built);    /* by how many degrees it is turned about the forearm, the short way round */

/* A hand that is turned further, by so much and then as it was: which of the two ways round it goes; by how many degrees about the forearm; and the bones there go along. */
struct quat wrist_way(struct quat by, struct quat was, struct quat built);
double wrist_turns(struct quat by, struct quat was);
void wrist_goes_along(const struct skeleton *s, struct moves *m, int side, int frame, double by);
