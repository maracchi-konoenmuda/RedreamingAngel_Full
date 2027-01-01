/* slower_way.c: finds, next to a way that goes too fast or sets off and stops too suddenly, the nearest one that does not.
 * In:     a way of so many numbers a frame, and how far it may go in a frame at most
 * Out:    the nearest way within that, and within what follows from it for how suddenly it may set off and stop
 * Test:   tests/2_change/test_change_soft_hands.c
 *
 * All frames are found at once. What counts is how far the way ends up from where it was (the squares of it), and a little how fast it goes, so that it is fastest in the middle and not at one speed.
 * Bounds are there for how far it goes in a frame, for how much that changes, and for how much that change changes. Each bound is a ball, so all of it is convex: there is one answer, and two ways that are nearly alike come out nearly alike.
 * When instead the fastest places were looked for and widened one after another, one of two hands that are each other's mirror came 8 frames late to the beat, and the other 3.
 * As it is the nearest way, what it needs more of time it takes as much before as behind, and where it turns back it does so when it did.
 * How: by turns the way that is nearest to what all bounds allow, one system of equations with numbers near its middle line only, and for each frame by itself what its bound allows (ADMM). */
#include "slower_way.h"
#include "memory.h"
#include "solve.h"
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/* These count the most that it may go in a frame as 1. By Drop 1, where 99 of 100 frames of a hand's fingers together have 30 to 33 degrees, change that by less than 8.6 and that again by less than 5.4. */
static const double CHANGES_BY = 0.23;               /* by so much at most what it goes in a frame is another in the next: 2.5 degrees of 11 */
static const double AGAIN_BY = 0.136;                /* and by so much at most that change is another: 1.5 degrees of 11 */
static const double IS_FAST = 0.5, FAST_COSTS = 3;   /* from where on going fast costs, and how much beside being off: with 10 wrists were fastest in the middle too, but twice as many frames had to go elsewhere */
enum { ORDERS = 4, STAY = ORDERS - 1, MOST_ROUNDS = 3000 };    /* where it is, how far it goes, how that changes, and how that change changes; and how many frames stay at either end, so that it goes over softly into what is beyond */
static const double WEIGHS[ORDERS] = { 1, 1, 4, 16 }, PULL = 0.3, FURTHER = 1.6;    /* these only say how quickly it is found: some 500 rounds */
static const double NEAR_ENOUGH = 2e-4;              /* 0.002 degrees of 11 */
static const double DIFFERENCES[ORDERS][ORDERS] = { { 1 }, { -1, 1 }, { 1, -2, 1 }, { -1, 3, -3, 1 } };

struct looked_for { int frames, numbers; const double *was; double *way, *equations, *allowed[ORDERS], *missed[ORDERS]; };    /* was: in which the most is 1; missed: by how much so far, in all rounds */

static bool stays(const struct looked_for *l, int f) { return f < STAY || f >= l->frames - STAY; }
static double difference(const double *way, int numbers, int order)
{
    double sum = 0;
    for (int k = 0; k <= order; k++) sum += DIFFERENCES[order][k] * way[k * numbers];
    return sum;
}

/* How long the numbers of a frame may be together, if they are so long. */
static double as_long(double is, int order)
{
    if (order == 1) return fmin(is > IS_FAST ? (PULL * is + FAST_COSTS * IS_FAST) / (PULL + FAST_COSTS) : is, 1);
    return fmin(is, order == 2 ? CHANGES_BY : AGAIN_BY);
}

static void build(const struct looked_for *l)
{
    double *a = l->equations;
    for (int order = 0; order < ORDERS; order++) for (int f = 0; f + order < l->frames; f++) for (int i = 0; i <= order; i++) for (int j = 0; j <= i; j++) {
        if (stays(l, f + i) || stays(l, f + j)) continue;
        a[(size_t)(f + i) * ORDERS + j - i + ORDERS - 1] += WEIGHS[order] * DIFFERENCES[order][i] * DIFFERENCES[order][j];
    }
    for (int f = 0; f < l->frames; f++) if (stays(l, f)) a[(size_t)f * ORDERS + ORDERS - 1] = 1;
}

/* One number of each frame, in the way that is nearest to what all bounds allow. right: room for all frames. */
static void nearest(const struct looked_for *l, int n, double *right)
{
    const int N = l->numbers;
    memset(right, 0, l->frames * sizeof *right);
    for (int order = 0; order < ORDERS; order++) for (int f = 0; f + order < l->frames; f++) {
        double to = l->allowed[order][f * N + n] - l->missed[order][f * N + n];
        for (int k = 0; k <= order; k++) if (stays(l, f + k)) to -= DIFFERENCES[order][k] * l->was[(f + k) * N + n];
        for (int k = 0; k <= order; k++) right[f + k] += WEIGHS[order] * DIFFERENCES[order][k] * to;
    }
    for (int f = 0; f < l->frames; f++) if (stays(l, f)) right[f] = l->was[f * N + n];
    solve_for(l->equations, l->frames, ORDERS - 1, right);
    for (int f = 0; f < l->frames; f++) l->way[f * N + n] = right[f];
}

/* What each bound allows of that, frame by frame. Gives back how far the way is off it at most. */
static double keep_bounds(const struct looked_for *l, int order)
{
    const int N = l->numbers;
    double most = 0;
    for (int f = 0; f + order < l->frames; f++) {
        double *allowed = l->allowed[order] + f * N, *missed = l->missed[order] + f * N, is = 0;
        for (int n = 0; n < N; n++) {
            missed[n] += FURTHER * difference(l->way + f * N + n, N, order) + (1 - FURTHER) * allowed[n];    /* now what is asked for */
            is += missed[n] * missed[n];
        }
        is = sqrt(is);
        const double share = order && is > 0 ? as_long(is, order) / is : 1;
        for (int n = 0; n < N; n++) {
            allowed[n] = order ? missed[n] * share : (l->was[f * N + n] + PULL * missed[n]) / (1 + PULL);
            missed[n] -= allowed[n];
            most = fmax(most, fabs(difference(l->way + f * N + n, N, order) - allowed[n]));
        }
    }
    return most;
}

static bool is_slow(const struct looked_for *l)
{
    for (int order = 1; order < ORDERS; order++) for (int f = 0; f + order < l->frames; f++) {
        double is = 0;
        for (int n = 0; n < l->numbers; n++) { const double d = difference(l->was + f * l->numbers + n, l->numbers, order); is += d * d; }
        if (sqrt(is) > (order == 1 ? IS_FAST : as_long(INFINITY, order))) return false;
    }
    return true;
}

void slower_way(double *way, int frames, int numbers, double most)
{
    const size_t all = (size_t)frames * numbers;
    double *was = room_for(all, sizeof *was), *right = room_for(frames, sizeof *right);
    struct looked_for l = { frames, numbers, was, way, room_for((size_t)frames * ORDERS, sizeof(double)) };
    for (size_t i = 0; i < all; i++) was[i] = way[i] / most;
    for (int order = 0; order < ORDERS; order++) {
        l.allowed[order] = room_for(all, sizeof(double));
        l.missed[order] = room_for(all, sizeof(double));
        for (int f = 0; f + order < frames; f++) for (int n = 0; n < numbers; n++) l.allowed[order][f * numbers + n] = difference(was + f * numbers + n, numbers, order);
    }
    build(&l);
    if (frames > 2 * STAY && !is_slow(&l) && solve_take_apart(l.equations, frames, ORDERS - 1)) {
        for (int round = 0; round < MOST_ROUNDS; round++) {
            double off = 0;
            for (int n = 0; n < numbers; n++) nearest(&l, n, right);
            for (int order = 0; order < ORDERS; order++) off = fmax(off, keep_bounds(&l, order));
            if (off < NEAR_ENOUGH) break;
        }
        for (size_t i = 0; i < all; i++) way[i] *= most;
    }
    for (int order = 0; order < ORDERS; order++) { free(l.allowed[order]); free(l.missed[order]); }
    free(l.equations);
    free(was);
    free(right);
}
