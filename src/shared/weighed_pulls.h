/* weighed_pulls.h: what is wrong with how a dancer goes in a frame, and how that pulls at her.
 * In:     where she and the others are in this frame, and where she is in the one before and the one behind it
 * Out:    what pushes and pulls her; by how much she is beyond each limit; and what all of that comes to as one number, which is to become as small as can be
 * Test:   tests/2_weigh/test_weigh.c
 *
 * Nothing pulls as long as its limit holds. Beyond that a pull is the stronger the further it is beyond, as a spring is. Each frame works out its own pulls, one after another in
 * a fixed order, so that C and the card add them up alike. Read by C and by CUDA. */
#pragma once
#include "weighed_pose.h"

#define W_NEAR_HER 2.4                       /* m from hips to hips; from further away nobody reaches another */
#define W_FOLDED 0.025                       /* m; so much deeper wrists and hands may lie in each other and against her chest while they are folded, as fingers then lie between fingers; clear.exe looks at the chest. In the game's clips folded hands go so deep: 0.027 beyond the usual between hands in Gal_Special_Loop, 0.022 to 0.025 of a forearm in the body in MC_Stand_Photo and Gal_Think_End */

BOTH_WAYS void w_push(struct w_pulls *u, int bone, struct vec at, int other_her, int other_bone, struct vec there, struct vec way, double wrong, double firm, double counts)
{
    if (u->push_count == MOST_PUSHES) return;
    struct w_push *p = &u->pushes[u->push_count++];
    p->bone = bone; p->at = at; p->other_her = other_her; p->other_bone = other_bone; p->there = there; p->way = way;
    p->off = wrong * firm; p->firm = firm; p->counts = counts;
}
BOTH_WAYS double w_beyond(double is, double may) { return is > may ? is - may : is < -may ? is + may : 0; }
BOTH_WAYS void w_wrong(struct w_pulls *u, int fault, double by) { if (by > u->wrong[fault]) u->wrong[fault] = by; }

/* How much of a push between two of them is hers to count, so that it counts once: the half of it, or all if the other one stays as she is; and none if she does herself. */
BOTH_WAYS double w_share(const struct weighed *w, int i, int other_her)
{
    if (!w->given[i].is_free) return 0;
    return other_her != i / w->frames && w->given[other_her * w->frames + w_frame(w, i)].is_free ? 0.5 : 1;
}

/* ---- Feet ---- */

BOTH_WAYS void w_feet(const struct weighed *w, int i, struct w_pulls *u)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const struct w_given *g = &w->given[i];
    const struct w_pose *p = &w->poses[i];
    int lowest = 0;
    struct vec low = vec_is(0, 1e9, 0);
    for (int side = 0; side < W_SIDES; side++) {
        const int foot = W_ON_SIDE(W_FOOT, side), toe = W_ON_SIDE(W_TOE, side), stand = g->stand[side];
        if (stand >= 0) {
            const struct vec ball = p->at[toe], spot = plus(g->ball[side], w->spots[stand]), off = minus(ball, spot);
            const struct vec heel = p->at[foot], heel_off = minus(heel, plus(spot, g->heel[side]));
            const double aside = sqrt(off.x * off.x + off.z * off.z);
            for (int k = 0; k < 3; k++) {
                const struct vec way = vec_is(k == 0, k == 1, k == 2);
                const double ball_by = w_beyond(inner(off, way), w->limits.slides), heel_by = w_beyond(inner(heel_off, way), w->limits.slides);
                if (ball_by != 0) w_push(u, toe, ball, -1, 0, spot, way, ball_by, w->firm.spot, 1);
                if (heel_by != 0) w_push(u, foot, heel, -1, 0, spot, way, heel_by, w->firm.heel, 1);
            }
            if (aside > w->limits.slides) w_wrong(u, W_SLIDES, aside);
        }
        for (int k = side * W_SOLES / 2; k < (side + 1) * W_SOLES / 2; k++) {
            const struct vec at = w_on(p, fig->soles[k].bone, fig->soles[k].at);
            const double least = g->lift[side] > 0 ? g->lift[side] : -w->limits.in_floor;
            if (at.y < low.y) { low = at; lowest = fig->soles[k].bone; }
            if (at.y < least) w_push(u, fig->soles[k].bone, at, -1, 0, at, vec_is(0, 1, 0), at.y - least, w->firm.floor, 1);
            if (at.y < -w->limits.in_floor) w_wrong(u, W_IN_FLOOR, -at.y);
        }
        for (int k = side * W_EDGES / 2; k < (side + 1) * W_EDGES / 2; k++) {
            const struct vec at = w_edge_is(fig, p, k);
            if (at.y < -w->limits.in_floor) { w_push(u, fig->edges[k].toes > 0.5 ? toe : foot, at, -1, 0, at, vec_is(0, 1, 0), at.y + w->limits.in_floor, w->firm.floor, 1); w_wrong(u, W_IN_FLOOR, -at.y); }
        }
    }
    if (g->floats > 0 && low.y > w->limits.floats) { w_push(u, lowest, low, -1, 0, low, vec_is(0, 1, 0), low.y - w->limits.floats, w->firm.floor, 1); w_wrong(u, W_FLOATS, low.y); }
}

/* ---- What is held, and where she looks ---- */

BOTH_WAYS void w_held(const struct weighed *w, int i, struct w_pulls *u)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const struct w_given *g = &w->given[i];
    const struct w_pose *p = &w->poses[i];
    const int me = i / w->frames;
    for (int t = 0; t < g->tie_count; t++) {
        const struct w_tie *tie = &g->ties[t];
        const struct vec at = w_on(p, tie->bone, tie->at), there = w_on(&w->poses[tie->other_her * w->frames + w_frame(w, i)], tie->other_bone, tie->there), off = minus(at, there);
        for (int k = 0; k < 3; k++) {
            const struct vec way = vec_is(k == 0, k == 1, k == 2);
            if (inner(off, way) != 0) w_push(u, tie->bone, at, tie->other_her, tie->other_bone, there, way, inner(off, way), w->firm.tie * tie->firm, w_share(w, i, tie->other_her));
        }
    }
    const struct vec nose = w_on(p, W_HEAD, fig->nose.at), off = minus(minus(nose, p->at[W_HEAD]), g->looks);
    for (int k = 0; k < 3; k++) {
        const struct vec way = vec_is(k == 0, k == 1, k == 2);
        if (inner(off, way) != 0) w_push(u, W_HEAD, nose, me, W_HEAD, p->at[W_HEAD], way, inner(off, way), w->firm.looks, 1);
    }
}

/* ---- One thing in another ---- */

BOTH_WAYS double w_within(double share) { return fmin(fmax(share, 0.0), 1.0); }

/* Where two straight pieces come nearest to each other: from a to b, and from c to d. */
BOTH_WAYS void w_nearest(struct vec a, struct vec b, struct vec c, struct vec d, struct vec *on_one, struct vec *on_other)
{
    const struct vec one = minus(b, a), other = minus(d, c), start = minus(a, c);
    const double oo = inner(one, one), tt = inner(other, other), ot = inner(one, other), os = inner(one, start), ts = inner(other, start), room = oo * tt - ot * ot;
    double first = room > 1e-12 ? w_within((ot * ts - os * tt) / room) : 0.5;    /* if they go the same way, any place will do */
    const double second = tt > 1e-12 ? w_within((ot * first + ts) / tt) : 0;
    first = oo > 1e-12 ? w_within((ot * second - os) / oo) : 0;
    *on_one = plus_times(a, one, first);
    *on_other = plus_times(c, other, second);
}

/* Pushes a round piece of hers out of another one. kept: NULL, or which way out is; otherwise it is the nearest one. counts: her share of it. */
BOTH_WAYS void w_out_of(const struct weighed *w, const struct w_pose *p, const struct w_round *r, int other_her, const struct w_pose *op, const struct w_round *o, double may, const struct vec *kept, double counts,
                        struct w_pulls *u)
{
    struct vec at, there;
    const struct vec a = w_on(p, r->bone, r->from), b = w_on(p, r->bone, r->to), c = w_on(op, o->bone, o->from), d = w_on(op, o->bone, o->to);
    const double thick = r->thick + o->thick - may - w->limits.through;
    const struct vec middles = minus(plus(a, b), plus(c, d));
    const double apart_at_most = long_is(minus(b, a)) / 2 + long_is(minus(d, c)) / 2 + thick;
    if (inner(middles, middles) > 4 * apart_at_most * apart_at_most) return;
    w_nearest(a, b, c, d, &at, &there);
    const struct vec off = minus(at, there);
    const double apart = kept ? inner(off, *kept) : long_is(off);
    if (apart >= thick || (kept && inner(off, off) >= thick * thick)) return;
    w_push(u, r->bone, at, other_her, o->bone, there, kept ? *kept : apart > 1e-6 ? times(off, 1 / apart) : vec_is(0, 1, 0), apart - thick, w->firm.through, counts);
    w_wrong(u, W_THROUGH, thick - apart + w->limits.through);
}

BOTH_WAYS bool w_is_tied(const struct w_given *g, int her, int other_her)
{
    for (int t = 0; t < g->tie_count; t++) if (g->ties[t].other_her == other_her && other_her != her) return true;
    return false;
}
BOTH_WAYS bool w_is_of_arm(int bone) { return bone >= W_CLAVICLE && (bone - W_CLAVICLE) % W_OF_A_SIDE <= W_HAND - W_CLAVICLE; }

BOTH_WAYS void w_through(const struct weighed *w, int i, struct w_pulls *u)
{
    const int me = i / w->frames, f = w_frame(w, i);
    const struct w_figure *fig = &w->figures[me];
    const struct w_given *g = &w->given[i];
    const struct w_pose *p = &w->poses[i];
    bool folded = false;
    for (int t = 0; t < g->tie_count; t++) folded = folded || (g->ties[t].other_her == me && w_is_of_arm(g->ties[t].other_bone));
    for (int k = 0; k < fig->pair_count; k++) {
        const struct w_pair *pair = &fig->pairs[k];
        const double more = folded && (w_is_of_arm(fig->rounds[pair->one].bone) || w_is_of_arm(fig->rounds[pair->other].bone)) ? W_FOLDED : 0;
        const struct vec *kept = 0;
        for (int n = 0; n < g->kept_count; n++) if (g->kept[n].pair == k) kept = &g->kept[n].way;
        w_out_of(w, p, &fig->rounds[pair->one], me, p, &fig->rounds[pair->other], pair->may + more, kept, g->is_free ? 1 : 0, u);
    }
    for (int other = 0; other < w->dancers; other++) {
        const double share = w_share(w, i, other);
        const struct w_pose *op = &w->poses[other * w->frames + f];
        if (other == me || long_is(minus(p->at[W_HIPS], op->at[W_HIPS])) > W_NEAR_HER) continue;
        const struct w_figure *of = &w->figures[other];
        const bool tied = w_is_tied(g, me, other);           /* two who hold hands are to touch there */
        for (int a = 0; a < fig->round_count; a++) for (int b = 0; b < of->round_count; b++) {
            if (tied && w_is_of_arm(fig->rounds[a].bone) && w_is_of_arm(of->rounds[b].bone)) continue;
            w_out_of(w, p, &fig->rounds[a], other, op, &of->rounds[b], 0, 0, share, u);
        }
    }
}

/* ---- Joints at their limit ---- */

BOTH_WAYS void w_bent_none(struct w_pulls *u)
{
    for (int b = 0; b < WEIGHED_BONES; b++) {
        for (int k = 0; k < 6; k++) u->bent[b][k] = 0;
        for (int k = 0; k < 3; k++) u->bends[b][k] = 0;
    }
}
/* The turn as seen from the middle of all that the joint does, and what of a spin there moves its three numbers. */
BOTH_WAYS void w_bent(const struct weighed *w, int i, struct w_pulls *u)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const struct w_given *g = &w->given[i];
    const double *is = w->is + (long long)i * NUMBERS;
    w_bent_none(u);
    for (int b = 1; b < WEIGHED_BONES; b++) {                /* her hips may be turned as they like */
        struct quat q = w_both(w_back(fig->straight[b]), w_both(w_turn_of(w_vec(is + 3 + 3 * b)), g->turn[b]));
        if (q.w < 0) q = w_quat(-q.x, -q.y, -q.z, -q.w);
        const struct vec v = vec_is(q.x, q.y, q.z);
        const double at[3] = { 2 * q.x, 2 * q.y, 2 * q.z }, least[3] = { fig->least[b].x, fig->least[b].y, fig->least[b].z }, most[3] = { fig->most[b].x, fig->most[b].y, fig->most[b].z };
        for (int k = 0; k < 3; k++) {
            const double by = at[k] > most[k] + w->limits.bent ? at[k] - most[k] - w->limits.bent : at[k] < least[k] - w->limits.bent ? at[k] - least[k] + w->limits.bent : 0;
            if (by == 0) continue;
            const struct vec e = vec_is(k == 0, k == 1, k == 2), a = times(turn_vec(fig->straight[b], plus(times(e, q.w), across(v, e))), w->firm.bent);
            u->bent[b][0] += a.x * a.x; u->bent[b][1] += a.x * a.y; u->bent[b][2] += a.x * a.z;
            u->bent[b][3] += a.y * a.y; u->bent[b][4] += a.y * a.z; u->bent[b][5] += a.z * a.z;
            u->bends[b][0] += a.x * by * w->firm.bent; u->bends[b][1] += a.y * by * w->firm.bent; u->bends[b][2] += a.z * by * w->firm.bent;
            w->parts[i] += by * by * w->firm.bent * w->firm.bent;
            w_wrong(u, W_BENT, fabs(by) + w->limits.bent);
        }
    }
}

/* ---- How it goes on in time ---- */

#define W_FALLS_BY 9.81                      /* m/s2 */
#define W_IN_AIR 0.35                        /* of what they may on the floor */

BOTH_WAYS void w_pull_none(struct w_pull *l) { l->way = w_zero(); l->before = l->now = l->next = l->off = l->firm = 0; }
BOTH_WAYS void w_whole_none(struct w_whole *l) { l->before = l->now = l->next = w_zero(); l->off = l->firm = 0; }

BOTH_WAYS void w_in_time(const struct weighed *w, int i, struct w_pulls *u, bool counts)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const bool before = w_is_there(w, i, -1), next = w_is_there(w, i, 1);
    for (int k = 0; k < W_POINTS; k++) {
        struct w_pull *c = &u->changed[k], *q = &u->fast[k];
        w_pull_none(c);
        w_pull_none(q);
        if (!next || !counts) continue;
        const struct vec goes = minus(w->poses[i + 1].points[k], w->poses[i].points[k]);
        const double fast = long_is(goes), may = fig->most_fast[k] * w->limits.fast;
        if (fast > may) { q->way = times(goes, 1 / fast); q->now = -1; q->next = 1; q->firm = w->firm.fast; q->off = (fast - may) * q->firm; w_wrong(u, W_TOO_FAST, fast); }
        if (!before) continue;
        struct vec change = minus(goes, minus(w->poses[i].points[k], w->poses[i - 1].points[k]));
        const bool flies = k < W_MIDDLES && w->given[i].falls > 0;    /* nobody can push hips, chest or head aside in the air: they only sway about the middle of her weight, and fall with it */
        if (flies) change.y += w->given[i].falls * w->frame * w->frame;
        const double by = long_is(change), most = fig->most_changed[k] * w->limits.changed * (flies ? W_IN_AIR : 1.0);
        if (by > most) { c->way = times(change, 1 / by); c->before = c->next = 1; c->now = -2; c->firm = w->firm.changed; c->off = (by - most) * c->firm; w_wrong(u, W_LEAPS, by); }
    }
}

/* ---- All of her weight ---- */

BOTH_WAYS void w_change_of_all(struct w_whole *l, struct vec way, double by, double firm)
{
    l->before = l->next = way;
    l->now = times(way, -2);
    l->off = by * firm;
    l->firm = firm;
}

BOTH_WAYS void w_weight(const struct weighed *w, int i, struct w_pulls *u, bool counts)
{
    const struct w_given *g = &w->given[i];
    const struct vec at = w->poses[i].middle;
    for (int k = 0; k < W_WHOLE; k++) w_whole_none(&u->whole[k]);
    if (!counts) return;
    int worst = 0;
    double most = -1e9;
    for (int k = 0; k < W_WAYS; k++) { const double by = inner(at, w->ways[k]) - g->leans[k]; if (by > most) { most = by; worst = k; } }
    if (most > w->limits.falls) {
        u->whole[0].now = w->ways[worst];
        u->whole[0].firm = w->firm.falls;
        u->whole[0].off = (most - w->limits.falls) * w->firm.falls;
        w_wrong(u, W_FALLS, most);
    }
    if (!w_is_there(w, i, -1) || !w_is_there(w, i, 1)) return;
    struct vec change = minus(plus(w->poses[i - 1].middle, w->poses[i + 1].middle), times(at, 2));
    if (g->falls > 0) {
        const double heavy = w->frame * w->frame, as_a_stone = long_is(vec_is(change.x, change.y + W_FALLS_BY * heavy, change.z));    /* a jump that stays too low is told, too */
        change.y += g->falls * heavy;
        const double off[3] = { change.x, change.y, change.z };
        for (int k = 0; k < 3; k++) {
            const double by = w_beyond(off[k], w->limits.flies);
            if (by != 0) w_change_of_all(&u->whole[1 + k], vec_is(k == 0, k == 1, k == 2), by, w->firm.flies);
        }
        if (as_a_stone > w->limits.flies) w_wrong(u, W_FLIES, as_a_stone);
        return;
    }
    change.y = 0;
    const double aside = long_is(change);
    if (aside > w->limits.pushed) { w_change_of_all(&u->whole[1], times(change, 1 / aside), aside - w->limits.pushed, w->firm.flies); w_wrong(u, W_FLIES, aside); }
}

/* ---- All of it ---- */

/* How far a number is from going on evenly: seen from the frame in the middle of three. */
BOTH_WAYS double w_uneven(const struct weighed *w, const double *all, int i, int n)
{
    const double *at = all + (long long)i * NUMBERS + n;
    return w_is_there(w, i, -1) && w_is_there(w, i, 1) ? at[-NUMBERS] - 2 * at[0] + at[NUMBERS] : 0;
}

BOTH_WAYS void w_take_pulls(const struct weighed *w, int i)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const double *is = w->is + (long long)i * NUMBERS;
    struct w_pulls *u = &w->pulls[i];
    u->push_count = 0;
    for (int k = 0; k < W_FAULTS; k++) u->wrong[k] = 0;
    double all = 0;
    w->parts[i] = 0;
    const bool counts = w->sees_all || w->given[i].is_free, beside = counts || (w_is_there(w, i, -1) && w->given[i - 1].is_free) || (w_is_there(w, i, 1) && w->given[i + 1].is_free);
    bool near_by = counts;                                   /* where nobody may change, nothing is worked out */
    for (int her = 0; her < w->dancers; her++) near_by = near_by || w->given[her * w->frames + w_frame(w, i)].is_free;
    if (counts) { w_feet(w, i, u); w_held(w, i, u); }
    if (near_by) w_through(w, i, u);
    if (counts) w_bent(w, i, u); else w_bent_none(u);
    w_in_time(w, i, u, beside);
    w_weight(w, i, u, beside);
    for (int k = 0; k < u->push_count; k++) all += u->pushes[k].counts * u->pushes[k].off * u->pushes[k].off;
    for (int k = 0; k < W_POINTS; k++) all += u->changed[k].off * u->changed[k].off + u->fast[k].off * u->fast[k].off;
    for (int k = 0; k < W_WHOLE; k++) all += u->whole[k].off * u->whole[k].off;
    for (int n = 0; beside && n < NUMBERS; n++) {
        const double off = fig->stays[n] * is[n], uneven = fig->evens[n] * w_uneven(w, w->is, i, n);
        all += off * off + w->given[i].gives * uneven * uneven;
    }
    w->parts[i] += all;
}

/* A spot may move as a whole, to where ball and heel together pull the least; but not if she stays as she is in some of it. */
BOTH_WAYS void w_take_spot(const struct weighed *w, int s)
{
    const struct w_stand *stand = &w->stands[s];
    const double ball = w->firm.spot * w->firm.spot, heel = w->firm.heel * w->firm.heel, all = (ball + heel) * (stand->after - stand->first);
    struct vec sum = w_zero();
    for (int f = stand->first; f < stand->after; f++) {
        const int i = stand->her * w->frames + f;
        if (!w->given[i].is_free) { w->spots[s] = w_zero(); return; }
        const struct vec off = minus(w->poses[i].at[W_ON_SIDE(W_TOE, stand->side)], w->given[i].ball[stand->side]), heel_off = minus(w->poses[i].at[W_ON_SIDE(W_FOOT, stand->side)], plus(w->given[i].ball[stand->side], w->given[i].heel[stand->side]));
        sum = plus(sum, plus(times(off, ball), times(heel_off, heel)));
    }
    w->spots[s] = vec_is(sum.x / all, 0, sum.z / all);
}
