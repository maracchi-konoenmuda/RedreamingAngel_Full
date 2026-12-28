/* calm.c: tells what is danced from what only shakes, and has the latter go by its own slow way.
 * In:     where something is, or how it is turned, picture by picture, evened already
 * Out:    the same, calm where it hardly leaves its own slow way; where it goes further all is as it was, so that no accent is lost
 * Test:   tests/2_carry/test_carry.c */
#include "calm.h"
#include "even.h"
#include "memory.h"
#include <stdlib.h>

/* What stays so near to its own slow way only shakes, and goes by that alone; what goes further is danced, and stays as it was evened. With more the smallest moves are lost, with less some
 * dancers are seen to twitch as they stand: how much a reading shakes is not the same for all. */
static const double SHAKES_BY = 0.006, DANCES_BY = 0.014, SHAKES_ROUND = 1, DANCES_ROUND = 2.5;    /* m, m, degrees, degrees */
enum { DANCES_NEAR = 15 }; static const double DANCES_EVENED = 5;    /* pictures; so near to where something is danced all is as it was evened, and softly so */

/* rows: evened already, so many numbers for each picture; apart: how far two such rows of numbers are from each other. */
static double apart_in_place(const double *a, const double *b) { return long_is(minus(vec_of(a), vec_of(b))); }
static double apart_in_turn(const double *a, const double *b)
{
    double same = fabs(a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]) / fmax(sqrt(b[0] * b[0] + b[1] * b[1] + b[2] * b[2] + b[3] * b[3]), 1e-12);
    return 2 * acos(fmin(same, 1)) * DEGREES;
}
static void calm_what_shakes(double *rows, int n, int each, double (*apart)(const double *, const double *), double shakes, double dances)
{
    double *slow = room_for((size_t)n * each, sizeof *slow), *off = room_for(n, sizeof *off), *most = room_for(n, sizeof *most);
    even_columns(rows, n, each, SLOW_WAY, false, slow);
    for (int p = 0; p < n; p++) off[p] = apart(rows + (size_t)p * each, slow + (size_t)p * each);
    largest_near(off, n, DANCES_NEAR, most);
    for (int p = 0; p < n; p++) most[p] = eased((most[p] - shakes) / (dances - shakes));
    even_softly(most, n, DANCES_EVENED, off);
    for (int p = 0; p < n; p++) for (int k = 0; k < each; k++) { double *now = &rows[(size_t)p * each + k]; *now += (slow[(size_t)p * each + k] - *now) * (1 - off[p]); }
    free(slow);
    free(off);
    free(most);
}

void calm_places(struct vec *places, int count) { calm_what_shakes(&places->x, count, 3, apart_in_place, SHAKES_BY, DANCES_BY); }
void calm_turns(struct quat *turns, int count) { calm_what_shakes(&turns->x, count, 4, apart_in_turn, SHAKES_ROUND, DANCES_ROUND); }
