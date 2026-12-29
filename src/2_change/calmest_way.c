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

struct calm { int frames, numbers, rows, beside, count; const struct wall *walls; double *pull; int held[2]; };    /* pull: the system of the third differences, as solve.h has it; held: how many frames stay as they are, at the begin and at the end */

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
/* What is held has no slope and hangs on nothing, so that a step leaves it where it is. */
static void hold_ends(const struct calm *c, double *slope, double *a)
{
    for (int row = 0; row < c->rows; row++) for (int col = row - c->beside < 0 ? 0 : row - c->beside; col <= row; col++) {
        const bool is_held = col < c->held[0] * c->numbers || row >= c->rows - c->held[1] * c->numbers;
        if (is_held) *cell(c, a, row, col) = row == col;
    }
    for (int row = 0; row < c->rows; row++) if (row < c->held[0] * c->numbers || row >= c->rows - c->held[1] * c->numbers) slope[row] = 0;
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
    if (c->held[0] || c->held[1]) hold_ends(c, slope, a);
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

/* The way between walls. held: so many frames at either end stay as they are, which ties the way to what goes on beyond them; at least PULL, or 0. False if it does not begin inside of the walls. */
static bool find_way(double *way, int frames, int numbers, const struct wall *walls, int count, const int held[2])
{
    struct calm c = { frames, numbers, frames * numbers, PULL * numbers, count, walls, NULL, { held[0], held[1] } };
    const size_t cells = (size_t)c.rows * (c.beside + 1);
    if (costs(&c, way, 0) == INFINITY) return false;
    double *slope = room_for(c.rows, sizeof *slope), *step = room_for(c.rows, sizeof *step), *tried = room_for(c.rows, sizeof *tried), *a = room_for(cells, sizeof *a);
    c.pull = room_for(cells, sizeof *c.pull);
    build_pull(&c);
    for (double counts = FIRST_WALL; counts <= LAST_WALL * THINNER; counts *= THINNER) for (int k = 0; k < MOST_STEPS && step_down(&c, way, fmin(counts, LAST_WALL), a, slope, step, tried); k++) { }
    free(slope);
    free(step);
    free(tried);
    free(a);
    free(c.pull);
    return true;
}

/* ---- What is known from the last time ---- */

static const double SAME_WALL = 1e-4;                /* of how far the way may go: some ten-thousandths of a degree, or thousandths of a millimeter */
static const double NOT_FELT = 0.01;                 /* of the same: where the way comes out as near as this to where it was, nothing is felt any more of what is new */
enum { FELT = 48, LOOKS_AT = 12 };                   /* frames around what is new that are looked for again at first; and how many of them, at either end, tell whether that was enough */

static void forget_way(struct known_way *k)
{
    for (int i = 0; i < k->count; i++) { free(k->walls[i].middle); free(k->walls[i].narrow); }
    free(k->way);
    *k = (struct known_way){ 0 };
}
void known_ways_free(struct known_ways *k)
{
    for (int i = 0; i < k->count; i++) forget_way(&k->of[i]);
    free(k->of);
    *k = (struct known_ways){ 0 };
}
void known_ways_room(struct known_ways *k, int count)
{
    if (k->count == count) return;
    known_ways_free(k);
    *k = (struct known_ways){ count, room_for(count, sizeof *k->of) };
}

static void learn(struct known_way *k, const double *way, int frames, int numbers, const struct wall *walls, int count)
{
    const size_t all = (size_t)frames * numbers;
    forget_way(k);
    *k = (struct known_way){ frames, numbers, count, { { 0 } }, room_for(all, sizeof *k->way) };
    memcpy(k->way, way, all * sizeof *way);
    for (int i = 0; i < count; i++) {
        k->walls[i] = (struct wall){ room_for(all, sizeof(double)), room_for(all, sizeof(double)) };
        memcpy(k->walls[i].middle, walls[i].middle, all * sizeof(double));
        memcpy(k->walls[i].narrow, walls[i].narrow, all * sizeof(double));
    }
}

static bool is_other(const struct known_way *k, const struct wall *walls, int f)
{
    for (int i = 0; i < k->count; i++) for (int row = f * k->numbers; row < (f + 1) * k->numbers; row++) {
        if (walls[i].narrow[row] == 0 && k->walls[i].narrow[row] == 0) continue;
        if (fabs(walls[i].middle[row] - k->walls[i].middle[row]) > SAME_WALL || fabs(1 / walls[i].narrow[row] - 1 / k->walls[i].narrow[row]) > SAME_WALL) return true;
    }
    return false;
}

/* Looks for the way again from frame first to last only, and in more of them until nothing of it is felt at the ends. begins: a way inside of all walls. Puts it into what is known; false if it does not get by with less than all. */
static bool find_again(struct known_way *k, const double *begins, int first, int last)
{
    const int N = k->numbers;
    for (int around = FELT; ; around *= 2) {
        const int from = first - around > 0 ? first - around : 0, to = last + around < k->frames - 1 ? last + around : k->frames - 1, n = to - from + 1;
        const int held[2] = { from ? PULL : 0, to < k->frames - 1 ? PULL : 0 };
        if (!held[0] && !held[1]) return false;
        double *way = room_for((size_t)n * N, sizeof *way), felt = 0;
        const double *was = k->way + (size_t)from * N;
        struct wall walls[MOST_WALLS];
        for (int i = 0; i < k->count; i++) walls[i] = (struct wall){ k->walls[i].middle + (size_t)from * N, k->walls[i].narrow + (size_t)from * N };
        for (int f = 0; f < n; f++) memcpy(way + f * N, (f < held[0] || f >= n - held[1] ? was : begins + (size_t)from * N) + f * N, N * sizeof *way);
        const bool found = find_way(way, n, N, walls, k->count, held);
        for (int row = 0; row < n * N; row++) if ((held[0] && row < LOOKS_AT * N) || (held[1] && row >= (n - LOOKS_AT) * N)) felt = fmax(felt, fabs(way[row] - was[row]));
        if (found && felt <= NOT_FELT) memcpy(k->way + (size_t)from * N, way, (size_t)n * N * sizeof *way);
        free(way);
        if (!found || felt <= NOT_FELT) return found;
    }
}

/* Goes by what is known; false if that does not serve. */
static bool go_by_known(struct known_way *k, const double *begins, int frames, int numbers, const struct wall *walls, int count)
{
    if (!k->way || k->frames != frames || k->numbers != numbers || k->count != count) return false;
    bool *other = room_for(frames, sizeof *other), right = true;
    for (int f = 0; f < frames; f++) {               /* where a wall is as good as the same the old one stays, or many small steps would add up to a large one that nobody sees */
        other[f] = is_other(k, walls, f);
        for (int i = 0; other[f] && i < count; i++) for (int row = f * numbers; row < (f + 1) * numbers; row++) { k->walls[i].middle[row] = walls[i].middle[row]; k->walls[i].narrow[row] = walls[i].narrow[row]; }
    }
    for (int f = 0; right && f < frames; f++) {
        if (!other[f]) continue;
        int last = f;
        for (int g = f; g < frames && g <= last + 2 * FELT; g++) if (other[g]) last = g;
        right = find_again(k, begins, f, last);
        f = last;
    }
    free(other);
    return right;
}

void calmest_way(double *way, int frames, int numbers, const struct wall *walls, int count, struct known_way *known)
{
    static const int NOT_HELD[2] = { 0, 0 };
    if (known && go_by_known(known, way, frames, numbers, walls, count)) { memcpy(way, known->way, (size_t)frames * numbers * sizeof *way); return; }
    find_way(way, frames, numbers, walls, count, NOT_HELD);
    if (known) learn(known, way, frames, numbers, walls, count);
}
