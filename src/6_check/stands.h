/* stands.h: how high a dancer's foot is while it stands, by all that she dances.
 * In:     where her joints are in each frame, and as she was built
 * Out:    how high the ball of each foot is then, and how high over it the ankle
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "measure.h"

void stands_take(struct measured *measured, int side);
