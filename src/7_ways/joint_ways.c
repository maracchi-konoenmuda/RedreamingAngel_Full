/* joint_ways.c: takes each way of each joint, and measures how far it bows, how evenly it is spaced, and its tame, tsume and settle.
 * In:     where her joints are and how fast, and the frames that are asked for
 * Out:    a list of ways with their numbers
 * Test:   tests/7_ways/test_ways.c */
#include "joint_ways.h"
#include "memory.h"
#include "point_ways.h"
#include "tsume.h"
#include <stdlib.h>

static const double STILL = 0.02;            /* legs a second, as in 7_flow; what is slower does not move to the eye, so it freezes, and no tame does */
static const double LONGEST_TAME = 1;        /* beats; who is slow for longer than that stands or holds something, and does not build up to a tsume */
static const double LEAST_CHORD = 0.01;      /* legs; a way that ends where it began is counted as bowed against this, and not against nothing */

struct row { const double *legs, *speeds; };

static struct vec place(const struct row *r, int i) { return vec_of(&r->legs[3 * i]); }
static double along(const struct row *r, int from, int to)
{
    double all = 0;
    for (int i = from + 1; i <= to; i++) all += long_is(minus(place(r, i), place(r, i - 1)));
    return all;
}
static double furthest_off(const struct row *r, int from, int to)    /* legs, from the straight line through both ends */
{
    const struct vec begins = place(r, from), ahead = unit_vec(minus(place(r, to), begins));
    double most = 0;
    for (int i = from + 1; i < to; i++) most = fmax(most, long_is(without(minus(place(r, i), begins), ahead)));
    return most;
}

/* The tame lies right before the tsume, mostly before the way itself, which begins where the joint is slowest. after: the last frame of the way before. */
static void find_tame(const struct row *r, int after, int tsume, double fastest, double beat, struct joint_way *w)
{
    int first = tsume;
    double slowest = r->speeds[tsume];
    while (first > after && tsume - first < LONGEST_TAME * beat && r->speeds[first - 1] >= STILL && r->speeds[first - 1] <= OF_THE_FASTEST * fastest) slowest = fmin(slowest, r->speeds[--first]);
    w->slow = tsume - first;
    w->tame = tame_of(w->slow, beat);
    w->slowest = slowest / fastest;
}

/* Where the joint stands before it sets off and after it has come it is not on its way: the ways are looked for in places evened more broadly, and so begin and end a few frames too far out. */
static struct point_way without_ends(const struct row *r, struct point_way way)
{
    while (way.from + 1 < way.to && r->speeds[way.from] < STILL) way.from++;
    while (way.to - 1 > way.from && r->speeds[way.to] < STILL) way.to--;
    return way;
}

static void measure(const struct row *r, struct point_way way, int after, int begins, double beat, struct joint_way *w)
{
    const int count = way.to - way.from + 1, steps = way.to - way.from;
    const struct tsume t = tsume_of(r->speeds + way.from, count, count - 1);
    const double fastest = r->speeds[way.from + t.fastest];
    w->frames = (struct frames){ begins + way.from, begins + way.to };
    w->length = along(r, way.from, way.to);
    w->chord = long_is(minus(place(r, way.to), place(r, way.from)));
    w->bow = furthest_off(r, way.from, way.to) / fmax(w->chord, LEAST_CHORD);
    w->pace = fastest / (w->length * FRAMES_A_SECOND / steps);
    w->fastest_at = (double)t.fastest / steps;
    w->tsume = (struct frames){ w->frames.first + t.first, w->frames.first + t.last };
    w->tsume_time = (double)(t.last - t.first) / steps;
    w->tsume_length = along(r, way.from + t.first, way.from + t.last) / w->length;
    find_tame(r, after, way.from + t.first, fastest, beat, w);
    int slowest = t.last;
    for (int i = t.last; i < count; i++) if (r->speeds[way.from + i] < r->speeds[way.from + slowest]) slowest = i;
    w->settle = slowest - t.last;
}

void joint_ways_add(struct joint_ways *ways, int dancer, const struct goes *g, struct frames asked, double beat)
{
    struct vec *even = room_for(g->count, sizeof *even);
    struct point_way *found = room_for(g->count, sizeof *found);
    for (int joint = 0; joint < JOINTS; joint++) for (int side = 0; side < SIDES; side++) {
        const struct row r = { g->legs[joint][side], g->speeds[joint][side] };
        point_even(g->at[joint][side], g->count, even);
        const int count = point_ways(even, g->count, found);
        for (int k = 0; k < count; k++) {
            struct joint_way w = { .dancer = dancer, .joint = joint, .side = side };
            const int fastest = g->frames.first + found[k].from + fastest_in(r.speeds + found[k].from, found[k].to - found[k].from + 1);
            if (fastest < asked.first || fastest > asked.last) continue;    /* it belongs to the section before, or to the next */
            measure(&r, without_ends(&r, found[k]), k ? found[k - 1].to : 0, g->frames.first, beat, &w);
            ways->all = more_room(ways->all, ways->count, sizeof *ways->all);
            ways->all[ways->count++] = w;
        }
    }
    free(even);
    free(found);
}
