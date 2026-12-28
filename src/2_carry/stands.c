/* stands.c: which foot stands from when until when, as the pictures of the rehearsal video have it, or as the dance's text says that it was looked up.
 * In:     what was read of a dancer; lines of the dance's text
 * Out:    for each foot the stretches in which it stands
 * Test:   tests/2_carry/test_carry.c */
#include "stands.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double SLOW = 0.26, QUICK = 0.48;       /* m/s in the picture: slower than the first a foot comes to stand, and it goes on until it is faster than the second */
static const double LOW = 0.085, STILL = 1.5;        /* m over where the ball mostly is, and m/s in the room: a foot that is higher or faster does not stand */
static const double LOWEST_SHARE = 0.08;             /* so many of 1 of a foot's frames are lower than its floor: the lowest are wrong ones */
static const double BALL_EVENED = 1.5;               /* frames */
enum { HOLE = 14, SHORTEST = 6, JOINS = 3 };         /* frames: a shorter hole may be none, no foot stands for less, and what was looked up goes on in a stand so near by */
static const double SAME_SPOT = 0.05, NOT_UP = 0.055;    /* m: in a hole that is none the foot goes no further, and no higher */

static void add(struct stands *s, int first, int after)
{
    s->runs = more_room(s->runs, s->count, sizeof *s->runs);
    s->runs[s->count++] = (struct run){ first, after };
}

static int by_first(const void *a, const void *b) { return ((const struct run *)a)->first - ((const struct run *)b)->first; }

/* What was looked up counts more than what the pictures seem to say. */
static void look_up(struct stands *s, int first, int after, bool stands)
{
    struct stands cut = { 0 };
    for (int i = 0; i < s->count; i++) {
        struct run r = s->runs[i];
        if (min(r.after, first) - r.first >= SHORTEST) add(&cut, r.first, min(r.after, first));
        if (r.after - max(r.first, after) >= SHORTEST) add(&cut, max(r.first, after), r.after);
    }
    if (stands) add(&cut, first, after);
    if (cut.count) qsort(cut.runs, cut.count, sizeof *cut.runs, by_first);
    free(s->runs);
    *s = cut;
}

double stands_floor(const double *high, int count) { return share_of(high, count, LOWEST_SHARE); }

static double highest(const double *row, int first, int after)
{
    double most = -INFINITY;
    for (int f = first; f < after; f++) most = fmax(most, row[f]);
    return most;
}

static void find_foot(const struct taken *t, double larger, int side, bool *on, struct vec *ball, double *high)
{
    int n = t->count;
    struct vec *even = room_for(n, sizeof *even);
    for (int f = 0; f < n; f++) { ball[f] = times(t->joints[leg_on(AT_BALL, side)][f], larger); high[f] = ball[f].y; }
    double floor_is = stands_floor(high, n);
    even_columns(&ball->x, n, 3, BALL_EVENED, false, &even->x);
    bool stands = false;
    for (int f = 0; f < n; f++) {
        int before = max(f - 1, 0), after = min(f + 1, n - 1);
        double goes = long_is(minus(even[after], even[before])) / max(after - before, 1) * FRAMES_A_SECOND;
        high[f] -= floor_is;
        on[f] = stands = high[f] < LOW && t->fast[side][f] < (stands ? QUICK : SLOW) && goes < STILL;
    }
    free(even);
}

void stands_find(const struct taken *t, double larger, const struct said_of_feet *said, struct stands feet[SIDES])
{
    int n = t->count;
    bool *on = room_for(n, sizeof *on);
    struct vec *ball = room_for(n, sizeof *ball);
    double *high = room_for(n, sizeof *high);
    for (int side = 0; side < SIDES; side++) {
        struct stands all = { 0 }, joined = { 0 };
        find_foot(t, larger, side, on, ball, high);
        for (struct run r = { 0 }; next_run(on, n, &r);) {
            struct run *before = all.count ? &all.runs[all.count - 1] : NULL;
            struct vec goes = before ? minus(ball[min(r.first + 1, n - 1)], ball[before->after - 1]) : UPWARDS;
            if (before && r.first - before->after < HOLE && hypot(goes.x, goes.z) < SAME_SPOT && highest(high, before->after, r.first + 1) < NOT_UP) before->after = r.after;
            else add(&all, r.first, r.after);
        }
        for (int i = 0; i < said->count; i++) {
            const struct foot_text *line = &said->lines[i];
            int first = max(line->frames.first - said->of.first, 0), after = min(line->frames.last + 1 - said->of.first, n);
            if (line->side == side && first < after) look_up(&all, first, after, line->is == FOOT_STANDS);
        }
        for (int i = 0; i < all.count; i++) {
            if (joined.count && all.runs[i].first - joined.runs[joined.count - 1].after <= JOINS) joined.runs[joined.count - 1].after = all.runs[i].after;
            else add(&joined, all.runs[i].first, all.runs[i].after);
        }
        for (int i = 0; i < joined.count; i++) if (joined.runs[i].after - joined.runs[i].first >= SHORTEST) add(&feet[side], joined.runs[i].first, joined.runs[i].after);
        free(all.runs);
        free(joined.runs);
    }
    free(on);
    free(ball);
    free(high);
}

void stands_free(struct stands feet[SIDES])
{
    for (int side = 0; side < SIDES; side++) { free(feet[side].runs); feet[side] = (struct stands){ 0 }; }
}
