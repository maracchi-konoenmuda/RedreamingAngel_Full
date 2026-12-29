/* soft_solve.h: works out how a soft chest gives way to arms, in all frames at once: the graphics card does it, or all cores do.
 * In:     the rows of soft_at.h that are given, and how many there are of each
 * Out:    of each frame and column how far it goes, in SOFT_FINEST; and of each frame how deep an arm is still in her (soft_left)
 * Test:   tests/shared/test_soft_chest.c */
#pragma once
#include "soft_at.h"

bool soft_solve(struct soft_at *s);                          /* s->steps and s->left: room for all frames. No other row that is written into has to be there. False if there is no memory for it */
