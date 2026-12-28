/* feet.c: where feet go when she is changed: a foot that stands never slides, whatever the rest of her does.
 * In:     how a foot goes as it was, and how it would go if all of the change were there; how much of it is there
 * Out:    where its ankle is to be in each frame, and how the foot is turned
 * Test:   tests/2_change/test_change.c
 *
 * Each stand of a foot gets one spot and one way to point, which it keeps from when it lands until it lifts: that is where the change would have it on average. A stand
 * that began before the change or goes on after it stays where it was. From one spot to the next the foot goes while it is in the air. */
#include "feet.h"
#include "even.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

/* As in src/7_flow, so that both mean the same by a planted foot. */
static const double SLOWER = 0.17, LOWER = 0.08;     /* legs a second, and legs above where the ball of a standing foot is */
enum { SHORTEST = 5, SHAKES = 4 };                   /* frames; a shorter stand is none, and a shorter gap is a foot that shook */
enum { IN_AIR = 20 };                                /* frames at most after it lifts, and before it lands, in which a foot goes over from its spot to the way of the change; else half of the way */
enum { STEP = 20 };                                  /* frames that a step of her own takes at most, a third of a second */
static const double STEP_HIGH = 0.05, STEP_LIFTS = 0.3;    /* m at most, and of how far it goes: just off the floor; also of how much further than before */

void foot_way_begin(struct foot_way *w, int count) { *w = (struct foot_way){ room_for(count, sizeof *w->ankle), room_for(count, sizeof *w->ball), room_for(count, sizeof *w->turn) }; }
void foot_way_end(struct foot_way *w) { free(w->ankle); free(w->ball); free(w->turn); }

static void find_stands(const struct footing *of, const struct foot_way *w, bool *stands)
{
    int count = of->count;
    for (int f = 0; f < count; f++) {
        int from = max(f - 1, 0), to = min(f + 1, count - 1);
        double fast = long_is(minus(w->ball[to], w->ball[from])) * FRAMES_A_SECOND / (to - from) / of->leg;
        stands[f] = fast < SLOWER && w->ball[f].y - of->ball_stands < LOWER * of->leg;
    }
    for (int longest = SHAKES, fill = 1; fill >= 0; fill--, longest = SHORTEST) for (int f = 0; f < count;) {    /* first what shook is filled, and then what is too short goes */
        int from = f;
        while (f < count && stands[f] == stands[from]) f++;
        if (stands[from] == !fill && f - from < longest && from > 0 && f < count) for (int k = from; k < f; k++) stands[k] = fill;
    }
}

static double lift_for(double way) { return fmin(STEP_HIGH, STEP_LIFTS * way); }
static double over_floor(double gone) { double high = sin(HALF_ROUND * limit(gone, 0, 1)); return high * high; }    /* of a step, how high the foot is: 0 at both ends, and 1 in the middle */

/* ---- The same stands, elsewhere ---- */

struct spot_goes { struct vec middle, off; double turned; };    /* what stands there is moved so far, and turned about that place */
static struct quat turned_there(const struct foot_way *was, const struct foot_way *would, int f) { return both(would->turn[f], back(was->turn[f])); }
static double about_up(struct quat q) { return same_round(2 * atan2(q.y, q.w)); }

static struct spot_goes spot_of(const struct footing *of, const struct foot_way *was, const struct foot_way *would, struct run r)
{
    struct spot_goes s = { 0 };
    bool goes_on = !of->ends_too && (!r.first || r.after == of->count);
    for (int f = r.first; f < r.after; f++) {
        double share = goes_on ? 0 : of->share[f], one = 1.0 / (r.after - r.first);
        s.middle = plus_times(s.middle, was->ball[f], one);
        s.off = plus_times(s.off, minus(would->ball[f], was->ball[f]), share * one);
        s.turned += about_up(turned_there(was, would, f)) * share * one;
    }
    s.off.y = 0;
    return s;
}
static struct vec moved_by(const struct spot_goes *s, struct vec at) { return plus(plus(s->middle, s->off), turn_vec(turn_up(s->turned), minus(at, s->middle))); }
static struct spot_goes mix_spots(struct spot_goes a, struct spot_goes b, double share) { return (struct spot_goes){ mix_vecs(a.middle, b.middle, share), mix_vecs(a.off, b.off, share), a.turned + (b.turned - a.turned) * share }; }

/* A foot on its way from one spot to the next, and by how much the change would have it elsewhere then. */
struct way_goes { const struct foot_way *was, *would; const double *share; struct spot_goes left, lands; int from, to; };
struct beyond { struct vec ankle, off, line; struct quat turn; };
static struct beyond beyond_spots(const struct way_goes *w, int f)
{
    struct spot_goes s = mix_spots(w->left, w->lands, eased((double)(f - w->from) / max(w->to - w->from, 1)));
    struct beyond b = { .ankle = moved_by(&s, w->was->ankle[f]), .turn = both(turn_up(s.turned), w->was->turn[f]) };
    b.off = minus(mix_vecs(w->was->ankle[f], w->would->ankle[f], w->share[f]), b.ankle);
    b.line = line_of(both(turn_by_share(w->was->turn[f], w->would->turn[f], w->share[f]), back(b.turn)));
    return b;
}

static struct spot_goes at_end(const struct footing *of, const struct foot_way *was, const struct foot_way *would, int f)    /* of the change, if the foot is in the air there */
{
    return (struct spot_goes){ .middle = was->ball[f], .off = of->ends_too ? minus(would->ball[f], was->ball[f]) : (struct vec){ 0 } };
}

static struct foot_said keep_spots(const struct footing *of, const struct foot_way *was, const struct foot_way *would, struct foot_way *goes)
{
    struct foot_said said = { 0 };
    bool *stands = room_for(of->count, sizeof *stands);
    find_stands(of, was, stands);
    struct spot_goes left = at_end(of, was, would, 0);
    struct run next = { 0 };
    bool more = next_run(stands, of->count, &next);
    for (int f = 0; f < of->count;) {
        int until = more ? next.first : of->count;
        struct spot_goes lands = more ? spot_of(of, was, would, next) : at_end(of, was, would, of->count - 1);
        const int from = max(f - 1, 0), to = min(until, of->count - 1), edge = max(min(IN_AIR, (to - from) / 2), 1);    /* where it still stands, or the change begins, and where it does again, or it ends */
        const struct way_goes ways = { was, would, of->share, left, lands, from, to };
        const struct beyond at_from = beyond_spots(&ways, from), at_to = beyond_spots(&ways, to);
        const double higher = lift_for(long_is(minus(lands.off, left.off)));    /* who goes further lifts her foot for it */
        for (; f < until; f++) {                     /* what the change asks for beyond going from spot to spot, such as a higher arc: none of it where the foot stands */
            double gone = eased((double)(f - from) / max(to - from, 1)), free = eased((double)(f - from) / edge) * eased((double)(to - f) / edge);
            struct beyond here = beyond_spots(&ways, f);
            goes->ankle[f] = plus_times(here.ankle, minus(here.off, mix_vecs(at_from.off, at_to.off, gone)), free);
            goes->ankle[f].y += higher * over_floor((double)(f - from) / max(to - from, 1));
            goes->turn[f] = both(turn_of(times(minus(here.line, mix_vecs(at_from.line, at_to.line, gone)), free)), here.turn);
        }
        for (; more && f < next.after; f++) {
            struct vec back_by = minus(times(minus(would->ball[f], was->ball[f]), of->share[f]), lands.off);
            back_by.y = 0;
            said.kept_back = fmax(said.kept_back, long_is(back_by));
            goes->ankle[f] = moved_by(&lands, was->ankle[f]);
            goes->turn[f] = both(turn_up(lands.turned), was->turn[f]);
        }
        left = lands;
        more = more && next_run(stands, of->count, &next);
    }
    free(stands);
    return said;
}

double foot_slides(const struct foot_way *w, const struct foot_way *was, int count)
{
    static const double AS_LOW = 0.015;              /* m above where it was lowest; a foot on its way is higher */
    double lowest = INFINITY, most = 0;
    int from = 0;
    for (int f = 0; f < count; f++) lowest = fmin(lowest, was->ankle[f].y);
    for (int f = 0; f < count; f++) {
        if (w->ankle[f].y > lowest + AS_LOW) { from = f + 1; continue; }
        const struct vec gone = minus(w->ankle[f], w->ankle[from]);
        most = fmax(most, sqrt(gone.x * gone.x + gone.z * gone.z));
    }
    return most;
}

/* ---- Over to another movement, and back ---- */

/* Where the step costs the least: best if the foot is in the air anyway in both movements; not while the other foot steps; and else in the middle of the way. */
static int best_step(const bool *stands, const bool *stands_there, const bool *taken, int from, int until, int takes)
{
    static const double OTHER_FOOT = 3, FAR_OFF = 0.1;    /* against 1 for each frame in which this foot stands */
    int best = from;
    double least = INFINITY;
    for (int at = from; at + takes <= until; at++) {
        double costs = FAR_OFF * abs(2 * at + takes - from - until);
        for (int f = at; f < at + takes; f++) costs += stands[f] + stands_there[f] + (taken[f] ? OTHER_FOOT : 0);
        if (costs < least) { least = costs; best = at; }
    }
    return best;
}

static struct foot_said go_over(const struct footing *of, const struct foot_way *was, const struct foot_way *would, bool *taken, struct foot_way *goes)
{
    static const double SAME_SPOT = 0.01;            /* m; nobody steps for less */
    struct foot_said said = { 0 };
    bool *stands = room_for(of->count, sizeof *stands), *stands_there = room_for(of->count, sizeof *stands_there);
    double *there = room_for(of->count, sizeof *there), *high = room_for(of->count, sizeof *high), by = of->share[(of->whole.first + of->whole.last) / 2];
    const struct frames ways[] = { { 1, max(of->whole.first, 2) }, { min(of->whole.last, of->count - 2), of->count - 1 } };    /* there, and back */
    find_stands(of, was, stands);
    find_stands(of, would, stands_there);
    for (int f = 0; f < of->count; f++) there[f] = 1;
    for (int way = 0; way < _countof(ways); way++) {
        int from = ways[way].first, until = ways[way].last, takes = max(min(STEP, (until - from) / 2), 1), at = best_step(stands, stands_there, taken, from, until, takes), on_floor = 0;
        double off = long_is(minus(would->ankle[at + takes / 2], was->ankle[at + takes / 2])) * by;
        for (int f = at; f < at + takes; f++) { on_floor += stands[f] || stands_there[f]; taken[f] = true; }
        for (int f = 0; f < of->count; f++) {
            double gone = eased((f - at + 0.5) / takes), round = over_floor((f - at + 0.5) / takes);
            there[f] *= way ? 1 - gone : gone;
            if (off > SAME_SPOT) high[f] += lift_for(off) * round * on_floor / takes;
        }
        said.steps += off > SAME_SPOT && on_floor > takes / 2;
    }
    for (int f = 0; f < of->count; f++) {
        const double share = there[f] * by, more = share - 1;
        goes->ankle[f] = mix_vecs(was->ankle[f], would->ankle[f], share);
        goes->turn[f] = turn_by_share(was->turn[f], would->turn[f], fmin(share, 1));
        if (more > 0) {                              /* further over the floor and further round, and up if it goes up; but whoever goes further down, or tilts a foot further, is in the floor */
            const double lowest = fmin(would->ankle[f].y, was->ankle[f].y);
            said.kept_up = fmax(said.kept_up, lowest - goes->ankle[f].y);
            goes->ankle[f].y = fmax(goes->ankle[f].y, lowest);
            goes->turn[f] = both(turn_up(about_up(turned_there(was, would, f)) * more), goes->turn[f]);
        }
        goes->ankle[f].y += high[f];
    }
    free(stands);
    free(stands_there);
    free(there);
    free(high);
    return said;
}

struct foot_said foot_goes(const struct footing *of, const struct foot_way *was, const struct foot_way *would, bool *taken, struct foot_way *goes)
{
    if (of->feet == FEET_KEEP_SPOTS) return keep_spots(of, was, would, goes);
    if (of->feet == FEET_GO_OVER) return go_over(of, was, would, taken, goes);
    for (int f = 0; f < of->count; f++) { goes->ankle[f] = would->ankle[f]; goes->turn[f] = would->turn[f]; }
    return (struct foot_said){ 0 };
}
