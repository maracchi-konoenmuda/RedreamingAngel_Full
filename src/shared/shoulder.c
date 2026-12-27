/* shoulder.c: how far a shoulder goes up with its arm, as the game's animators have it.
 * In:     how high the arm is
 * Out:    how far the shoulder is up, against how it was built
 * Test:   tests/6_check/test_check.c */
#include "shoulder.h"
#include "even.h"

/* Measured over some 160 clips of each of the three. */
static const double ARM_AT[] = { 0, 45, 60, 75, 90, 105, 120, 135, 150, 180 }, SHOULDER_RISES[] = { 2, 2, 4.5, 8, 11, 15, 20, 26, 31, 35 };    /* degrees */
enum { KNOWN = sizeof ARM_AT / sizeof *ARM_AT };
_Static_assert(KNOWN == sizeof SHOULDER_RISES / sizeof *SHOULDER_RISES, "one for each");

double shoulder_rises(double arm) { return between(arm, ARM_AT, SHOULDER_RISES, KNOWN); }
