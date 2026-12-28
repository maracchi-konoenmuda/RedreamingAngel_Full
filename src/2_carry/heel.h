/* heel.h: how far a heel goes up: over the ball of a foot that stands no further than her own shoes leave room for, and of a foot in the air no further than its ankle can stretch.
 * In:     how a foot is turned in the room, and what holds it: the floor, or only the shin that it hangs from
 * Out:    the same foot, turned back as far as it has to be
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "skeleton.h"

/* How far a foot is tipped forward, heel up, about its own axis from side to side. goes: how it is turned from how she was built. In radians, as the next. */
double foot_tipped(struct quat goes);

/* So far a heel can go up from how she was built while the foot stands on its ball. Further up she stands on the tip of the shoe. */
double heel_room(const struct skeleton *s, int side);

/* How much of 1 the floor holds a foot whose ball is so many m over where it is as she stands. One that is well off the floor stays as it is. */
double heel_holds(double high);

/* holds: how much of 1 the floor holds it.
 * held_for: whose shoes it has been held for already, and then it goes back only by what hers leave less room; NULL: nobody's. */
struct quat heel_held(const struct skeleton *s, int side, struct quat round, double holds, const struct skeleton *held_for);

/* A foot in the air goes no further into the line of its shin than an ankle does. how_much: of 1, it is in the air. */
struct quat foot_hangs(const struct skeleton *s, int side, struct quat round, struct quat shin, double how_much);

/* Toes point no further down than the foot they are on: where that was held back, they would go on into the floor. */
struct quat toes_with_foot(const struct skeleton *s, int side, struct quat toes, struct quat foot);
