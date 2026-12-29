/* solve.c: solves the systems of equations that come out of a best fit, in place.
 * In:     a matrix that is the same mirrored, with numbers only near its middle line, and a right side
 * Out:    what solves it
 * Test:   tests/3_clear/test_clear.c */
#include "solve.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

#define AT(row, col) a[(size_t)(row) * (beside + 1) + (col) - (row) + beside]

/* Column by column, each taken off all behind it at once: what is taken off a number comes in the same order as row by row, and so it is the same to the last bit, but the innermost loop does several at a time. */
bool solve_take_apart(double *a, int rows, int beside)
{
    double *column = room_for(beside + 1, sizeof *column);
    bool right = true;
    for (int k = 0; k < rows && right; k++) {
        const int last = min(k + beside, rows - 1);
        if (!(AT(k, k) > 0)) { right = false; break; }
        const double root = AT(k, k) = sqrt(AT(k, k));
        for (int i = k + 1; i <= last; i++) column[i - k - 1] = AT(i, k) /= root;
        for (int i = k + 1; i <= last; i++) {
            double *row = &AT(i, k + 1);
            const double by = column[i - k - 1];
            for (int j = 0; j < i - k; j++) row[j] -= by * column[j];
        }
    }
    free(column);
    return right;
}

void solve_for(const double *a, int rows, int beside, double *x)
{
    for (int i = 0; i < rows; i++) {
        for (int k = max(i - beside, 0); k < i; k++) x[i] -= AT(i, k) * x[k];
        x[i] /= AT(i, i);
    }
    for (int i = rows - 1; i >= 0; i--) {
        for (int k = i + 1; k <= min(i + beside, rows - 1); k++) x[i] -= AT(k, i) * x[k];
        x[i] /= AT(i, i);
    }
}
