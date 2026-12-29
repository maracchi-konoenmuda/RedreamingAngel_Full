/* chest.h: a soft chest that gives way to arms, in all frames of a dance at once, worked out by the graphics card.
 * In:     what is known of it and of the arms (src/shared/soft_at.h)
 * Out:    how far each column of it goes, and how deep an arm is still in it
 * Test:   tests/shared/test_soft_chest.c
 *
 * What the function does and gives back: src/shared/card_asks.h. */
#pragma once
#include "card_asks.h"

bool chest_solve(const struct soft_at *s);
