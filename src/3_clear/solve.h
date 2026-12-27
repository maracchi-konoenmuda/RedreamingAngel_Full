/* solve.h: solves the systems of equations that come out of a best fit, in place.
 * In:     a matrix that is the same mirrored, with numbers only near its middle line, and a right side
 * Out:    what solves it
 * Test:   tests/3_clear/test_clear.c */
#pragma once
#include <stdbool.h>

/* a: row by row, of each the numbers from beside so many before the middle line up to it: beside + 1 each. Taken apart once, it serves for any number of right sides. */
bool solve_take_apart(double *a, int rows, int beside);    /* false if there is no one solution */
void solve_for(const double *a, int rows, int beside, double *x);    /* x: the right side, and then what solves it */
