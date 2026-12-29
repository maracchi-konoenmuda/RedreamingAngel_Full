/* weighed_solve.h: by which step in all numbers of all frames at once the pulls on the dancers become as weak as they can be, worked out piece by piece.
 * In:     the pulls, and where everybody is
 * Out:    the step. Each piece is one stage of the work; the pieces of a stage do not wait for one another, so that the card can do all of them at the same time
 * Test:   tests/2_weigh/test_weigh.c
 *
 * A pull is taken to grow evenly with the numbers for one step. Then the best step solves as many equations as there are numbers, a million and more. They are never written
 * down: w_take_goes says how all of her goes if her numbers do, and w_take_back, the other way round, what forces on her come to for the numbers. That is enough for the method of
 * conjugate gradients. It needs the fewer rounds the better one guesses beforehand: each number by itself, over many frames at once, is solved exactly, as in a row of
 * frames only neighbours have to do with each other. So what is mended in one frame reaches the frames around it in one step, and not frame by frame.
 *
 * What is within its limit does not pull, and so a step knows nothing of it, and may go far beyond. Whoever finds that all got worse by a step takes the next one more carefully.
 *
 * Read by C and by CUDA. */
#pragma once
#include "weighed_pulls.h"

enum w_stage {
    W_POSES, W_PULLS, W_SPOTS, W_KEEP, W_TRY,                /* where all are; what pulls; where feet stand; the numbers are kept; and tried a step further */
    W_BACK_OF_PULLS, W_BEGIN,                                /* what the pulls come to for each number, and the step begins at 0 */
    W_NEARS, W_BANDS, W_GUESS,                               /* the guess: what has to do with what, solved for each number, and used */
    W_ALONG, W_GOES, W_PULLED, W_BACK_OF_STEP, W_STEPPED,    /* one round of the method */
    W_LEFTS, W_SOME, W_ALL_IS, W_ALL_LEFT, W_ALL_PUSHED,              /* sums, of W_SUMS frames each and then of all, and what follows from them */
    W_STAGES
};

/* ---- By how much each pull grows if the numbers go so ---- */

BOTH_WAYS void w_take_pulled(const struct weighed *w, int i)
{
    const struct w_pulls *u = &w->pulls[i];
    struct w_goes *v = &w->goes[i];
    const int f = w_frame(w, i);
    const bool before = w_is_there(w, i, -1), next = w_is_there(w, i, 1);
    for (int k = 0; k < u->push_count; k++) {
        const struct w_push *p = &u->pushes[k];
        struct vec goes = w_goes_at(&w->poses[i], v, p->bone, p->at);
        if (p->other_her >= 0) { const int o = p->other_her * w->frames + f; goes = minus(goes, w_goes_at(&w->poses[o], &w->goes[o], p->other_bone, p->there)); }
        v->pushes[k] = inner(goes, p->way) * p->firm;
    }
    for (int k = 0; k < W_POINTS; k++) for (int fast = 0; fast < 2; fast++) {
        const struct w_pull *p = fast ? &u->fast[k] : &u->changed[k];
        double sum = 0;
        if (p->firm != 0) {
            sum = p->now * inner(v->points[k], p->way);
            if (before) sum += p->before * inner(w->goes[i - 1].points[k], p->way);
            if (next) sum += p->next * inner(w->goes[i + 1].points[k], p->way);
        }
        if (fast) v->fast[k] = sum * p->firm; else v->changed[k] = sum * p->firm;
    }
    for (int k = 0; k < W_WHOLE; k++) {
        const struct w_whole *p = &u->whole[k];
        double sum = 0;
        if (p->firm != 0) {
            sum = inner(v->middle, p->now);
            if (before) sum += inner(w->goes[i - 1].middle, p->before);
            if (next) sum += inner(w->goes[i + 1].middle, p->next);
        }
        v->whole[k] = sum * p->firm;
    }
}

/* ---- What forces come to for the numbers ---- */

BOTH_WAYS void w_force(const struct w_pose *p, struct vec *forces, struct vec *turns, int bone, struct vec at, struct vec force)
{
    forces[bone] = plus(forces[bone], force);
    turns[bone] = plus(turns[bone], across(minus(at, p->at[bone]), force));
}

/* of_step: what comes back of a step that goes along all; otherwise what the pulls themselves come to, as far as she is now (all is then w->is).
 * careful: so many times as firmly as the numbers themselves, and one more, a step stays small and even; 0 of the pulls themselves. */
BOTH_WAYS void w_take_back(const struct weighed *w, int i, const double *all, bool of_step, double careful)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const struct w_pulls *u = &w->pulls[i];
    const struct w_goes *v = &w->goes[i];
    const struct w_pose *p = &w->poses[i];
    const double *is = w->is + (long long)i * NUMBERS, *of = all + (long long)i * NUMBERS;
    double *to = w->pushed + (long long)i * NUMBERS;
    const int me = i / w->frames;
    struct vec forces[WEIGHED_BONES], turns[WEIGHED_BONES], on_all = w_zero();
    if (!w->given[i].is_free) {
        for (int n = 0; n < NUMBERS; n++) to[n] = 0;
        return;
    }
    for (int b = 0; b < WEIGHED_BONES; b++) forces[b] = turns[b] = w_zero();
    for (int k = 0; k < u->push_count; k++) {
        const struct w_push *q = &u->pushes[k];
        const struct vec force = times(q->way, (of_step ? v->pushes[k] : q->off) * q->firm);
        w_force(p, forces, turns, q->bone, q->at, force);
        if (q->other_her == me) w_force(p, forces, turns, q->other_bone, q->there, times(force, -1));
    }
    for (int by = -1; by <= 1; by++) {                       /* the pulls that are seen from the frame before, from this one and from the next */
        if (!w_is_there(w, i, by)) continue;
        const struct w_pulls *un = &w->pulls[i + by];
        const struct w_goes *vn = &w->goes[i + by];
        for (int k = 0; k < W_POINTS; k++) {
            const struct w_pull *c = &un->changed[k], *q = &un->fast[k];
            if (c->firm != 0) w_force(p, forces, turns, fig->points[k].bone, p->points[k], times(c->way, (of_step ? vn->changed[k] : c->off) * c->firm * (by < 0 ? c->next : by ? c->before : c->now)));
            if (q->firm != 0) w_force(p, forces, turns, fig->points[k].bone, p->points[k], times(q->way, (of_step ? vn->fast[k] : q->off) * q->firm * (by < 0 ? q->next : by ? q->before : q->now)));
        }
        for (int k = 0; k < W_WHOLE; k++) {
            const struct w_whole *q = &un->whole[k];
            if (q->firm != 0) on_all = plus(on_all, times(by < 0 ? q->next : by ? q->before : q->now, (of_step ? vn->whole[k] : q->off) * q->firm));
        }
    }
    for (int b = WEIGHED_BONES - 1; b > 0; b--) {            /* from hands and feet up to the hips */
        const int on = fig->parent[b];
        forces[on] = plus(forces[on], forces[b]);
        turns[on] = plus(turns[on], plus(turns[b], across(minus(p->at[b], p->at[on]), forces[b])));
    }
    w_to(to, plus(forces[W_HIPS], on_all));
    for (int b = 0; b < WEIGHED_BONES; b++) {
        const struct vec now = w_vec(is + 3 + 3 * b);
        struct vec turn = turn_vec(w_back(p->above[b]), plus(turns[b], across(minus(p->held[b], times(p->at[b], fig->below[b])), on_all)));
        const double *k = u->bent[b];
        if (of_step) {
            const struct vec s = w_spin(now, w_vec(of + 3 + 3 * b));
            turn = plus(turn, vec_is(k[0] * s.x + k[1] * s.y + k[2] * s.z, k[1] * s.x + k[3] * s.y + k[4] * s.z, k[2] * s.x + k[4] * s.y + k[5] * s.z));
        } else turn = plus(turn, w_vec(u->bends[b]));
        w_to(to + 3 + 3 * b, w_spin_back(now, turn));
    }
    for (int n = 0; n < NUMBERS; n++) {
        double even = -2 * w->given[i].gives * w_uneven(w, all, i, n);
        if (w_is_there(w, i, -1)) even += w->given[i - 1].gives * w_uneven(w, all, i - 1, n);
        if (w_is_there(w, i, 1)) even += w->given[i + 1].gives * w_uneven(w, all, i + 1, n);
        to[n] += (1 + careful) * (fig->stays[n] * fig->stays[n] * of[n] + fig->evens[n] * fig->evens[n] * even);
    }
}

/* ---- The guess ---- */

BOTH_WAYS bool w_carries(const struct w_figure *fig, int bone, int other)    /* whether the other hangs on it, or is it */
{
    while (other > bone) other = fig->parent[other];
    return other == bone;
}
BOTH_WAYS struct vec w_axis(const struct weighed *w, int i, int b, int k)    /* how the bone spins in the room if one number of its turn grows */
{
    return turn_vec(w->poses[i].above[b], w_spin(w_vec(w->is + (long long)i * NUMBERS + 3 + 3 * b), vec_is(k == 0, k == 1, k == 2)));
}
BOTH_WAYS void w_add_near(double *both, double before, double now, double next)
{
    both[0] += before * before; both[1] += before * now; both[2] += before * next;
    both[3] += now * now; both[4] += now * next; both[5] += next * next;
}

BOTH_WAYS void w_near_in_time(const struct weighed *w, int i, const struct w_figure *fig, int bone, int point, const struct w_pull *q, struct w_near *to)
{
    if (q->firm == 0) return;
    const double by[3] = { q->before * q->firm, q->now * q->firm, q->next * q->firm };
    for (int k = 0; k < 3; k++) { const double along = k == 0 ? q->way.x : k == 1 ? q->way.y : q->way.z; w_add_near(to->of[k], along * by[0], along * by[1], along * by[2]); }
    for (int b = bone; ; b = fig->parent[b]) {
        for (int k = 0; k < 3; k++) {
            double grows[3] = { 0, 0, 0 };
            for (int t = 0; t < 3; t++) if (by[t] != 0) grows[t] = by[t] * inner(q->way, across(w_axis(w, i + t - 1, b, k), minus(w->poses[i + t - 1].points[point], w->poses[i + t - 1].at[b])));
            w_add_near(to->of[3 + 3 * b + k], grows[0], grows[1], grows[2]);
        }
        if (!b) return;
    }
}

BOTH_WAYS void w_take_near(const struct weighed *w, int i, double careful)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const struct w_pulls *u = &w->pulls[i];
    const struct w_pose *p = &w->poses[i];
    const int me = i / w->frames;
    struct w_near *to = &w->nears[i];
    const bool in_middle = w_is_there(w, i, -1) && w_is_there(w, i, 1);
    for (int n = 0; n < NUMBERS; n++) {
        const double even = in_middle ? (1 + careful) * fig->evens[n] * fig->evens[n] * w->given[i].gives : 0;
        to->of[n][0] = even; to->of[n][1] = -2 * even; to->of[n][2] = even;
        to->of[n][3] = 4 * even + (1 + careful) * fig->stays[n] * fig->stays[n]; to->of[n][4] = -2 * even; to->of[n][5] = even;
    }
    for (int k = 0; k < u->push_count; k++) {
        const struct w_push *q = &u->pushes[k];
        const bool both = q->other_her == me;
        if (!both) { to->of[0][3] += q->way.x * q->way.x * q->firm * q->firm; to->of[1][3] += q->way.y * q->way.y * q->firm * q->firm; to->of[2][3] += q->way.z * q->way.z * q->firm * q->firm; }
        for (int b = 0; b < WEIGHED_BONES; b++) {
            const bool one = w_carries(fig, b, q->bone), other = both && w_carries(fig, b, q->other_bone);
            if (!one && !other) continue;
            const struct vec arm = one && other ? minus(q->at, q->there) : one ? minus(q->at, p->at[b]) : minus(p->at[b], q->there);
            for (int n = 0; n < 3; n++) { const double grows = q->firm * inner(q->way, across(w_axis(w, i, b, n), arm)); to->of[3 + 3 * b + n][3] += grows * grows; }
        }
    }
    for (int k = 0; k < W_POINTS; k++) {
        w_near_in_time(w, i, fig, fig->points[k].bone, k, &u->changed[k], to);
        w_near_in_time(w, i, fig, fig->points[k].bone, k, &u->fast[k], to);
    }
    for (int k = 0; k < W_WHOLE; k++) {
        const struct w_whole *q = &u->whole[k];
        if (q->firm == 0) continue;
        const struct vec by[3] = { times(q->before, q->firm), times(q->now, q->firm), times(q->next, q->firm) };
        w_add_near(to->of[0], by[0].x, by[1].x, by[2].x);
        w_add_near(to->of[1], by[0].y, by[1].y, by[2].y);
        w_add_near(to->of[2], by[0].z, by[1].z, by[2].z);
        for (int b = 0; b < WEIGHED_BONES; b++) for (int n = 0; n < 3; n++) {
            double grows[3] = { 0, 0, 0 };
            for (int t = 0; t < 3; t++) if (w_is_there(w, i, t - 1)) {
                const struct w_pose *pt = &w->poses[i + t - 1];
                grows[t] = inner(by[t], across(w_axis(w, i + t - 1, b, n), minus(pt->held[b], times(pt->at[b], fig->below[b]))));
            }
            w_add_near(to->of[3 + 3 * b + n], grows[0], grows[1], grows[2]);
        }
    }
    for (int b = 1; b < WEIGHED_BONES; b++) for (int n = 0; n < 3; n++) {
        const double *k = u->bent[b];
        const struct vec s = w_spin(w_vec(w->is + (long long)i * NUMBERS + 3 + 3 * b), vec_is(n == 0, n == 1, n == 2));
        to->of[3 + 3 * b + n][3] += k[0] * s.x * s.x + k[3] * s.y * s.y + k[5] * s.z * s.z + 2 * (k[1] * s.x * s.y + k[2] * s.x * s.z + k[4] * s.y * s.z);
    }
}

/* One number of one dancer over a stretch of frames: what has to do with what is a band of three beside each other, and solved once from the first frame to the last.
 * What is wrong in a frame reaches some ten frames around it, and each frame is well inside of one of its two stretches. So both together guess about as well as one over all frames would,
 * and none has to wait for more than its own stretch, which is what the card needs. */
struct w_stretch { int number, from, first, after, slot; };  /* from: which is the dancer's first frame of all; slot: which of the two of a frame */
BOTH_WAYS int w_stretches(const struct weighed *w) { return (w->frames + W_HALF - 1) / W_HALF + 1; }    /* of one dancer: the first and the last are only halves */
BOTH_WAYS struct w_stretch w_stretch_of(const struct weighed *w, int piece)
{
    const int which = piece / NUMBERS, here = which % w_stretches(w);
    struct w_stretch s;
    s.number = piece % NUMBERS;
    s.from = which / w_stretches(w) * w->frames;
    s.first = here ? (here - 1) * W_HALF : 0;
    s.after = (here + 1) * W_HALF < w->frames ? (here + 1) * W_HALF : w->frames;
    s.slot = here % 2;
    return s;
}
BOTH_WAYS void w_take_band(const struct weighed *w, int piece)
{
    const struct w_stretch s = w_stretch_of(w, piece);
    const int n = s.number;
    double one = 0, two = 0, before = 0, before_that = 0, one_before = 0;    /* what this frame has to do with the one before and the one before that; and these two solved */
    for (int f = s.first; f < s.after; f++) {
        const int i = s.from + f;
        const bool here = w->given[i].is_free, b1 = f > s.first && w->given[i - (f > s.first)].is_free, b2 = f > s.first + 1 && w->given[i - (f > s.first + 1 ? 2 : 0)].is_free;
        double now = 1;
        one = two = 0;
        if (here) {
            now = w->nears[i].of[n][3];
            if (f > 0) now += w->nears[i - 1].of[n][5];
            if (f + 1 < w->frames) now += w->nears[i + 1].of[n][0];
            if (b1) one = w->nears[i - 1].of[n][4] + w->nears[i].of[n][1];
            if (b2) two = w->nears[i - 1].of[n][2];
        }
        const double by_two = b2 && here ? two / before_that : 0, by_one = b1 && here ? (one - by_two * before_that * one_before) / before : 0;
        const double left = now - by_one * by_one * before - by_two * by_two * before_that, least = now * 1e-12;
        struct w_band *to = &w->bands[2 * i + s.slot];
        to->of[n][0] = left > least ? left : least;
        to->of[n][1] = by_one;
        to->of[n][2] = by_two;
        before_that = before;
        before = to->of[n][0];
        one_before = by_one;
    }
}
BOTH_WAYS void w_take_guess(const struct weighed *w, int piece)
{
    const struct w_stretch s = w_stretch_of(w, piece);
    const int n = s.number;
    double *half = w->halves + (long long)s.from * 2 * NUMBERS + s.slot * NUMBERS + n;
    double before = 0, before_that = 0;
    for (int f = s.first; f < s.after; f++) {
        const double *k = w->bands[2 * (s.from + f) + s.slot].of[n];
        const double is = w->left[(long long)(s.from + f) * NUMBERS + n] - k[1] * before - k[2] * before_that;
        half[(long long)f * 2 * NUMBERS] = is;
        before_that = before;
        before = is;
    }
    double next = 0, after = 0, next_one = 0, next_two = 0, after_two = 0;
    for (int f = s.after - 1; f >= s.first; f--) {
        const double *k = w->bands[2 * (s.from + f) + s.slot].of[n];
        const double is = half[(long long)f * 2 * NUMBERS] / k[0] - next_one * next - after_two * after;
        half[(long long)f * 2 * NUMBERS] = is;
        after = next;
        next = is;
        after_two = next_two;
        next_one = k[1];
        next_two = k[2];
    }
}

/* ---- Every stage ---- */

BOTH_WAYS int w_count_of(const struct weighed *w, int stage)    /* how many pieces it has */
{
    const int all = w->dancers * w->frames;
    return stage == W_SPOTS ? w->stand_count : stage == W_BANDS || stage == W_GUESS ? w->dancers * w_stretches(w) * NUMBERS : stage == W_SOME ? (all + W_SUMS - 1) / W_SUMS : stage > W_SOME ? 1 : all;
}

/* One piece of one stage. by: of W_TRY, how much of the step; of W_POSES, 0 if nobody was looked at yet, and else who may not change is where she was; of W_ALL_LEFT, 0 in the first round; of W_NEARS and W_BACK_OF_STEP, how careful it is. */
BOTH_WAYS void w_do(const struct weighed *w, int stage, int i, double by)
{
    const long long from = (long long)i * NUMBERS;
    double sum = 0;
    switch (stage) {
    case W_POSES: if (by == 0 || w->given[i].is_free) w_take_pose(w, i); break;
    case W_PULLS: w_take_pulls(w, i); break;
    case W_SPOTS: w_take_spot(w, i); break;
    case W_KEEP: for (int n = 0; n < NUMBERS; n++) w->was[from + n] = w->is[from + n]; break;
    case W_TRY: for (int n = 0; n < NUMBERS; n++) w->is[from + n] = w->was[from + n] + by * w->step[from + n]; break;
    case W_BACK_OF_PULLS: w_take_back(w, i, w->is, false, 0); break;
    case W_BEGIN: for (int n = 0; n < NUMBERS; n++) { w->left[from + n] = -w->pushed[from + n]; w->step[from + n] = w->along[from + n] = 0; } break;
    case W_NEARS: w_take_near(w, i, by); break;
    case W_BANDS: w_take_band(w, i); break;
    case W_GUESS: w_take_guess(w, i); break;
    case W_ALONG: for (int n = 0; n < NUMBERS; n++) w->along[from + n] = w->guess[from + n] + w->scalars[W_ON] * w->along[from + n]; break;
    case W_GOES: if (w->given[i].is_free) w_take_goes(w, i, w->along); break;    /* all others stay at 0 */
    case W_PULLED: w_take_pulled(w, i); break;
    case W_BACK_OF_STEP:
        w_take_back(w, i, w->along, true, by);
        for (int n = 0; n < NUMBERS; n++) sum += w->along[from + n] * w->pushed[from + n];
        w->parts[i] = sum;
        break;
    case W_STEPPED:
        for (int n = 0; n < NUMBERS; n++) {
            w->step[from + n] += w->scalars[W_STEP] * w->along[from + n];
            w->left[from + n] -= w->scalars[W_STEP] * w->pushed[from + n];
        }
        break;
    case W_LEFTS:
        for (int n = 0; n < NUMBERS; n++) {
            w->guess[from + n] = w->halves[2 * from + n] + w->halves[2 * from + NUMBERS + n];
            sum += w->left[from + n] * w->guess[from + n];
        }
        w->parts[i] = sum;
        break;
    case W_SOME: {
        const int all = w_all(w), first = i * W_SUMS, after = first + W_SUMS < all ? first + W_SUMS : all;
        for (int k = first; k < after; k++) sum += w->parts[k];
        w->sums[i] = sum;
        break;
    }
    default:
        for (int k = 0; k < w_count_of(w, W_SOME); k++) sum += w->sums[k];
        if (stage == W_ALL_IS) w->scalars[W_IS] = sum;
        if (stage == W_ALL_LEFT) { w->scalars[W_ON] = by != 0 && w->scalars[W_LEFT] > 0 ? sum / w->scalars[W_LEFT] : 0; w->scalars[W_LEFT] = sum; }
        if (stage == W_ALL_PUSHED) { w->scalars[W_PUSHED] = sum; w->scalars[W_STEP] = sum > 0 ? w->scalars[W_LEFT] / sum : 0; }
    }
}
