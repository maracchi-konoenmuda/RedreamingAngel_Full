/* legs.c: bends legs so that the feet come where they are to be, and has the hips come down where a leg is too short.
 * In:     where hips and ankles are to be, frame by frame, on a skeleton
 * Out:    how thighs and calves are turned; where the hips are then
 * Test:   tests/2_carry/test_carry.c */
#include "legs.h"
#include "even.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double STRETCHED = 0.998, STRAIGHTEST = 0.9995;    /* of a leg's length: so far the hips let it be stretched, and so far it ever is, or its knee would snap */
enum { REACH_TIMES = 6, COMES_DOWN = 6 };                       /* it is asked so often; and the hips come down over so many frames before and after */
static const double SNAPS = 12;                                 /* degrees that a knee may go the other way from one frame to the next: as much as in the game's dance */
enum { SOFTEN_TIMES = 4, AROUND_SNAP = 20 };                    /* rounds; frames before and after a snap that are looked at */

static double bone_long(const struct skeleton *s, int part, int side) { return long_is(s->place[s->is[on_side(part, side)]]); }
static double leg_long(const struct skeleton *s, int side) { return bone_long(s, CALF, side) + bone_long(s, FOOT, side); }

void bell(double *weights, int count)
{
    for (int i = 0; i < count; i++) weights[i] = 0.5 - 0.5 * cos(2 * HALF_ROUND * (i + 1) / (count + 1));
}

void hips_within_reach(const struct skeleton *s, struct vec *hips, struct vec *const offs[SIDES], struct vec *const ankles[SIDES], int count)
{
    double weights[2 * COMES_DOWN + 1], *lacks = room_for(count, sizeof *lacks), *widest = room_for(count, sizeof *widest), *by = room_for(count, sizeof *by);
    bell(weights, 2 * COMES_DOWN + 1);
    for (int time = 0; time < REACH_TIMES; time++) {
        for (int f = 0; f < count; f++) {
            lacks[f] = 0;
            for (int side = 0; side < SIDES; side++) {
                double most = leg_long(s, side) * STRETCHED;
                struct vec way = minus(ankles[side][f], plus(hips[f], offs[side][f]));
                lacks[f] = fmax(lacks[f], -way.y - sqrt(fmax(most * most - way.x * way.x - way.z * way.z, 0)));
            }
        }
        for (int f = 0; f < count; f++) {
            widest[f] = 0;
            for (int k = max(f - COMES_DOWN, 0); k <= min(f + COMES_DOWN, count - 1); k++) widest[f] = fmax(widest[f], lacks[k]);
        }
        even_by(widest, count, 1, weights, COMES_DOWN, true, by);
        for (int f = 0; f < count; f++) hips[f].y -= by[f];
    }
    free(lacks);
    free(widest);
    free(by);
}

static double knee_bent(double far, double upper, double lower)    /* radians, where hip and ankle are so far apart; 0 is straight */
{
    return HALF_ROUND - acos(limit((upper * upper + lower * lower - far * far) / (2 * upper * lower), -1, 1));
}

void leg_bend(const struct skeleton *s, int side, struct quat *thigh, struct quat *calf, struct vec begins, struct vec ends)
{
    struct vec upper = s->place[s->is[on_side(CALF, side)]], lower = s->place[s->is[on_side(FOOT, side)]], way = minus(ends, begins);
    double a = long_is(upper), b = long_is(lower), bend = knee_bent(fmin(long_is(way), (a + b) * STRAIGHTEST), a, b);
    struct quat knee = { 0, 0, sin(bend / 2), cos(bend / 2) };
    struct vec ankle = plus(upper, turn_vec(knee, lower));
    *thigh = unit_quat(both(shortest(turn_vec(*thigh, ankle), way), *thigh));
    *calf = unit_quat(both(*thigh, knee));
}

/* ---- Softer knees ---- */

/* By how many degrees more than before the knee goes the other way there, from one frame to the next. */
static double snaps(const double *far, int count, int f, double upper, double lower)
{
    if (f < 1 || f + 1 >= count) return 0;
    return fmax(knee_bent(far[f + 1], upper, lower) - 2 * knee_bent(far[f], upper, lower) + knee_bent(far[f - 1], upper, lower), 0) * DEGREES;
}

static double worst_snap(const double *far, int count, int first, int after, double upper, double lower, int *at)
{
    double most = -1;
    for (int f = first; f < after; f++) {
        double now = snaps(far, count, f, upper, lower);
        if (now > most) { most = now; if (at) *at = f; }
    }
    return most;
}

/* Only as much as brings it down to what the game's dance has. */
static void soften_at(double *far, int count, int at, double upper, double lower)
{
    static const double WIDTHS[] = { 0.6, 0.8, 1, 1.3, 1.6, 2, 2.5, 3 };    /* frames */
    enum { WHOLLY = 3, NOT_AT_ALL = 9, NEAR_IT = 3 };                        /* frames from the snap */
    double softer[2 * AROUND_SNAP + 1], even[2 * AROUND_SNAP + 1];
    int first = max(at - AROUND_SNAP, 0), rows = min(at + AROUND_SNAP + 1, count) - first, middle = at - first;
    for (int w = 0; w < _countof(WIDTHS); w++) {
        even_columns(far + first, rows, 1, WIDTHS[w], true, even);
        for (int i = 0; i < rows; i++) softer[i] = far[first + i] - limit((double)(NOT_AT_ALL - abs(i - middle)) / (NOT_AT_ALL - WHOLLY), 0, 1) * fmax(far[first + i] - even[i], 0);
        if (worst_snap(softer, rows, max(middle - NEAR_IT, 0), min(middle + NEAR_IT + 1, rows), upper, lower, NULL) <= SNAPS) break;
    }
    memcpy(far + first, softer, rows * sizeof *softer);
}

void knee_soften(const struct skeleton *s, int side, const struct vec *hip, struct vec *ankle, int count)
{
    double upper = bone_long(s, CALF, side), lower = bone_long(s, FOOT, side), *was = room_for(count, sizeof *was), *far = room_for(count, sizeof *far);
    bool *near_snap = room_for(count, sizeof *near_snap);
    for (int f = 0; f < count; f++) far[f] = was[f] = fmin(long_is(minus(ankle[f], hip[f])), (upper + lower) * STRAIGHTEST);
    for (int time = 0; time < SOFTEN_TIMES; time++) {
        bool found = false;
        memset(near_snap, 0, count * sizeof *near_snap);
        for (int f = 0; f < count; f++) if (snaps(far, count, f, upper, lower) > SNAPS) for (int k = max(f - 1, 0); k <= min(f + 1, count - 1); k++) near_snap[k] = found = true;
        if (!found) break;
        for (struct run r = { 0 }; next_run(near_snap, count, &r);) {
            int at = r.first;
            worst_snap(far, count, r.first, r.after, upper, lower, &at);
            soften_at(far, count, at, upper, lower);
        }
    }
    for (int f = 0; f < count; f++) {
        struct vec way = minus(ankle[f], hip[f]);
        ankle[f] = plus_times(ankle[f], way, (far[f] - was[f]) / long_is(way));
    }
    free(was);
    free(far);
    free(near_snap);
}
