/* joints.h: how far her joints bend: knees and elbows one way, and wrists no further than a wrist can.
 * In:     how she went, and how she goes with a change
 * Out:    the same, held where a joint would bend further than it can; and how a hand lies on its forearm, in words that somebody can think in
 * Test:   tests/2_change/test_change_hands.c
 *         Knees and elbows are tested by tests/2_change/test_change_limits.c. */
#pragma once
#include "kinds.h"

bool joints_hold(struct change *c, struct otherwise *goes, char why[REASON_ROOM]);    /* of the parts that are asked for. False: it is so much too far that nothing of what was wished is left */

/* How a hand lies on its forearm, in degrees and alike for both hands: 0 is as she was built, straight on with the thumb up if the forearm points ahead.
 * back: bent back, below 0 towards the palm; little: bent aside to the little finger, below 0 to the thumb; in: twisted as a palm turns down, below 0 as it turns up. */
struct wrist { double back, little, in; };
struct wrist wrist_of(const struct skeleton *s, int side, struct quat hand);       /* hand: as the forearm sees it */
struct quat wrist_turn(const struct skeleton *s, int side, struct wrist w);
double wrist_is_held(const struct skeleton *s, int side, struct quat was, struct quat goes);    /* by how many degrees a hand that lay so would be held if it were to lie otherwise */
