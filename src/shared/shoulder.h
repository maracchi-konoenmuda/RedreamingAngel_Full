/* shoulder.h: how far a shoulder goes up with its arm, as the game's animators have it.
 * In:     how high the arm is
 * Out:    how far the shoulder is up, against how it was built
 * Test:   tests/6_check/test_check.c */
#pragma once

double shoulder_rises(double arm);    /* both in degrees; an arm that hangs is at 0, a level one at 90 */
