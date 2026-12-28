/* weighed_pose.h: how a dancer stands in a frame once her numbers are what they are, and how that goes on if they go on.
 * In:     her figure, how she was, and her numbers
 * Out:    her bones and the middle of her weight in the room; how fast each goes and turns; and, the other way round, what forces on them come to for her numbers
 * Test:   tests/2_weigh/test_weigh.c
 *
 * Read by C and by CUDA. */
#pragma once
#include "weighed.h"

BOTH_WAYS struct vec w_vec(const double *k) { return vec_is(k[0], k[1], k[2]); }
BOTH_WAYS void w_to(double *k, struct vec v) { k[0] = v.x; k[1] = v.y; k[2] = v.z; }
BOTH_WAYS struct vec w_zero(void) { return vec_is(0, 0, 0); }

BOTH_WAYS struct quat w_quat(double x, double y, double z, double w) { struct quat q; q.x = x; q.y = y; q.z = z; q.w = w; return q; }
BOTH_WAYS struct quat w_back(struct quat q) { return w_quat(-q.x, -q.y, -q.z, q.w); }
BOTH_WAYS struct quat w_both(struct quat a, struct quat b)   /* first b, then a */
{
    return w_quat(a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
                  a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}
BOTH_WAYS struct quat w_unit(struct quat q)
{
    double by = 1 / sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return w_quat(q.x * by, q.y * by, q.z * by, q.w * by);
}

/* The turn that three numbers stand for; how it goes on if they do, as a spin in the room of the bone before it; and what a force that turns there comes to for the numbers. */
BOTH_WAYS struct quat w_turn_of(struct vec u) { return w_unit(w_quat(u.x / 2, u.y / 2, u.z / 2, 1)); }
BOTH_WAYS struct vec w_spin(struct vec u, struct vec goes)
{
    struct vec g = times(u, 0.5);
    return times(plus(goes, across(g, goes)), 1 / (1 + inner(g, g)));
}
BOTH_WAYS struct vec w_spin_back(struct vec u, struct vec turns)
{
    struct vec g = times(u, 0.5);
    return times(minus(turns, across(g, turns)), 1 / (1 + inner(g, g)));
}

BOTH_WAYS struct vec w_on(const struct w_pose *p, int bone, struct vec at) { return plus(p->at[bone], turn_vec(p->round[bone], at)); }

/* Where she is in a frame. */
/* Where a place on a shoe is: her skin goes along with both bones, by their shares. */
BOTH_WAYS struct vec w_edge_is(const struct w_figure *fig, const struct w_pose *p, int k)
{
    const struct w_edge *e = &fig->edges[k];
    const int side = 2 * k / W_EDGES;
    return plus(times(w_on(p, W_ON_SIDE(W_FOOT, side), e->on_foot), 1 - e->toes), times(w_on(p, W_ON_SIDE(W_TOE, side), e->on_toes), e->toes));
}

BOTH_WAYS void w_take_pose(const struct weighed *w, int i)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const struct w_given *g = &w->given[i];
    const double *is = w->is + (long long)i * NUMBERS;
    struct w_pose *p = &w->poses[i];
    for (int b = 0; b < WEIGHED_BONES; b++) {
        int on = fig->parent[b];
        p->above[b] = b ? p->round[on] : w_quat(0, 0, 0, 1);
        p->at[b] = b ? plus(p->at[on], turn_vec(p->above[b], g->place[b])) : plus(g->place[b], w_vec(is));
        p->round[b] = w_unit(w_both(p->above[b], w_both(w_turn_of(w_vec(is + 3 + 3 * b)), g->turn[b])));
        p->held[b] = times(w_on(p, b, fig->middle[b]), fig->weight[b]);
    }
    for (int b = WEIGHED_BONES - 1; b > 0; b--) p->held[fig->parent[b]] = plus(p->held[fig->parent[b]], p->held[b]);
    p->middle = p->held[W_HIPS];
    for (int k = 0; k < W_POINTS; k++) p->points[k] = w_on(p, fig->points[k].bone, fig->points[k].at);
}

/* How fast a place goes that a bone carries. */
BOTH_WAYS struct vec w_goes_at(const struct w_pose *p, const struct w_goes *v, int bone, struct vec at) { return plus(v->goes[bone], across(v->spins[bone], minus(at, p->at[bone]))); }

/* How all of her goes if her numbers go along so. */
BOTH_WAYS void w_take_goes(const struct weighed *w, int i, const double *all)
{
    const struct w_figure *fig = &w->figures[i / w->frames];
    const double *is = w->is + (long long)i * NUMBERS, *go = all + (long long)i * NUMBERS;
    const struct w_pose *p = &w->poses[i];
    struct w_goes *v = &w->goes[i];
    v->middle = w_vec(go);
    for (int b = 0; b < WEIGHED_BONES; b++) {
        int on = fig->parent[b];
        struct vec own = turn_vec(p->above[b], w_spin(w_vec(is + 3 + 3 * b), w_vec(go + 3 + 3 * b)));
        v->goes[b] = b ? w_goes_at(p, v, on, p->at[b]) : w_vec(go);
        v->spins[b] = b ? plus(v->spins[on], own) : own;
        v->middle = plus(v->middle, across(own, minus(p->held[b], times(p->at[b], fig->below[b]))));
    }
    for (int k = 0; k < W_POINTS; k++) v->points[k] = w_goes_at(p, v, fig->points[k].bone, p->points[k]);
}
