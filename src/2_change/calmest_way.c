/* calmest_way.c: finds the calmest way between walls: without ripples, still where it can be, and as smooth as there is room for.
 * In:     a way of so many numbers a frame, and round which spots and how far from them it may go
 * Out:    the calmest one
 * Test:   tests/2_change/test_change_steady.c
 *
 * Calm is what costs least: how long the way is, there and back, for each number by itself, and how much its pull changes from frame to frame (the squares of its third differences). The length has it stand still and not turn back for little,
 * the pull has it set off and arrive softly. In each frame it has to stay inside of all walls: what each costs rises towards it, and it is made thinner from round to round
 * (an inner-point way). In each round Newton's steps go to the least; as a frame only has to do with the three before it, each step is a system with numbers near its middle line only, and so as quick as the way is long. */
#include "calmest_way.h"
#include "memory.h"
#include "solve.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double LENGTH_COUNTS = 0.1;             /* against the pull. Tried on Verse 1: with 1 as many ripples go, but the ways get rougher by up to a fifth; with 0 she drifts twice as far where she holds a pose */
static const double HARDLY_GOES = 0.02;              /* a frame; what is shorter costs next to nothing, or the length would have a corner at 0, on which Newton's steps get stuck */
static const double FIRST_WALL = 1, THINNER = 6, LAST_WALL = 1e6;    /* how many times the cost counts against the walls: what the walls may still cost at the end is one for each frame, divided by the last */
enum { MOST_STEPS = 40, PULL = 3 };                  /* in a round, of which some 5 are needed; and how many frames back the pull of a frame reaches */
static const double IS_LEAST = 1e-2;                 /* a round ends as a step has so much left to win, of which each wall alone costs about 1 */
static const double THIRD[PULL + 1] = { -1, 3, -3, 1 };

struct calm { int frames, numbers, rows, beside, count; const struct wall *walls; double *pull; };    /* pull: the system of the third differences, as solve.h has it */

static double *cell(const struct calm *c, double *a, int row, int col) { return a + (size_t)row * (c->beside + 1) + col - row + c->beside; }

static void build_pull(struct calm *c)
{
    for (int f = 0; f + PULL < c->frames; f++) for (int i = 0; i <= PULL; i++) for (int j = 0; j <= i; j++) for (int n = 0; n < c->numbers; n++)
        *cell(c, c->pull, (f + i) * c->numbers + n, (f + j) * c->numbers + n) += THIRD[i] * THIRD[j];
}

static double at(const struct calm *c, const double *way, int f, int n) { return way[f * c->numbers + n]; }
static double off(const struct wall *w, const double *way, int row) { return (way[row] - w->middle[row]) * w->narrow[row]; }
static double room_left(const struct calm *c, const struct wall *w, const double *way, int f)    /* 1 in the middle, 0 at the wall */
{
    double left = 1;
    for (int n = 0; n < c->numbers; n++) { const double is = off(w, way, f * c->numbers + n); left -= is * is; }
    return left;
}

static double costs(const struct calm *c, const double *way, double counts)
{
    double pull = 0, length = 0, walls = 0;
    for (int f = 0; f < c->frames; f++) {
        for (const struct wall *w = c->walls; w < c->walls + c->count; w++) {
            const double left = room_left(c, w, way, f);
            if (!(left > 0)) return INFINITY;
            walls -= log(left);
        }
        for (int n = 0; n < c->numbers; n++) {
            if (f + 1 < c->frames) { const double goes = at(c, way, f + 1, n) - at(c, way, f, n); length += sqrt(goes * goes + HARDLY_GOES * HARDLY_GOES); }
            if (f + PULL < c->frames) { const double third = at(c, way, f + 3, n) - at(c, way, f, n) - 3 * (at(c, way, f + 2, n) - at(c, way, f + 1, n)); pull += third * third; }
        }
    }
    return counts * (pull / 2 + LENGTH_COUNTS * length) + walls;
}

/* The slope of the costs, and how it changes: slope and a are overwritten. */
static void slopes(const struct calm *c, const double *way, double counts, double *slope, double *a)
{
    const int N = c->numbers;
    memset(slope, 0, c->rows * sizeof *slope);
    for (size_t i = 0; i < (size_t)c->rows * (c->beside + 1); i++) a[i] = counts * c->pull[i];
    for (int f = 0; f < c->frames; f++) {
        for (const struct wall *w = c->walls; w < c->walls + c->count; w++) {
            const double left = room_left(c, w, way, f), *narrow = w->narrow + f * N;
            for (int n = 0; n < N; n++) {
                const double is = 2 * off(w, way, f * N + n) * narrow[n] / left;
                slope[f * N + n] += is;
                *cell(c, a, f * N + n, f * N + n) += 2 * narrow[n] * narrow[n] / left;
                for (int k = 0; k <= n; k++) *cell(c, a, f * N + n, f * N + k) += is * 2 * off(w, way, f * N + k) * narrow[k] / left;
            }
        }
        if (f + PULL < c->frames) for (int n = 0; n < N; n++) {
            const double third = at(c, way, f + 3, n) - at(c, way, f, n) - 3 * (at(c, way, f + 2, n) - at(c, way, f + 1, n));
            for (int i = 0; i <= PULL; i++) slope[(f + i) * N + n] += counts * THIRD[i] * third;
        }
        if (f + 1 < c->frames) for (int n = 0; n < N; n++) {
            const double goes = at(c, way, f + 1, n) - at(c, way, f, n), is_long = sqrt(goes * goes + HARDLY_GOES * HARDLY_GOES), pulls = counts * LENGTH_COUNTS * goes / is_long;
            const double by = counts * LENGTH_COUNTS * HARDLY_GOES * HARDLY_GOES / (is_long * is_long * is_long);
            slope[f * N + n] -= pulls;
            slope[(f + 1) * N + n] += pulls;
            *cell(c, a, f * N + n, f * N + n) += by;
            *cell(c, a, (f + 1) * N + n, (f + 1) * N + n) += by;
            *cell(c, a, (f + 1) * N + n, f * N + n) -= by;
        }
    }
}

/* How much of a step stays inside of all walls; a little less than would touch the first one. */
static double inside(const struct calm *c, const double *way, const double *step)
{
    static const double NOT_QUITE = 0.95;
    double most = 1;
    for (const struct wall *w = c->walls; w < c->walls + c->count; w++) for (int f = 0; f < c->frames; f++) {
        double long2 = 0, along = 0;
        const double left = room_left(c, w, way, f);
        for (int n = 0; n < c->numbers; n++) { const int row = f * c->numbers + n; const double s = step[row] * w->narrow[row]; long2 += s * s; along += s * off(w, way, row); }
        if (long2 > 0) most = fmin(most, NOT_QUITE * left / (along + sqrt(along * along + long2 * left)));
    }
    return most;
}

/* One of Newton's steps, shortened until it wins something; false if there is nothing left to win. */
static bool step_down(const struct calm *c, double *way, double counts, double *a, double *slope, double *step, double *tried)
{
    static const double LEAST_SHARE = 1e-9, WINS = 1e-4;    /* of a step, and of what its slope promises */
    slopes(c, way, counts, slope, a);
    for (int i = 0; i < c->rows; i++) step[i] = -slope[i];
    if (!solve_take_apart(a, c->rows, c->beside)) return false;
    solve_for(a, c->rows, c->beside, step);
    double wins = 0, is = costs(c, way, counts);
    for (int i = 0; i < c->rows; i++) wins -= slope[i] * step[i];
    for (double share = inside(c, way, step); share > LEAST_SHARE; share /= 2) {
        for (int i = 0; i < c->rows; i++) tried[i] = way[i] + share * step[i];
        if (costs(c, tried, counts) > is - WINS * share * wins) continue;
        memcpy(way, tried, c->rows * sizeof *way);
        return wins > IS_LEAST;
    }
    return false;
}

void calmest_way(double *way, int frames, int numbers, const struct wall *walls, int count)
{
    struct calm c = { frames, numbers, frames * numbers, PULL * numbers, count, walls, NULL };
    const size_t cells = (size_t)c.rows * (c.beside + 1);
    double *slope = room_for(c.rows, sizeof *slope), *step = room_for(c.rows, sizeof *step), *tried = room_for(c.rows, sizeof *tried), *a = room_for(cells, sizeof *a);
    c.pull = room_for(cells, sizeof *c.pull);
    build_pull(&c);
    for (double counts = FIRST_WALL; counts <= LAST_WALL * THINNER; counts *= THINNER) for (int k = 0; k < MOST_STEPS && step_down(&c, way, fmin(counts, LAST_WALL), a, slope, step, tried); k++) { }
    free(slope);
    free(step);
    free(tried);
    free(a);
    free(c.pull);
}
