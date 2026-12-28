/* goes_out.h: how far an arm goes out for something that is nearly, or wholly, beyond it.
 * In:     how far away that is, and how far the arm goes at most
 * Out:    how far it goes. An elbow opens the quicker the straighter it is, so the last bit is given ever more slowly: else the forearm snaps as the arm runs out
 * Test:   tests/2_carry/test_leaps.c */
#pragma once
#include <math.h>

static double goes_out(double away, double most)              /* m, all */
{
    static const double LAST_BIT = 0.06;                     /* of the arm's length: over it an elbow opens from some 40 degrees */
    double bit = most * LAST_BIT, over = away - (most - bit);
    return over <= 0 ? away : most - bit * exp(-over / bit);
}
