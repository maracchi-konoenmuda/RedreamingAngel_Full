/* learned.h: what a dancer does in all that the game's animators made for her: how far her joints bend, and how deep her limbs press into her.
 * In:     her clips, and the frames of her dance that are accepted
 * Out:    the limits of her figure. None is narrower than those in body_limits.h, as few clips are none that says what she can
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "figure.h"

void learned_take(const struct body *b, const bool *accepted, struct w_figure *f);
