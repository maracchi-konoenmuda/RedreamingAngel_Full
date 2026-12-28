/* solve.c: solves the systems of equations that come out of a best fit, in place.
 * In:     a matrix that is the same mirrored, with numbers only near its middle line, and a right side
 * Out:    what solves it
 * Test:   tests/3_clear/test_clear.c */
#include "solve.h"
#include <math.h>
#include <stdlib.h>

#define AT(row, col) a[(size_t)(row) * (beside + 1) + (col) - (row) + beside]

bool solve_take_apart(double *a, int rows, int beside)
{
    for (int i = 0; i < rows; i++) for (int j = max(i - beside, 0); j <= i; j++) {
        double sum = AT(i, j);
        for (int k = max(i - beside, 0); k < j; k++) if (k >= j - beside) sum -= AT(i, k) * AT(j, k);
        if (j == i && !(sum > 0)) return false;
        AT(i, j) = j < i ? sum / AT(j, j) : sqrt(sum);
    }
    return true;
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
