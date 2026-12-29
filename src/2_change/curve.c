/* curve.c: the kind of change in which a hand goes from one place to the next in an arc, as an arm does that swings from its shoulder, and not as if along a ruler.
 * In:     how far each way has to be off the straight one at the least, as a share of its length; and to which side, if not away from the shoulder
 * Out:    each way of the hand that is flatter than that, curved so far. Where and when a way begins and ends stays, and a way that is round enough stays as it is
 * Test:   tests/2_change/test_change_curve.c */
#include "kinds.h"
#include "memory.h"
#include "said_words.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { EVENED = 2, SEEN = 4, SHORTEST = 8 };         /* frames: a way is looked at evened over so many to both sides; where it turns back is seen over so many; and what is shorter is a hit, which goes straight */
static const double GOES = 0.004;                    /* m a frame; a hand that is slower than 24 cm a second drifts with her body, and goes nowhere */
static const double SMALLEST = 0.1;                  /* m; in a smaller way nobody sees an arc */
static const double ITS_OWN = 0.05;                  /* of its length: a way that is further off the straight one than that has a side of its own already, and keeps it */
static const double CORNER = 0.5;                    /* the cosine of 60 degrees: where a hand turns off its way by more than that within 8 frames, one way ends and another begins */
static const double GOES_BY = 0.35;                  /* the sine of 20 degrees: a neighbour that lies closer to a way than that has no say in its side */
static const double STRETCHED = 0.96;                /* of the arm's length; further out the elbow would snap straight */

/* One way: its first and last frame. The hand's places are as the audience sees them, but for where her steps carry all of her: from the spot on the floor below her hips. */
struct way { int from, to; };
struct arm_goes { struct vec *at, *shoulder; double length; int side; };    /* a hand and its shoulder, seen so, and how long the arm is, m */

static void even_out(const struct vec *at, int count, struct vec *even)
{
    for (int f = 0; f < count; f++) {
        struct vec all = { 0 };
        for (int k = -EVENED; k <= EVENED; k++) all = plus(all, at[max(0, min(f + k, count - 1))]);
        even[f] = times(all, 1.0 / (2 * EVENED + 1));
    }
}
static double goes_on(const struct vec *at, int f)   /* 1 where it goes straight on, below 0 where it turns back */
{
    const struct vec come = minus(at[f], at[f - SEEN]), go = minus(at[f + SEEN], at[f]);
    const double both_long = long_is(come) * long_is(go);
    return both_long > 0 ? inner(come, go) / both_long : 1;
}
/* All ways between the places where the hand all but stands, turns off or turns back. A way begins and ends where the hand is slowest, so that its arc is all but still there. */
static double pace(const struct vec *at, int f) { return long_is(minus(at[f], at[f - 1])); }
static int find_ways(const struct vec *at, int count, struct way *ways)
{
    int found = 0;
    for (int f = 1, last = 0; f < count; f++) {
        if (pace(at, f) < GOES) continue;
        int from = f - 1, until = f;
        while (from > last && pace(at, from) < pace(at, from + 1)) from--;
        while (until + 1 < count && (pace(at, until + 1) >= GOES || pace(at, until + 1) < pace(at, until))) until++;
        last = f = until;
        for (int k = from + SEEN; k <= until - SEEN; k++) {
            if (goes_on(at, k) >= CORNER) continue;
            int back = k;
            for (; k <= until - SEEN && goes_on(at, k) < CORNER; k++) if (goes_on(at, k) < goes_on(at, back)) back = k;
            if (back - from >= SHORTEST) ways[found++] = (struct way){ from, back };
            from = back;
        }
        if (until - from >= SHORTEST) ways[found++] = (struct way){ from, until };
    }
    return found;
}

/* To which side a way curves by what comes right before it and right after: it swings on where the hand came from, and winds up against where it goes next. 0 if nothing does. */
static struct vec swings_to(const struct vec *at, const struct way *ways, int count, int k, struct vec ahead)
{
    struct vec to = { 0 };
    if (k > 0 && ways[k - 1].to == ways[k].from) to = plus(to, unit_vec(minus(at[ways[k - 1].to], at[ways[k - 1].from])));
    if (k + 1 < count && ways[k + 1].from == ways[k].to) to = minus(to, unit_vec(minus(at[ways[k + 1].to], at[ways[k + 1].from])));
    return without(to, ahead);
}
static double arched(double come) { return 4 * come * (1 - come); }    /* how far the arc is there after a share of the way, of 1 in its middle */

/* How far an arm carries its hand to a side from where it is, seen from its shoulder: on a ball around that, if it is stretched as far as it goes. */
static struct vec carried_to(struct vec out, struct vec side, double much, double arm)
{
    const double reach = fmax(STRETCHED * arm, long_is(out));
    struct vec to = plus_times(out, side, much);
    if (long_is(to) > reach) to = times(unit_vec(to), reach);
    return minus(to, out);
}

/* By how much each frame of a way goes elsewhere, and how far that is in its middle, m. toward: to which side, 0 if it is not said. 0 if it is round enough. */
static double curve_way(const struct arm_goes *a, const struct way *ways, int count, int k, double share, struct vec toward, struct vec *by)
{
    const struct way w = ways[k];
    const struct vec *at = a->at, from = at[w.from], straight = minus(at[w.to], from);
    const double length = long_is(straight);
    if (length < SMALLEST) return 0;
    const struct vec ahead = unit_vec(straight);
    double all = 0, is_off = 0, come = 0;
    struct vec side = without(toward, ahead), furthest = { 0 };
    const bool said = long_is(side) > GOES_BY;       /* a side that lies along the way is none */
    if (said) side = unit_vec(side);
    for (int f = w.from + 1; f <= w.to; f++) {
        const struct vec off = without(minus(at[f], from), ahead);
        all += pace(at, f);
        if (said) is_off = fmax(is_off, inner(off, side));
        else if (long_is(off) > is_off) { is_off = long_is(off); furthest = off; }
    }
    if (is_off >= share * length) return 0;
    double much = share * length - is_off;
    if (!said) {
        const int half = (w.from + w.to) / 2;
        const struct vec out = minus(at[half], a->shoulder[half]), away = without(minus(mix_vecs(from, at[w.to], 0.5), a->shoulder[half]), ahead), swings = swings_to(at, ways, count, k, ahead);
        side = unit_vec(is_off > ITS_OWN * length ? furthest : long_is(swings) > GOES_BY ? swings : long_is(away) > SMALLEST / 2 ? away : without((struct vec){ 0, 1, 0 }, ahead));
        if (inner(carried_to(out, side, much, a->length), side) < much / 2) {    /* an arm that is stretched already waves like a wing: down through the front and up through the back */
            side = unit_vec(times(across(ahead, out), a->side == LEFT ? -1 : 1));
            much = sqrt(share * share * length * length - is_off * is_off);
        }
    }
    double most = 0;
    for (int f = w.from + 1; f < w.to; f++) {
        come += pace(at, f);
        by[f] = carried_to(minus(at[f], a->shoulder[f]), side, much * arched(come / all), a->length);
        most = fmax(most, long_is(by[f]));
    }
    return most;
}

static bool curve_arm(struct change *c, struct posed *p, int side, double share, const char *words, char *why)
{
    static const double TOLD = 0.02;                 /* m */
    const struct skeleton *s = &c->her->s;
    const struct limb arm = limb_of(s, UPPER_ARM, side);
    const int hips = s->is[HIPS];
    struct vec *at = room_for(c->count, sizeof *at), *even = room_for(c->count, sizeof *even), *shoulder = room_for(c->count, sizeof *shoulder), *toward = room_for(c->count, sizeof *toward), *by = room_for(c->count, sizeof *by);
    struct way *ways = room_for(c->count, sizeof *ways);
    double lacks = 0, most = 0;
    struct arm_goes goes = { even, shoulder, 0, side };
    bool right = true;
    for (int f = 0; f < c->count; f++) {
        posed_take(p, c->was, f);
        const struct vec spot = { p->at[hips].x, 0, p->at[hips].z };
        at[f] = minus(p->at[arm.end], spot);
        shoulder[f] = minus(p->at[arm.upper], spot);
        goes.length = long_is(minus(p->at[arm.lower], p->at[arm.upper])) + long_is(minus(p->at[arm.end], p->at[arm.lower]));
        char word[16];
        for (int end = 0, k = 0; right && sscanf(words + k, " %15s%n", word, &end) == 1; k += end) {
            const struct vec way = change_way(c, p, word);
            if (!(right = long_is(way) > 0)) refuse(why, "curve needs %s", c->kind->needs);
            toward[f] = plus(toward[f], way);
        }
    }
    even_out(at, c->count, even);
    const int found = right ? find_ways(even, c->count, ways) : 0;
    int curved = 0;
    for (int k = 0; k < found; k++) {
        const double so = curve_way(&goes, ways, found, k, share, toward[(ways[k].from + ways[k].to) / 2], by);
        curved += so > 0;
        most = fmax(most, so);
    }
    for (int f = 0; f < c->count; f++) {
        if (long_is(by[f]) < 1e-9) continue;
        posed_take(p, c->was, f);
        lacks = fmax(lacks, change_reach(p, side, plus(p->at[arm.end], by[f])));
        change_follow_arm(c, p, side, f);
    }
    if (right) change_tell(c, "%d of %d ways of her %s hand go in an arc now, by up to %.0f cm; ", curved, found, side ? "right" : "left", most * 100);
    if (lacks > TOLD) change_tell(c, "HER %s HAND " SAYS_TOO_SHORT " by up to %.0f cm of its arc, as her arm is too short; ", side ? "RIGHT" : "LEFT", lacks * 100);
    free(at); free(even); free(shoulder); free(toward); free(by); free(ways);
    return right;
}

static bool make_curve(struct change *c, const char *words, char *why)
{
    static const double MOST = 0.5;                  /* of its length: half a circle */
    const unsigned arms = 1u << CHANGES_LEFT_ARM | 1u << CHANGES_RIGHT_ARM | 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND;
    double share;
    int end = 0;
    if (sscanf(words, " %lf%n", &share, &end) != 1 || !end || !(share > 0 && share <= MOST) || c->line->parts & ~arms) return refuse(why, "curve needs %s", c->kind->needs);
    struct posed p;
    bool right = true;
    posed_begin(&p, &c->her->s);
    for (int side = 0; right && side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_ARM + side)) right = curve_arm(c, &p, side, share, words + end, why);
    posed_end(&p);
    return right;
}
const struct kind KIND_CURVE = { "curve", "left-arm, right-arm or arms, and how far each way is to be off the straight one at the least, as a share of its length, up to 0.5; behind it may stand to which side, as in: arms curve 0.2, "
                                          "or left-arm curve 0.25 own-front up", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_curve, .moves_ends = true };
