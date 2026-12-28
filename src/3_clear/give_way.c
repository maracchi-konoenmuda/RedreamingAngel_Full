/* give_way.c: how shoulder, elbow and wrist of one arm turn so that it comes out of clothes and body: by as little as it takes, evenly over time, and by the same
 *             in all outfits at once.
 * In:     a run of frames: the points and joints of the arm in each outfit, how far out clothes and body are, and where the palm is to stay
 * Out:    by how much each joint turns in each frame
 * Test:   tests/3_clear/test_clear.c
 *
 * What is asked for is one sum over all frames that is to be as small as it can be: how deep the arm is, how far it gives way, how fast that changes, and how suddenly.
 * What each weighs is what the earlier project had when the owner accepted a section for the first time. It is a sum of squares, so each step solves for the lowest point of a bowl
 * that fits it where it stands, and is taken only if the sum is less there. */
#include "give_way.h"
#include "memory.h"
#include "solve.h"
#include <float.h>
#include <stdlib.h>
#include <string.h>

static const double MAY_TOUCH = 0.004, EACH_DEEP = 0.01;     /* m: skin on cloth is nothing; and what counts as 1 beyond that */
enum { DEEPEST = 12 };                                       /* points that count once more by themselves: the edge of a hand, or a finger that alone is in */
static const double DEEPEST_WEIGH = 0.6, GIVING_WEIGHS = 3, CHANGE_WEIGHS = 900, SUDDEN_WEIGHS = 16000, BENT_WEIGHS = 4000;
static const double SIZE[GIVES] = { 1, 1, 1, 0.6, 2.2, 2.2, 2.2 };    /* so the elbow gives way first, and the wrist hardly */
static const double BENT_LEAST = 0.05, BENT_MOST = 2.5;      /* rad: an elbow stays bent by 3 to 143 degrees, and one way only */
static const double PALM_OFF = 0.001, PALM_WEIGHS = 10;      /* m; a palm that is to stay counts as so much when it is so far off, and as much more as the arm is pushed out more firmly */
enum { MOST_STEPS = 60, ROWS_BESIDE = 2 * GIVES };           /* a frame hangs together with the two before it */
static const double ENOUGH = 1e-6;                           /* a step that brings no more than this share of the sum is the last */

/* ---- A stiff arm, and how it moves ---- */

struct turned { struct quat shoulder, elbow, wrist, both, all; struct vec hinge; };
static struct turned turned_by_gives(const struct arm_in *in, int f, const double *p)
{
    struct turned t = { turn_of(vec_of(p + SHOULDER)), turn_of(times(in->hinge[f], p[ELBOW])), turn_of(vec_of(p + WRIST)) };
    t.both = both(t.shoulder, t.elbow);
    t.all = both(t.both, t.wrist);
    t.hinge = turn_vec(t.shoulder, in->hinge[f]);
    return t;
}

struct moved { struct vec at, from_shoulder, from_elbow, from_wrist; };
static struct moved move_point(const struct arm_in *in, int f, const struct turned *t, struct vec at, bool of_hand)
{
    struct moved m = { 0 };
    struct vec fore = of_hand ? minus(in->wrist[f], in->elbow[f]) : minus(at, in->elbow[f]);
    if (of_hand) m.from_wrist = turn_vec(t->all, minus(at, in->wrist[f]));
    m.from_elbow = plus(turn_vec(t->both, fore), m.from_wrist);
    m.from_shoulder = plus(turn_vec(t->shoulder, minus(in->elbow[f], in->shoulder[f])), m.from_elbow);
    m.at = plus(in->shoulder[f], m.from_shoulder);
    return m;
}
struct vec gives_place(const struct arm_in *in, int f, const gives by, struct vec at, bool of_hand)
{
    struct turned t = turned_by_gives(in, f, by);
    return move_point(in, f, &t, at, of_hand).at;
}

/* A line that a turn goes about grows by a little: about which line the room then turns, asked the other way round: what of that lies along v, for each number of the line. */
static struct vec along_line(struct vec line, struct vec v)
{
    double far = long_is(line);
    if (far < 1e-6) return v;
    struct vec axis = times(line, 1 / far);
    double s = sin(far) / far, c = (1 - cos(far)) / far;
    return plus(plus(times(v, s), times(axis, (1 - s) * inner(axis, v))), times(across(v, axis), c));
}

/* How much further a point goes along a way for each number of what gives. */
static void slope_of(const double *p, const struct turned *t, const struct moved *m, bool of_hand, struct vec way, double to[GIVES])
{
    struct vec shoulder = along_line(vec_of(p + SHOULDER), across(m->from_shoulder, way)), wrist = { 0 };
    if (of_hand) wrist = along_line(vec_of(p + WRIST), turn_vec(back(t->both), across(m->from_wrist, way)));
    const double all[GIVES] = { shoulder.x, shoulder.y, shoulder.z, inner(t->hinge, across(m->from_elbow, way)), wrist.x, wrist.y, wrist.z };
    memcpy(to, all, sizeof all);
}

/* ---- The sum, and the bowl that fits it ---- */

struct bowl { double block[GIVES][GIVES], down[GIVES], sum; };    /* of one frame */
static void add_square(struct bowl *b, double off, const double slope[GIVES], double weight)
{
    b->sum += weight * off * off;
    for (int i = 0; i < GIVES; i++) {
        b->down[i] += weight * off * slope[i];
        for (int j = 0; j <= i; j++) b->block[i][j] += weight * slope[i] * slope[j];
    }
}

struct deep { double off, slope[GIVES]; };
static int by_depth(const void *a, const void *b) { double x = ((const struct deep *)a)->off, y = ((const struct deep *)b)->off; return x < y ? 1 : x > y ? -1 : 0; }

/* deep: room for as many as there are points. */
static void add_depth(const struct arm_run *run, const struct arm_in *in, int f, const double *p, const struct turned *t, struct deep *deep, struct bowl *b)
{
    int count = 0;
    for (int i = 0; i < in->points; i++) {
        size_t k = (size_t)f * in->points + i;
        struct moved m = move_point(in, f, t, in->at[k], in->of_hand[i]);
        struct vec way;
        double off = (clothes_deeper(&in->clothes[f], plus(m.at, in->off[k]), &way) - MAY_TOUCH) / EACH_DEEP;
        if (off <= 0) continue;
        deep[count].off = off;
        slope_of(p, t, &m, in->of_hand[i], times(way, 1 / EACH_DEEP), deep[count++].slope);
    }
    qsort(deep, count, sizeof *deep, by_depth);
    int alone = min(DEEPEST, in->points);
    for (int i = 0; i < count; i++) add_square(b, deep[i].off, deep[i].slope, run->push * run->asked[f] * (1.0 / in->points + (i < alone ? DEEPEST_WEIGH / alone : 0)));
}

static void add_palm(const struct arm_run *run, const struct arm_in *in, int f, const double *p, const struct turned *t, struct bowl *b)
{
    static const struct vec WAYS[] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
    struct moved m = move_point(in, f, t, in->palm[f], true);
    struct vec off = minus(m.at, in->palm[f]), out = run->free[f];
    bool goes_out = inner(off, out) > 0;
    for (int k = 0; k < _countof(WAYS); k++) {
        double slope[GIVES];
        struct vec way = goes_out ? without(WAYS[k], out) : WAYS[k];
        slope_of(p, t, &m, true, times(way, 1 / PALM_OFF), slope);
        add_square(b, inner(off, way) / PALM_OFF, slope, run->held[f] * run->held[f] * PALM_WEIGHS * fmax(run->push, 1));
    }
}

static void fit_frame(const struct arm_run *run, int f, const double *p, struct deep *deep, struct bowl *b)
{
    memset(b, 0, sizeof *b);
    for (int o = 0; o < run->outfits; o++) {
        struct turned t = turned_by_gives(&run->in[o], f, p);
        add_depth(run, &run->in[o], f, p, &t, deep, b);
        if (run->held[f] > 0) add_palm(run, &run->in[o], f, p, &t, b);
    }
    for (int i = 0; i < GIVES; i++) {
        double slope[GIVES] = { 0 };
        slope[i] = SIZE[i];
        add_square(b, p[i] * SIZE[i], slope, GIVING_WEIGHS);
    }
    double bent = run->bend[f] + p[ELBOW], off = bent < BENT_LEAST ? bent - BENT_LEAST : bent > BENT_MOST ? bent - BENT_MOST : 0, slope[GIVES] = { 0 };
    slope[ELBOW] = 1;
    if (off != 0) add_square(b, off, slope, BENT_WEIGHS);
}

static double fit_all(const struct arm_run *run, const gives *p, struct bowl *bowls)
{
    int f, most = 1;
    for (int o = 0; o < run->outfits; o++) most = max(most, run->in[o].points);
#pragma omp parallel
    {
        struct deep *deep = room_for(most, sizeof *deep);
#pragma omp for schedule(static)
        for (f = 0; f < run->frames; f++) fit_frame(run, f, p[f], deep, &bowls[f]);
        free(deep);
    }
    double sum = 0;    /* by one core, so that it is always added up in the same order */
    for (f = 0; f < run->frames; f++) sum += bowls[f].sum;
    return sum;
}

/* How fast and how suddenly it changes. Beyond both ends nothing gives way, unless the dance is over there. */
static const double CHANGE[] = { -1, 1 }, SUDDEN[] = { 1, -2, 1 };
static double given(const gives *p, int frames, int f, int i) { return f < 0 || f >= frames ? 0 : p[f][i]; }
static double evenness(const struct arm_run *run, const gives *p, const double *weights, int count, double weigh, double *a, double *down)    /* a, down: NULL if only the sum is asked for */
{
    double sum = 0;
    int frames = run->frames;
    for (int f = run->begins ? 0 : 1 - count; f < (run->ends ? frames - count + 1 : frames); f++) for (int i = 0; i < GIVES; i++) {
        double off = 0;
        for (int k = 0; k < count; k++) off += weights[k] * given(p, frames, f + k, i);
        sum += weigh * off * off;
        for (int k = 0; a && k < count; k++) {
            if (f + k < 0 || f + k >= frames) continue;
            int row = (f + k) * GIVES + i;
            down[row] += weigh * weights[k] * off;
            for (int j = 0; j <= k; j++) if (f + j >= 0) a[(size_t)row * (ROWS_BESIDE + 1) + ROWS_BESIDE - (k - j) * GIVES] += weigh * weights[k] * weights[j];
        }
    }
    return sum;
}
static double both_even(const struct arm_run *run, const gives *p, double *a, double *down)
{
    return evenness(run, p, CHANGE, _countof(CHANGE), CHANGE_WEIGHS, a, down) + evenness(run, p, SUDDEN, _countof(SUDDEN), SUDDEN_WEIGHS, a, down);
}

double gives_quickest(const struct arm_run *run, const gives *p)
{
    double quickest = 0;
    for (int f = run->begins; f <= run->frames - run->ends; f++) {
        double was[GIVES], now[GIVES];
        for (int i = 0; i < GIVES; i++) { was[i] = given(p, run->frames, f - 1, i); now[i] = given(p, run->frames, f, i); }
        quickest = fmax(quickest, fmax(long_is(minus(vec_of(now + SHOULDER), vec_of(was + SHOULDER))), fabs(now[ELBOW] - was[ELBOW])));
    }
    return quickest;
}

/* As best fits are looked for everywhere: a step that makes it worse is taken again more carefully, and after one that helps the next may be bolder. Beyond the last a step is so short that none will help. */
static const double CAREFUL_FIRST = 1e-3, CAREFUL_BY = 8, CAREFUL_LEAST = 1e-9, NO_WAY_ON = 1e9;

void give_way(const struct arm_run *run, gives *by)
{
    int n = run->frames, rows = n * GIVES;
    size_t numbers = (size_t)rows * (ROWS_BESIDE + 1);
    double *a = room_for(numbers, sizeof *a), *apart = room_for(numbers, sizeof *apart), *down = room_for(rows, sizeof *down), *step = room_for(rows, sizeof *step);
    struct bowl *bowls = room_for(n, sizeof *bowls), *next = room_for(n, sizeof *next);
    gives *tried = room_for(n, sizeof *tried);
    double sum = fit_all(run, by, bowls) + both_even(run, by, NULL, NULL), careful = CAREFUL_FIRST;    /* careful: how much steeper than it is each bowl is taken for */
    for (int time = 0; time < MOST_STEPS && careful < NO_WAY_ON; time++) {
        memset(a, 0, numbers * sizeof *a);
        for (int f = 0; f < n; f++) for (int i = 0; i < GIVES; i++) {
            down[f * GIVES + i] = bowls[f].down[i];
            for (int j = 0; j <= i; j++) a[(size_t)(f * GIVES + i) * (ROWS_BESIDE + 1) + ROWS_BESIDE - i + j] = bowls[f].block[i][j];
        }
        both_even(run, by, a, down);
        double had = sum;
        for (; careful < NO_WAY_ON; careful *= CAREFUL_BY) {
            memcpy(apart, a, numbers * sizeof *a);
            for (int row = 0; row < rows; row++) { apart[(size_t)row * (ROWS_BESIDE + 1) + ROWS_BESIDE] *= 1 + careful; step[row] = -down[row]; }
            if (!solve_take_apart(apart, rows, ROWS_BESIDE)) continue;
            solve_for(apart, rows, ROWS_BESIDE, step);
            for (int f = 0; f < n; f++) for (int i = 0; i < GIVES; i++) tried[f][i] = by[f][i] + step[f * GIVES + i];
            double now = fit_all(run, tried, next) + both_even(run, tried, NULL, NULL);
            if (now >= sum) continue;
            struct bowl *other = bowls;
            bowls = next;
            next = other;
            memcpy(by, tried, n * sizeof *by);
            sum = now;
            careful = fmax(careful / CAREFUL_BY, CAREFUL_LEAST);
            break;
        }
        if (had - sum <= ENOUGH * had) break;
    }
    free(a);
    free(apart);
    free(down);
    free(step);
    free(bowls);
    free(next);
    free(tried);
}
