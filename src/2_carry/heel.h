/* heel.h: how far a heel goes up over the ball of a foot that is on the floor: no further than her own shoes leave room for.
 * In:     how a foot is turned in the room, and how high its ball is over the floor
 * Out:    the same foot, turned back about its ball as far as it has to be
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "skeleton.h"

/* high: m, of the ball over where it is as she stands. A foot that is well off the floor stays as it is.
 * held_for: whose shoes it has been held for already, and then it goes back only by what hers leave less room; NULL: nobody's. */
struct quat heel_held(const struct skeleton *s, int side, struct quat round, double high, const struct skeleton *held_for);
