/* follow.h: how what hangs on a dancer goes along with her: it lags behind, swings on and hangs down as she leans, step by step, and is kept out of her.
 * In:     what hangs on her, and where all her bones are in each frame
 * Out:    how each piece is turned in each frame, as what it hangs on sees it
 * Test:   tests/3_swing/test_hang.c */
#pragma once
#include "hanging.h"
#include "led.h"
#include "stage.h"

/* still: it begins hanging still. Otherwise it goes on from where the stage has it in its first two frames, and as fast. turns: of each frame all pieces. */
void follow(struct hanging *h, const struct stage *s, const struct led *led, bool still, double rate, struct quat *turns);
/* What slips off a leg does so within a frame or two: evened out over a few frames before and after, nothing jumps. */
enum { EVENED_OVER = 8 };                            /* frames on either side, at most */
void follow_even(const struct hanging *h, const struct quat *turns, int count, struct quat *evened);
