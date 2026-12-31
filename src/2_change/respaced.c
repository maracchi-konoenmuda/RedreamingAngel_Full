/* respaced.c: finds each way of her arms by itself, and at which moment of its own way an arm is to be shown in each frame, for the way to have a tsume or a tame.
 * In:     how she goes in the default outfit, in the frames of a line and some around them; how fast a tsume is to be, or how long a tame is and how far she creeps in it
 * Out:    of each arm and each frame the moment that is seen then; and what was done with each way
 * Test:   tests/2_change/test_change_spacing.c
 *
 * A way of an arm is one of its wrist as her chest sees it, found and measured by the code of ways.exe. The arm only comes to a place of its way earlier or later, so the way itself stays, and so do its ends.
 *
 * Tsume. m is the middle of the fast stretch, as a share of the way's time. From either end to m, x from 0 to 1, time goes 1 + k w(x) times as fast, where w(1) = 1, w'(1) = 0 and the integral of w is 0: so what the
 * tsume wins goes to the slow parts on its own side, and what is seen at m stays in its frame. k is the least by which the way is as fast as was asked for: 0 where it nearly is already, so nothing begins at once.
 *
 * Tame. In the last frames of a freeze she creeps along the beginning of the way, slowly and a little faster and faster; the rest of the way begins as fast as the tame ends, and has its own frames. */
#include "respaced.h"
#include "agreed.h"
#include "memory.h"
#include "tsume.h"
#include "way_bow.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

enum { AROUND_IT = 60 };                             /* frames beyond both ends of the line that are looked at too, so that a way at an end is found as it is, and not cut off */
enum { TOGETHER = 2 };                               /* frames: arms whose ways begin and end no further apart than that go together */
static const double LONG_ENOUGH = 0.15;              /* legs, as in 7_ways; in a shorter way nobody sees how it is spaced */
static const double STILL = 0.02;                    /* legs a second, as in 7_ways; what is slower freezes */
static const double RESTS = 0.05;                    /* legs, 4 cm: a hand that comes no further than that from where it was on her pelvis lies on her, and it is her chest that turns */
static const double STAYS_CALM = 0.5;                /* of a jump, as in swung.c: neither elbow nor wrist, nor how a bone is turned, changes its speed by more within a frame, if it did not before */
static const double NEVER_SLOWER = 0.25;             /* times her own pace: slower than that, the slow parts of a way would freeze */

/* ---- How she goes ---- */

struct arm_goes {
    const struct skeleton *s;
    int side, count;
    struct vec *wrist, *elbow, *on_her;              /* of each frame, m: as her chest sees them; and the wrist as her pelvis does */
    int bone_count, *bones;                          /* shoulder, arm, hand and fingers */
    struct quat *turns;                              /* of each frame all of these, as their parents see them */
    double *legs, *speeds;                           /* of the wrist, as way_bow.h has them */
    double *gone;                                    /* legs, how far the wrist has come since the first frame */
    struct point_way *found;                         /* all of its ways, short ones too */
    int found_count;
};

static struct arm_goes arm_goes_begin(const struct body *her, int side, int count)
{
    const struct skeleton *s = &her->s;
    struct arm_goes a = { s, side, count, room_for(count, sizeof(struct vec)), room_for(count, sizeof(struct vec)), room_for(count, sizeof(struct vec)), 0, room_for(s->count, sizeof(int)) };
    for (int i = 0; i < s->count; i++) {
        const int part = her->part[i];
        if ((part == CHANGES_LEFT_ARM + side || part == CHANGES_LEFT_HAND + side) && (s->nth[i] >= 0 || body_finger(s->names[i], side) >= 0)) a.bones[a.bone_count++] = i;
    }
    a.turns = room_for((size_t)count * a.bone_count, sizeof *a.turns);
    a.legs = room_for(3 * (size_t)count, sizeof *a.legs);
    a.speeds = room_for(count, sizeof *a.speeds);
    a.gone = room_for(count, sizeof *a.gone);
    a.found = room_for(count, sizeof *a.found);
    return a;
}
static void arm_goes_end(struct arm_goes *a)
{
    free(a->wrist); free(a->elbow); free(a->on_her); free(a->bones); free(a->turns); free(a->legs); free(a->speeds); free(a->gone); free(a->found);
}

static struct vec seen_from(const struct danced *one, int by, int bone) { return turn_vec(back(danced_round(one, 0, by)), minus(danced_is_at(one, 0, bone), danced_is_at(one, 0, by))); }
static void see_arm(const struct danced *one, struct arm_goes *a, int f)
{
    const struct skeleton *s = a->s;
    const struct limb limb = limb_of(s, UPPER_ARM, a->side);
    a->wrist[f] = seen_from(one, s->is[SPINE2], limb.end);
    a->elbow[f] = seen_from(one, s->is[SPINE2], limb.lower);
    a->on_her[f] = seen_from(one, s->is[PELVIS], limb.end);
    for (int k = 0; k < a->bone_count; k++) a->turns[(size_t)f * a->bone_count + k] = danced_at(one, 0)[a->bones[k]].turn;
}

static void find_ways(struct arm_goes *a)
{
    struct vec *even = room_for(a->count, sizeof *even);
    joint_legs(a->wrist, a->count, a->s->leg, a->legs);
    joint_speeds(a->legs, a->count, a->speeds);
    for (int f = 1; f < a->count; f++) a->gone[f] = a->gone[f - 1] + way_long(a->legs, f - 1, f);
    point_even(a->wrist, a->count, even);
    a->found_count = point_ways(even, a->count, a->found);
    for (int k = 0; k < a->found_count; k++) a->found[k] = way_moving(a->speeds, a->found[k]);
    free(even);
}

/* ---- One way, at other times ---- */

struct side_of_it { double begins, slope, square, cube; };                      /* w(x) of one side of a tsume: begins + slope x + square x^2 + cube x^3 */
static struct side_of_it side_that_begins(double begins) { return (struct side_of_it){ begins, -6 - 6 * begins, 15 + 9 * begins, -8 - 4 * begins }; }
static double gone_by(const struct side_of_it *w, double x) { return x * (w->begins + x * (w->slope / 2 + x * (w->square / 3 + x * w->cube / 4))); }    /* its integral from 0 on */

struct one_way {
    struct point_way in;
    bool asked, rests, reaches_out, falls_short;
    int beside;                                      /* which way of the other arm goes together with it; -1 if none does */
    double length, fastest;                          /* legs; legs a second */
    double middle, slow_at[SIDES];                   /* of a tsume: m; and w at the way's beginning and at its end: -1 where she is slow there, up to 0 where she is not, as what goes on before and behind keeps its time */
    double by;                                       /* k */
    int tame;                                        /* frames */
    double pace, pace_now;
};
static const double SOFTLY_FROM = 0.6;               /* of the mean speed of a tame: so fast she creeps at its beginning. It grows with the square of the time, to 1.8 times the mean at its end */
static const double ENDS_AT = 0.45;                  /* of the way's fastest: so fast a tame may get at the most, a little less than what counts as a tsume */

static double linear(const double *row, double at)
{
    const int f = (int)at;
    return at == f ? row[f] : row[f] + (at - f) * (row[f + 1] - row[f]);
}
static double when_gone(const struct arm_goes *a, int from, int to, double gone)    /* the moment between two frames at which the wrist has come so far */
{
    int f = from;
    while (f + 1 < to && a->gone[f + 1] < gone) f++;
    const double step = a->gone[f + 1] - a->gone[f];
    return f + (step > 0 ? limit((gone - a->gone[f]) / step, 0, 1) : 0);
}

static double tame_far(const struct one_way *w, double share, const struct arm_goes *a) { return a->gone[w->in.from] - a->gone[w->in.from - w->tame] + share * w->length; }    /* legs */
static double tame_ends(const struct one_way *w, double creeps) { return (3 - 2 * SOFTLY_FROM) * creeps / w->tame; }    /* legs a frame */

/* Which moment is seen in a frame, from the first one of the tame, or of the way, to the way's last. */
static double seen_in(const struct arm_goes *a, const struct one_way *w, double share, int f)
{
    const int from = w->in.from, to = w->in.to, begins = from - w->tame;
    if (f <= begins || f >= to) return f;
    if (w->tame) {
        const double creeps = tame_far(w, share, a), leaves = when_gone(a, begins, to, a->gone[begins] + creeps);
        if (f < from) { const double x = (double)(f - begins) / w->tame; return when_gone(a, begins, to, a->gone[begins] + creeps * x * (SOFTLY_FROM + (1 - SOFTLY_FROM) * x * x)); }
        const double x = (double)(f - from) / (to - from), y = 1 - x, slope = fmin(tame_ends(w, creeps) * FRAMES_A_SECOND / fmax(linear(a->speeds, leaves), STILL), 1);
        return y * y * (1 + 2 * x) * leaves + x * x * (3 - 2 * x) * to + (to - from) * (x * y * y * slope - x * x * y);    /* as in warp.c, with her own pace at the end */
    }
    const double all = to - from, at = (f - from) / all;
    const bool behind = at > w->middle;
    const double long_is_it = behind ? 1 - w->middle : w->middle, x = (behind ? 1 - at : at) / long_is_it;
    const struct side_of_it side = side_that_begins(w->slow_at[behind]);
    const double seen = long_is_it * (x + w->by * gone_by(&side, x));
    return behind ? to - all * seen : from + all * seen;
}

static struct vec place_between(const struct vec *at, int count, double f)      /* on Catmull and Rom's line through the frames around it, as place_seen of warp.c has it */
{
    const int b = (int)f;
    const double x = f - b;
    if (x == 0) return at[b];
    const struct vec first = minus(at[b + 1], at[max(b - 1, 0)]), second = minus(plus(times(at[max(b - 1, 0)], 2), times(at[b + 1], 4)), plus(times(at[b], 5), at[min(b + 2, count - 1)])), third = plus(minus(at[min(b + 2, count - 1)], at[max(b - 1, 0)]), times(minus(at[b], at[b + 1]), 3));
    return plus(at[b], times(plus(plus(times(first, x), times(second, x * x)), times(third, x * x * x)), 0.5));
}

static double pace_of(const double *legs, const double *speeds, int from, int to) { return speeds[from + fastest_in(speeds + from, to - from + 1)] / (way_long(legs, from, to) * FRAMES_A_SECOND / (to - from)); }    /* as in 7_ways */
static double pace_with(const struct arm_goes *a, const struct one_way *w, double share)
{
    const int begins = w->in.from - w->tame, first = max(begins - BOW_REACH, 0), last = min(w->in.to + BOW_REACH, a->count - 1), count = last - first + 1;
    struct vec *at = room_for(count, sizeof *at);
    double *legs = room_for(3 * (size_t)count, sizeof *legs), *speeds = room_for(count, sizeof *speeds);
    for (int f = first; f <= last; f++) at[f - first] = place_between(a->wrist, a->count, seen_in(a, w, share, f));
    joint_legs(at, count, a->s->leg, legs);
    joint_speeds(legs, count, speeds);
    const double pace = pace_of(legs, speeds, w->in.from - first, w->in.to - first);
    free(at); free(legs); free(speeds);
    return pace;
}

/* Whether nothing jumps by it: neither elbow nor wrist, nor any bone from the shoulder to the finger tips in how it is turned, changes its speed further at once than half of a jump, or than it does in these frames anyway. */
static struct quat turned_between(const struct arm_goes *a, int bone, double f)
{
    const int b = (int)f;
    const struct quat from = a->turns[(size_t)b * a->bone_count + bone];
    return f == b ? from : mix_quats(from, a->turns[((size_t)b + 1) * a->bone_count + bone], f - b);
}
static double turns_sudden(const struct arm_goes *a, int bone, const double at[3]) { return fabs(degrees_apart(turned_between(a, bone, at[2]), turned_between(a, bone, at[1])) - degrees_apart(turned_between(a, bone, at[1]), turned_between(a, bone, at[0]))); }
static double goes_sudden(const struct arm_goes *a, const struct vec *way, const double at[3]) { const struct vec is = place_between(way, a->count, at[1]); return long_is(plus(minus(place_between(way, a->count, at[2]), is), minus(place_between(way, a->count, at[0]), is))); }
static bool body_can(const struct arm_goes *a, const struct one_way *w, double share)
{
    const int first = max(w->in.from - w->tame, 1), last = min(w->in.to, a->count - 2);
    const struct vec *const ways[] = { a->wrist, a->elbow };
    for (int k = 0; k < _countof(ways) + a->bone_count; k++) {
        const bool goes = k < _countof(ways);
        double was = goes ? STAYS_CALM * PLACE_MAY_JUMP / 1000 : STAYS_CALM * TURN_MAY_JUMP, is = 0;
        for (int f = first; f <= last; f++) {
            const double before[3] = { f - 1, f, f + 1 }, now[3] = { seen_in(a, w, share, f - 1), seen_in(a, w, share, f), seen_in(a, w, share, f + 1) };
            was = fmax(was, goes ? goes_sudden(a, ways[k], before) : turns_sudden(a, k - _countof(ways), before));
            is = fmax(is, goes ? goes_sudden(a, ways[k], now) : turns_sudden(a, k - _countof(ways), now));
        }
        if (is > was) return false;
    }
    return true;
}

/* ---- Looking at a way ---- */

static bool rests_on_her(const struct arm_goes *a, struct point_way in)
{
    double most = 0;
    for (int f = in.from; f <= in.to; f++) most = fmax(most, long_is(minus(a->on_her[f], a->on_her[in.from])));
    return most < RESTS * a->s->leg;
}

static void look_at(const struct arm_goes *a, struct point_way in, struct frames line, struct one_way *w)
{
    enum { COUNTS = 8 };                             /* the power of a speed by which a frame has a say in where the middle of the fast stretch is: all but the tsume alone, and no frame by chance */
    const int from = in.from, to = in.to;
    *w = (struct one_way){ .in = in, .beside = -1, .length = way_long(a->legs, from, to), .fastest = a->speeds[from + fastest_in(a->speeds + from, to - from + 1)] };
    if (w->length <= LONG_ENOUGH) return;
    w->reaches_out = from < line.last && to > line.first && (from < line.first || to > line.last);
    w->rests = from >= line.first && to <= line.last && rests_on_her(a, in);
    w->asked = from >= line.first && to <= line.last && !w->rests;
    w->pace = w->pace_now = pace_of(a->legs, a->speeds, from, to);
    double all = 0;
    for (int f = from; f <= to; f++) { const double says = pow(a->speeds[f] / w->fastest, COUNTS); all += says; w->middle += says * (f - from) / (to - from); }
    w->middle = limit(w->middle / all, 0.25, 0.75);  /* nearer to an end than that a tsume would have no slow part on that side to win frames from */
    for (int end = 0; end < SIDES; end++) w->slow_at[end] = -1 + fmin(a->speeds[end ? to : from] / (OF_THE_FASTEST * w->fastest), 1);
}

static bool go_together(const struct one_way *a, const struct one_way *b) { return a->asked && b->asked && abs(a->in.from - b->in.from) <= TOGETHER && abs(a->in.to - b->in.to) <= TOGETHER; }

/* ---- A tsume ---- */

static double most_of(const struct one_way *w)       /* k beyond which she would be too slow somewhere */
{
    enum { TRIED = 32 };
    double least = 0;
    for (int end = 0; end < SIDES; end++) {
        const struct side_of_it side = side_that_begins(w->slow_at[end]);
        for (int i = 0; i <= TRIED; i++) { const double x = (double)i / TRIED; least = fmin(least, side.begins + x * (side.slope + x * (side.square + x * side.cube))); }
    }
    return (1 - NEVER_SLOWER) / -least;
}
static double paced_by(const struct arm_goes *a, struct one_way w, double by) { w.by = by; return pace_with(a, &w, 0); }
static void look_for_tsume(const struct arm_goes *a, struct one_way *w, double pace)
{
    enum { STEPS = 32, HALVINGS = 12 };
    const double most = most_of(w);
    w->by = 0;
    w->falls_short = false;
    if (w->pace >= pace) return;
    for (int k = 1; k <= STEPS; k++) {
        double enough = most * k / STEPS, short_of = most * (k - 1) / STEPS;
        if (paced_by(a, *w, enough) < pace) continue;
        for (int i = 0; i < HALVINGS; i++) { const double half = (enough + short_of) / 2; if (paced_by(a, *w, half) >= pace) enough = half; else short_of = half; }
        w->by = enough;
        return;
    }
    w->by = most;
    w->falls_short = true;
}
static void keep_calm(const struct arm_goes *a, struct one_way *w, const struct arm_goes *other, struct one_way *beside)    /* less of it where something would jump, for both arms if they go together */
{
    enum { STEPS = 16 };
    const double by = w->by;
    for (int k = STEPS; k > 0 && w->by > 0; k--) {
        w->by = by * k / STEPS;
        if (beside) beside->by = w->by;
        if (body_can(a, w, 0) && (!beside || body_can(other, beside, 0))) return;
        w->falls_short = true;
        if (beside) beside->falls_short = true;
    }
    w->by = 0;
    if (beside) beside->by = 0;
}

/* ---- A tame ---- */

static int freezes_before(const struct arm_goes *a, const struct one_way *w, int first)    /* for how many frames right before the way */
{
    int f = w->in.from;
    while (f > first && a->speeds[f - 1] < STILL) f--;
    return w->in.from - f;
}
static bool tame_fits(const struct arm_goes *a, const struct one_way *w, double share)
{
    const double creeps = tame_far(w, share, a), slowest = SOFTLY_FROM * creeps / w->tame * FRAMES_A_SECOND;
    return slowest > STILL && tame_ends(w, creeps) * FRAMES_A_SECOND < ENDS_AT * w->fastest && body_can(a, w, share);
}

/* ---- All of them ---- */

struct both_arms { const struct arm_goes *arms; struct one_way *ways[SIDES]; bool asked[SIDES]; };
static struct one_way *way_beside(const struct both_arms *b, int side, const struct one_way *w) { return w->beside < 0 ? NULL : &b->ways[!side][w->beside]; }

static void look_at_ways(const struct both_arms *b, int side, struct frames line, struct spacing asked, double beat)
{
    const struct arm_goes *a = &b->arms[side];
    int k;
#pragma omp parallel for schedule(dynamic, 1)
    for (k = 0; k < a->found_count; k++) {
        struct one_way *w = &b->ways[side][k];
        look_at(a, a->found[k], line, w);
        if (!w->asked) continue;
        if (asked.for_a == SPACED_TSUME) { look_for_tsume(a, w, asked.pace); continue; }
        const int freezes = freezes_before(a, w, max(line.first, k ? a->found[k - 1].to : 0));
        w->tame = freezes < SHORTEST_TAME * beat ? 0 : min(freezes, (int)(asked.beats * beat + 0.5));
    }
}

/* Two arms that go together have one spacing. Where only one of them freezes, only that one can creep: the other is still on the way before. */
static void put_together(const struct both_arms *b, struct spacing asked)
{
    for (int k = 0; k < b->arms[LEFT].found_count; k++) for (int i = 0; i < b->arms[RIGHT].found_count; i++) {
        struct one_way *l = &b->ways[LEFT][k], *r = &b->ways[RIGHT][i];
        if (!go_together(l, r) || (asked.for_a == SPACED_TAME && !(l->tame && r->tame))) continue;
        l->beside = i;
        r->beside = k;
        l->tame = r->tame = min(l->tame, r->tame);
        if (l->by == 0 && r->by == 0) continue;
        l->middle = r->middle = (l->middle + r->middle) / 2;
        for (int end = 0; end < SIDES; end++) l->slow_at[end] = r->slow_at[end] = (l->slow_at[end] + r->slow_at[end]) / 2;
        look_for_tsume(&b->arms[LEFT], l, asked.pace);    /* once more, as the middle is another one now */
        look_for_tsume(&b->arms[RIGHT], r, asked.pace);
        l->by = r->by = fmax(l->by, r->by);              /* so the slower one is as fast as was asked for */
    }
}

static void hold_back(const struct both_arms *b, int side, struct spacing asked)    /* what would jump, or freeze */
{
    int k;
#pragma omp parallel for schedule(dynamic, 1)
    for (k = 0; k < b->arms[side].found_count; k++) {
        const struct arm_goes *a = &b->arms[side], *other = &b->arms[!side];
        struct one_way *w = &b->ways[side][k], *beside = way_beside(b, side, w);
        if (!w->asked || (beside && side == RIGHT)) continue;    /* the left one sees to both */
        if (asked.for_a == SPACED_TSUME) { keep_calm(a, w, other, beside); continue; }
        if (!w->tame || (tame_fits(a, w, asked.share) && (!beside || tame_fits(other, beside, asked.share)))) continue;
        w->tame = 0;
        w->falls_short = true;
        if (beside) { beside->tame = 0; beside->falls_short = true; }
    }
}

static void write_down(const struct both_arms *b, int side, const struct change *c, struct frames line, int begins, double share, struct respaced *r)
{
    const struct arm_goes *a = &b->arms[side];
    for (int k = 0; k < a->found_count; k++) {
        struct one_way *w = &b->ways[side][k];
        const bool spaced = w->tame || w->by > 0;
        r->rest += w->rests;
        r->reach_out += w->reaches_out;
        if (!w->asked) continue;
        if (spaced) w->pace_now = pace_with(a, w, share);
        for (int f = w->in.from - w->tame + 1; spaced && f < w->in.to; f++) r->seen[side][f - line.first] = limit(f + (seen_in(a, w, share, f) - f) * c->line->by, line.first, line.last) - line.first;
        r->ways = more_room(r->ways, r->count, sizeof *r->ways);
        r->ways[r->count++] = (struct spaced_way){ side, { begins + w->in.from, begins + w->in.to }, w->falls_short ? IS_SHORT_OF_IT : spaced ? IS_SPACED : STAYS_AS_IT_IS, w->pace, w->pace_now, w->tame };
    }
}

void respaced_find(const struct change *c, struct spacing asked, struct respaced *r)
{
    const int count = c->count + 2 * AROUND_IT, begins = c->when.all.first - AROUND_IT;
    const struct frames line = { AROUND_IT, AROUND_IT + c->count - 1 };
    struct change in_default = *c;                   /* all outfits go by what the default one says, or an arm would be elsewhere in each */
    struct arm_goes arms[SIDES];
    struct both_arms b = { arms };
    int f, side;
    in_default.her = c->sources[c->dancer].bodies[0];
    in_default.all = c->all_in_default;
    *r = (struct respaced){ 0 };
    for (side = 0; side < SIDES; side++) arms[side] = arm_goes_begin(in_default.her, side, count);
#pragma omp parallel for schedule(static)
    for (f = 0; f < count; f++) {
        struct danced one;
        const bool is_own = change_frame(&in_default, max(begins + f, c->sources[c->dancer].begins), &one);
        for (int i = 0; i < SIDES; i++) see_arm(&one, &arms[i], f);
        if (is_own) danced_free(&one);
    }
    for (side = 0; side < SIDES; side++) {
        if (!change_asks(c, CHANGES_LEFT_ARM + side)) continue;    /* it has no ways then, and so none that goes together with one of the other arm */
        find_ways(&arms[side]);
        b.ways[side] = room_for(arms[side].found_count, sizeof **b.ways);
        r->seen[side] = room_for(c->count, sizeof **r->seen);
        for (f = 0; f < c->count; f++) r->seen[side][f] = f;
        look_at_ways(&b, side, line, asked, 60.0 * FRAMES_A_SECOND / c->text->tempo);
    }
    put_together(&b, asked);
    for (side = 0; side < SIDES; side++) hold_back(&b, side, asked);
    for (side = 0; side < SIDES; side++) write_down(&b, side, c, line, begins, asked.share, r);
    for (side = 0; side < SIDES; side++) { free(b.ways[side]); arm_goes_end(&arms[side]); }
}

void respaced_free(struct respaced *r)
{
    free(r->ways);
    for (int side = 0; side < SIDES; side++) free(r->seen[side]);
    *r = (struct respaced){ 0 };
}
