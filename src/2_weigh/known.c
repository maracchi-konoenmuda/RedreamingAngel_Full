/* known.c: what has to be known of the dancers before they are given their weight: where each foot stands, how far her feet can carry her, when she is in the air, and what she holds.
 * In:     how they dance now, and the lines "reach" of the dance's text
 * Out:    everything that src/shared/weighed.h asks for, in some frames. On which side a limb passes another is found by passes.c
 * Test:   tests/2_weigh/test_weigh.c */
#include "known.h"
#include "body_limits.h"
#include "even.h"
#include "memory.h"
#include "passes.h"
#include "touch.h"
#include "weighed_pulls.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

/* ---- In the air, or not on the floor ---- */

/* How well the best parabola goes through some frames: how far one of them is off at the most, in m. bends: by how much a frame it falls the quicker. */
static double parabola(const double *high, int first, int last, double *bends)
{
    const int n = last - first + 1;
    double s2 = 0, s4 = 0, y = 0, ty = 0, tty = 0, worst = 0;
    for (int i = 0; i < n; i++) { const double t = i - (n - 1) / 2.0, h = high[first + i]; s2 += t * t; s4 += t * t * t * t; y += h; ty += t * h; tty += t * t * h; }
    const double bent = (n * tty - s2 * y) / (n * s4 - s2 * s2), at = (y - bent * s2) / n, goes = ty / s2;
    for (int i = 0; i < n; i++) { const double t = i - (n - 1) / 2.0; worst = fmax(worst, fabs(high[first + i] - at - goes * t - bent * t * t)); }
    *bends = -2 * bent;
    return worst;
}

/* When she is in the air. Her soles do not say it: what was read is smoothed, so they come off the floor while she still pushes. The middle of her weight does: from the frame in which the floor lets her
 * go to the one in which it takes her again it goes along one parabola. So it is the longest stretch that does so. If none does, as somebody pulled at her, it is the one that does so best.
 * And how she falls there: as a stone, unless she would have to go up far higher than she was read. False if it is no jump at all. */
static bool take_flight(struct w_given *g, const double *high, struct run air, double frame)
{
    static const double ALONG = 0.015, HIGHER = 1.25;        /* of how high she goes, off the parabola: with twice that much the frames in which she lands would count too; and of how high she was read: more would be another jump than the one that was danced */
    static const double CARRIED = 0.4;                       /* of her weight; if the floor carries that much at an end of the parabola, she still pushes there, or already lands */
    static const double FLOATS = 1;                          /* m/s2; whoever falls no quicker than that is not in a jump, however badly it was read, but floats over the floor */
    enum { SEEN_LATE = 5 };                                  /* frames; so much later than her soles say she lands at the earliest, or takes off */
    struct run best = { air.first + 2, air.after - 3 };
    double least = INFINITY, falls = 0;
    int longest = 0;
    for (int from = air.first - 1; from <= air.first + SEEN_LATE; from++) for (int to = air.after - 1 - SEEN_LATE; to <= air.after; to++) {
        double bends;
        if (to - from + 1 < FLIES_FOR) continue;
        const double off = parabola(high, from, to, &bends) / (fabs(bends) * (to - from) * (to - from) / 8);
        if (bends <= 0 || (off <= ALONG ? longest > to - from + 1 || (longest == to - from + 1 && off >= least) : longest || off >= least)) continue;
        if (off <= ALONG) longest = to - from + 1;
        least = off;
        best = (struct run){ from, to };
        falls = bends / (frame * frame);
    }
    if (falls < FLOATS) return false;
    const double bends = falls * frame * frame;
    while (best.after - best.first > FLIES_FOR && high[best.first] + high[best.first + 2] - 2 * high[best.first + 1] + bends > CARRIED * bends) best.first++;
    while (best.after - best.first > FLIES_FOR && high[best.after] + high[best.after - 2] - 2 * high[best.after - 1] + bends > CARRIED * bends) best.after--;
    for (int i = best.first + 1; i < best.after; i++) g[i].falls = fmin(W_FALLS_BY, HIGHER * falls);
    return true;
}

/* How high the lowest corner of a sole is; at: all of them. */
static double sole_is(const struct w_figure *f, const struct w_pose *p, int side, struct vec at[W_SOLES / 2])
{
    double low = INFINITY;
    for (int s = 0; s < W_SOLES / 2; s++) { const struct w_place *sole = &f->soles[side * W_SOLES / 2 + s]; at[s] = w_on(p, sole->bone, sole->at); low = fmin(low, at[s].y); }
    return low;
}

/* By how much a foot has to come up so that no part of the shoe is deeper in the floor than it may be. */
static double comes_out(const struct w_figure *f, const struct w_pose *p, int side, double floats)
{
    struct vec at[W_SOLES / 2];
    double low = sole_is(f, p, side, at);
    for (int k = side * W_EDGES / 2; k < (side + 1) * W_EDGES / 2; k++) low = fmin(low, w_edge_is(f, p, k).y);
    return fmax(-PULLED.in_floor - (low - floats), 0);
}

/* Where neither sole is on the floor: she jumps, or was read too high and only floats over it. */
static void take_air(struct known *k, int her)
{
    enum { NO_JUMP = 60 };                                   /* frames; to be in the air for so long somebody would have to jump 1.2 m high */
    const int n = k->w.frames;
    struct w_given *g = &k->given[her * n];
    const struct w_pose *p = &k->w.poses[her * n];
    double *high = room_for(n, sizeof *high), *low = room_for(n, sizeof *low);
    bool *off = room_for(n, sizeof *off);
    for (int i = 0; i < n; i++) {
        struct vec at[W_SOLES / 2];
        high[i] = p[i].middle.y;
        low[i] = fmin(sole_is(&k->figures[her], &p[i], LEFT, at), sole_is(&k->figures[her], &p[i], RIGHT, at));
        off[i] = low[i] >= ON_THE_FLOOR;
    }
    for (struct run air = { 0 }; next_run(off, n, &air);) {
        const int length = air.after - air.first;
        const bool ends = air.first > 0 && air.after < n;    /* otherwise nobody sees where she comes from, or goes */
        if (length < FLIES_FOR || (!ends && length < NO_JUMP) || (ends && length < NO_JUMP && take_flight(g, high, air, k->w.frame))) continue;
        for (int i = air.first; i < air.after; i++) g[i].floats = low[i] - PULLED.floats;
    }
    free(high);
    free(low);
    free(off);
}

/* ---- Where each foot stands ---- */

static const double STANDS_LOW = 0.025, STANDS_SLOW = 0.0022, GOES_ON = 0.0035;    /* m over where a ball is as she is built; and m over the floor from one frame to the next: slower than the first it comes to stand, and faster than the second it no longer does */
static const double MAY_GIVE = 0.008;                        /* m; so far a ball that stands goes from the middle of its spot at the most: soles give, and turn */
static const double SAME_SPOT = 0.015;                       /* m; two stands that near with hardly a frame between are one */
enum { STANDS_FOR = 4, NOT_LIFTED = 3 };                     /* frames: no foot stands for less, and none is lifted for less */

static void add_stand(struct known *k, int *room, struct w_stand s)
{
    if (k->w.stand_count == *room) {
        struct w_stand *more = room_for(*room = *room * 2 + 64, sizeof *more);
        if (k->stands) memcpy(more, k->stands, k->w.stand_count * sizeof *more);
        free(k->stands);
        k->stands = more;
    }
    k->stands[k->w.stand_count++] = s;
}

static void find_stands(struct known *k, int her, int side, double built, const struct vec *ball, int *room)
{
    const int n = k->w.frames, from = k->w.stand_count;
    bool stands = false;
    int first = 0;
    for (int f = 0; f <= n; f++) {
        const int a = max(f - 1, 0), b = min(f + 1, n - 1);
        bool now = false;
        if (f < n) {
            const struct vec before = minus(ball[f], ball[a]), next = minus(ball[b], ball[f]);
            const double goes = fmin(hypot(before.x, before.z), hypot(next.x, next.z));    /* the slower of both: the frame in which it lands or lifts belongs to the stand */
            now = ball[f].y - built < STANDS_LOW && goes < (stands ? GOES_ON : STANDS_SLOW);
        }
        const bool leaps = now && stands && hypot(ball[f].x - ball[a].x, ball[f].z - ball[a].z) > SAME_SPOT;    /* in one frame, from one spot to the next */
        if (now && !stands) first = f;
        if ((!now || leaps) && stands && f - first >= STANDS_FOR) {
            struct w_stand *last = k->w.stand_count > from ? &k->stands[k->w.stand_count - 1] : NULL;
            const struct vec off = last ? minus(ball[first], ball[last->after - 1]) : UPWARDS;
            if (last && first - last->after <= NOT_LIFTED && hypot(off.x, off.z) < SAME_SPOT) last->after = f;
            else add_stand(k, room, (struct w_stand){ her, side, first, f });
        }
        if (leaps) first = f;
        stands = now;
    }
}

/* A foot that goes from one spot to the next in less time than a foot needs is given more: it lifts earlier and lands later, and goes over the floor. */
static void give_time(struct known *k, int her, int side, int from, const struct vec *ball)
{
    static const double OF_WHAT_IT_CAN = 0.6, LIFTS = 0.12, LIFTS_LEAST = 0.012, LIFTS_MOST = 0.04;    /* of how suddenly a foot changes its way at the most; of how far it goes, so high it goes; and m */
    static const double SHAKES = 0.02;                       /* m; what goes less far is no step */
    const double can = FOOT_CHANGES * OF_WHAT_IT_CAN * k->figures[her].most_changed[8] / FOOT_CHANGES;
    for (int s = from; s + 1 < k->w.stand_count; s++) {
        struct w_stand *one = &k->stands[s], *next = &k->stands[s + 1];
        const struct vec off = minus(ball[next->first], ball[one->after - 1]);
        const double way = hypot(off.x, off.z);
        const int has = next->first - one->after, needs = way < SHAKES ? 0 : (int)ceil(3.2 * sqrt(way / can));    /* 2 roots if it were hurried on for one half and held back for the other; a softer way takes some more */
        if (has >= needs) continue;
        const int lacks = needs - has, one_can = max(one->after - one->first - STANDS_FOR, 0) / 2, next_can = max(next->after - next->first - STANDS_FOR, 0) / 2;
        const int earlier = min(one_can, max(lacks / 2, lacks - next_can)), later = min(next_can, lacks - earlier);
        one->after -= earlier;
        next->first += later;
        const double high = limit(LIFTS * way, LIFTS_LEAST, LIFTS_MOST);
        for (int f = one->after; f < next->first; f++) { const double x = (f - one->after + 1.0) / (next->first - one->after + 1.0); k->given[her * k->w.frames + f].lift[side] = high * 4 * x * (1 - x); }
    }
}

static void take_feet(struct known *k, int her, double built[SIDES], int *room)
{
    const int n = k->w.frames;
    struct w_given *g = &k->given[her * n];
    const struct w_pose *p = &k->w.poses[her * n];
    struct vec *ball = room_for(n, sizeof *ball);
    for (int f = 0; f < n; f++) g[f].stand[LEFT] = g[f].stand[RIGHT] = -1;
    for (int side = 0; side < SIDES; side++) {
        const int from = k->w.stand_count;
        for (int f = 0; f < n; f++) { ball[f] = p[f].at[W_ON_SIDE(W_TOE, side)]; ball[f].y -= g[f].floats; }
        find_stands(k, her, side, built[side], ball, room);
        give_time(k, her, side, from, ball);
        for (int s = from; s < k->w.stand_count; s++) {
            const int first = k->stands[s].first, after = k->stands[s].after;
            struct vec middle = { 0 };
            for (int f = first; f < after; f++) middle = plus_times(middle, ball[f], 1.0 / (after - first));
            for (int f = first; f < after; f++) {
                const struct vec off = { ball[f].x - middle.x, 0, ball[f].z - middle.z };
                g[f].stand[side] = s;
                g[f].ball[side] = plus((struct vec){ middle.x, ball[f].y + comes_out(&k->figures[her], &p[f], side, g[f].floats), middle.z }, times(off, fmin(1, MAY_GIVE / fmax(long_is(off), 1e-9))));
                g[f].heel[side] = minus(p[f].at[W_ON_SIDE(W_FOOT, side)], p[f].at[W_ON_SIDE(W_TOE, side)]);
            }
        }
    }
    free(ball);
}

/* ---- How far her feet can carry her ---- */

/* Whoever stands is a pendulum on its feet, the wrong way up: the middle of its weight is pushed away from the point through which the floor carries it, the quicker the further it is from
 * there. If one asks which ways of the middle never end in a fall, it comes to this: it has to be a mean over time of points in the soles, those now counting most, and those before
 * and behind less and less, by half in 0.2 s. So a single step, a lean into a move and a fall that the other foot catches in time are all possible, and to hang for long over no foot is not. */
static void take_leans(struct known *k, int her)
{
    static const double TOUCHES = 0.02;                      /* m: a sole's corner so near to the floor carries, if the lowest of that foot is on it */
    const int n = k->w.frames;
    struct w_given *g = &k->given[her * n];
    const struct w_pose *p = &k->w.poses[her * n];
    const struct w_figure *f = &k->figures[her];
    double (*reach)[W_WAYS] = room_for(n, sizeof *reach), *high = room_for(n, sizeof *high);
    bool *carried = room_for(n, sizeof *carried);
    for (int i = 0; i < n; i++) {
        high[i] = p[i].middle.y;
        for (int w = 0; w < W_WAYS; w++) reach[i][w] = -INFINITY;
        for (int side = 0; side < SIDES; side++) {
            struct vec at[W_SOLES / 2];
            const double low = sole_is(f, &p[i], side, at) - g[i].floats;
            for (int s = 0; low < ON_THE_FLOOR && s < W_SOLES / 2; s++) if (at[s].y - g[i].floats < TOUCHES) for (int w = 0; w < W_WAYS; w++) reach[i][w] = fmax(reach[i][w], inner(at[s], k->w.ways[w]));
            carried[i] = carried[i] || low < ON_THE_FLOOR;
        }
    }
    for (struct run r = { 0 }, air = { 0 }; r.first < n; r.first = air.after + 1) {    /* in the air she goes from where she left the floor to where she lands */
        for (air.first = r.first; air.first < n && carried[air.first];) air.first++;
        for (air.after = air.first; air.after < n && !carried[air.after];) air.after++;
        for (int i = air.first; i < air.after; i++) for (int w = 0; w < W_WAYS; w++) {
            const double *from = air.first ? reach[air.first - 1] : NULL, *to = air.after < n ? reach[air.after] : NULL;
            const double share = (double)(i - air.first + 1) / (air.after - air.first + 1);
            reach[i][w] = from && to ? from[w] + (to[w] - from[w]) * share : from ? from[w] : to ? to[w] : INFINITY;
        }
    }
    const double slows = exp(-sqrt(W_FALLS_BY / fmax(middle_of(high, n), 0.3)) * k->w.frame);    /* by so much less the frame beside counts */
    for (int w = 0; w < W_WAYS; w++) {
        double sum = reach[0][w] / (1 - slows);
        for (int i = 0; i < n; i++) { sum = i ? sum * slows + reach[i][w] : sum; g[i].leans[w] = sum; }
        sum = reach[n - 1][w] / (1 - slows);
        for (int i = n - 1; i >= 0; i--) { sum = i < n - 1 ? sum * slows + reach[i][w] : sum; g[i].leans[w] = (g[i].leans[w] + sum - reach[i][w]) * (1 - slows) / (1 + slows); }
    }
    free(reach);
    free(high);
    free(carried);
}

/* ---- What she holds ---- */

static void tie(struct known *k, int i, int bone, struct vec at, int other, int other_bone, double firm)    /* a place in the room, as it is now on both bones, so that it stays on both */
{
    const int me = i / k->w.frames, f = i % k->w.frames, o = other * k->w.frames + f;
    struct w_given *g = &k->given[i];
    const struct w_pose *p = &k->w.poses[i], *op = &k->w.poses[o];
    const struct vec here = turn_vec(w_back(p->round[bone]), minus(at, p->at[bone])), there = turn_vec(w_back(op->round[other_bone]), minus(at, op->at[other_bone]));
    if (g->tie_count == W_TIES || (other != me && k->given[o].tie_count == W_TIES)) return;
    g->ties[g->tie_count++] = (struct w_tie){ bone, other, other_bone, here, there, firm };
    if (other != me) k->given[o].ties[k->given[o].tie_count++] = (struct w_tie){ other_bone, me, bone, there, here, firm };
}

static void take_ties(struct known *k, const struct dance_text *text, int first)
{
    static const double TOGETHER = 0.09, APART = 0.13;       /* m from the middle of one hand to that of the other: hands that are folded or clap stay together, and those further away do not know of each other */
    const int n = k->w.frames;
    for (int r = 0; r < text->reach_count; r++) {
        const struct reach_text *t = &text->reaches[r];
        for (int f = max(t->frames.first - TOUCH_COMES - first, 0); f <= min(t->frames.last + TOUCH_COMES - first, n - 1); f++) {
            const double there = touch_there(t->frames, f + first);
            const int i = t->dancer * n + f, hand = W_ON_SIDE(W_HAND, t->side);
            if (there <= 0 || t->dancer >= k->w.dancers) continue;
            bool is_held = false;                            /* the other one's line may say the same */
            for (int t2 = 0; t2 < k->given[i].tie_count; t2++) is_held |= k->given[i].ties[t2].bone == hand && k->given[i].ties[t2].other_her != t->dancer;
            if (is_held) continue;
            const struct vec palm = w_on(&k->w.poses[i], hand, figure_palm(&k->figures[t->dancer], t->side));
            if (t->what == REACHES_HAND) tie(k, i, hand, palm, t->other, W_ON_SIDE(W_HAND, t->other_side), there);
            else tie(k, i, hand, palm, t->dancer, t->what == REACHES_CHEEK ? W_HEAD : W_HIPS, there);
        }
    }
    static const double AS_FIRM = 0.6, APART_FROM_IT = 0.05;    /* each of three places, together firmer than two dancers' hands; and m from the middle: with three, neither hand can turn in the other, and fingers stay between fingers */
    for (int i = 0; i < k->w.dancers * n; i++) {
        const struct w_figure *f = &k->figures[i / n];
        const struct w_pose *p = &k->w.poses[i];
        const struct vec left = times(plus(p->at[W_HAND], w_on(p, W_HAND, f->points[W_POINTS - 2].at)), 0.5), right = times(plus(p->at[W_ON_SIDE(W_HAND, RIGHT)], w_on(p, W_ON_SIDE(W_HAND, RIGHT), f->points[W_POINTS - 1].at)), 0.5);
        const double firm = 1 - eased((long_is(minus(left, right)) - TOGETHER) / (APART - TOGETHER));
        for (int way = 0; way < 3 && firm > 0; way++) tie(k, i, W_HAND, plus(times(plus(left, right), 0.5), (struct vec){ way == 0 ? APART_FROM_IT : 0, way == 1 ? APART_FROM_IT : 0, way == 2 ? APART_FROM_IT : 0 }), i / n, W_ON_SIDE(W_HAND, RIGHT), firm * AS_FIRM);
    }
}

/* ---- Where she jerks ---- */

/* What is put right there has to come and go as suddenly as the fault does, so it need not be even. */
static void take_gives(struct known *k, int her)
{
    static const double OF_IT = 0.3;                         /* so much of a jerk counts as uneven */
    enum { AROUND = 3 };                                     /* frames */
    const int n = k->w.frames;
    struct w_given *g = &k->given[her * n];
    double *jerks = room_for(n, sizeof *jerks);
    for (int f = 1; f + 1 < n; f++) {
        const struct w_pose *p = &k->w.poses[her * n + f];
        for (int s = 0; s < W_POINTS; s++) jerks[f] = fmax(jerks[f], long_is(minus(plus(p[-1].points[s], p[1].points[s]), times(p->points[s], 2))) - k->figures[her].most_changed[s]);
        const struct vec flies = minus(plus(p[-1].middle, p[1].middle), times(p->middle, 2));
        if (g[f].falls > 0) jerks[f] = fmax(jerks[f], hypot(flies.x, flies.z) - PULLED.flies);
    }
    for (int f = 0; f < n; f++) {
        double most = 0;
        for (int i = max(f - AROUND, 0); i <= min(f + AROUND, n - 1); i++) most = fmax(most, jerks[i]);
        const double even = HIPS_EVEN / (HIPS_EVEN + OF_IT * most);
        g[f].gives = even * even;
    }
    free(jerks);
}

/* ---- All of it ---- */

/* All that follows from how they go. text: NULL if what they hold, and where they look, is known already. */
static void take_all(struct known *k, const struct dance_text *text, int first)
{
    const int all = w_all(&k->w), n = k->w.frames;
    int i, room = 0;
    double *is = room_for((size_t)all * NUMBERS, sizeof *is);
    k->w.is = is;
    k->w.poses = room_for(all, sizeof *k->w.poses);
#pragma omp parallel for schedule(static)
    for (i = 0; i < all; i++) {
        struct w_given *g = &k->given[i];
        w_take_pose(&k->w, i);
        if (text) g->looks = minus(w_on(&k->w.poses[i], W_HEAD, k->figures[i / n].nose.at), k->w.poses[i].at[W_HEAD]);
        g->is_free = false;
        g->falls = g->floats = g->lift[LEFT] = g->lift[RIGHT] = 0;
        g->kept_count = 0;
    }
    k->w.stand_count = 0;
    free(k->stands);
    k->stands = NULL;
    for (int her = 0; her < k->w.dancers; her++) {
        take_air(k, her);
        take_feet(k, her, k->built[her], &room);
        take_leans(k, her);
        take_gives(k, her);
    }
    if (text) take_ties(k, text, first);
    for (int her = 0; her < k->w.dancers; her++) passes_take(k, her);
    k->w.stands = k->stands;
    k->w.is = NULL;                                          /* whoever works on it has room of its own */
    free(is);
    free(k->w.poses);
    k->w.poses = NULL;
}

void known_take(const struct dancing *dancers, int dancer_count, int frames, const struct dance_text *text, int first, struct known *k)
{
    const size_t all = (size_t)dancer_count * frames;
    int i;
    *k = (struct known){ .given = room_for(all, sizeof *k->given), .figures = room_for(dancer_count, sizeof *k->figures) };
    k->w = (struct weighed){ .dancers = dancer_count, .frames = frames, .frame = 1.0 / FRAMES_A_SECOND, .limits = PULLED, .firm = FIRM, .figures = k->figures, .given = k->given };
    for (int w = 0; w < W_WAYS; w++) k->w.ways[w] = (struct vec){ cos(2 * HALF_ROUND * w / W_WAYS), 0, sin(2 * HALF_ROUND * w / W_WAYS) };
    for (int her = 0; her < dancer_count; her++) {
        const struct skeleton *s = &dancers[her].body->s;
        if (dancers[her].figure) k->figures[her] = *dancers[her].figure;
        else figure_take(dancers[her].body, dancers[her].other, dancers[her].accepted, &k->figures[her]);
        for (int side = 0; side < SIDES; side++) k->built[her][side] = s->at[s->is[on_side(TOE, side)]].y;
    }
#pragma omp parallel
    {
        struct posed p = { 0 };
        int of = -1;
#pragma omp for schedule(static)
        for (i = 0; i < dancer_count * frames; i++) {
            const int her = i / frames;
            if (her != of) { if (of >= 0) posed_end(&p); posed_begin(&p, &dancers[her].body->s); of = her; }
            posed_take(&p, dancers[her].moves, i % frames);
            figure_seen(dancers[her].body, &k->figures[her], &p, dancers[her].mark, k->given[i].place, k->given[i].turn);
        }
        if (of >= 0) posed_end(&p);
    }
    take_all(k, text, first);
}

void known_again(struct known *k, const double *is)
{
    for (int i = 0; i < w_all(&k->w); i++) {
        const double *u = is + (size_t)i * NUMBERS;
        struct w_given *g = &k->given[i];
        g->place[W_HIPS] = plus(g->place[W_HIPS], w_vec(u));
        for (int b = 0; b < WEIGHED_BONES; b++) g->turn[b] = w_unit(w_both(w_turn_of(w_vec(u + 3 + 3 * b)), g->turn[b]));
    }
    take_all(k, NULL, 0);
}

void known_leave(struct known *k)
{
    free(k->given);
    free(k->figures);
    free(k->stands);
    *k = (struct known){ 0 };
}
