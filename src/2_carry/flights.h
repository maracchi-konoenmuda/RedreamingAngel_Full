/* flights.h: takes a dancer who leaps evenly over the floor, from where they take off to where they land.
 * In:     what was read of a dancer; which foot stands when
 * Out:    where hips and legs are while neither foot is on the floor
 * Test:   tests/2_carry/test_leaps.c */
#pragma once
#include "stands.h"

void flights_even(struct taken *t, const struct stands feet[SIDES]);
