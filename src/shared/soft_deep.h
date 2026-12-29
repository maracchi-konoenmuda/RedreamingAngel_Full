/* soft_deep.h: where the columns of a soft chest and the arms are in a frame, and how deep each column has to go so that no arm is in it.
 * In:     the bones of that frame (soft_at.h)
 * Out:    the places; how far each column may go; how far it has to
 * Test:   tests/shared/test_soft_chest.c
 *
 * Read by C and by CUDA. f: a frame, counted from the first of its part. No frame asks for another one: so all can be worked out at once, and it does not matter how an arm came there. */
#pragma once
#include "soft_at.h"

#define SOFT_GAP_AHEAD 0.0015f                               /* m; so much further than the arm a column goes: what is drawn goes straight from column to column */
#define SOFT_NO_WIDTH 1e-12f                                 /* m3, or m2: a triangle that is seen from its edge, or is no more than a line, meets nothing */
#define SOFT_NOWHERE 9.0f                                    /* m; further than anything of her is from her spine */

/* ---- Places ---- */

BOTH_WAYS void soft_place(const struct soft_at *s, int f, int p)
{
    const struct seen_by *seen = s->seen + (size_t)(s->first + f) * s->bones;
    float sum[3];
    sum[0] = sum[1] = sum[2] = 0;
    for (int k = s->pulls_from[p]; k < s->pulls_from[p + 1]; k++) {
        const struct pull *q = &s->all_pulls[k];
        const struct seen_by *m = &seen[q->bone];
        for (int r = 0; r < 3; r++) sum[r] += m->row[r][0] * q->at[0] + m->row[r][1] * q->at[1] + m->row[r][2] * q->at[2] + m->row[r][3] * q->share;
    }
    soft_points_of(s, f)[p] = vecf_is(sum[0], sum[1], sum[2]);
}
BOTH_WAYS void soft_column(const struct soft_at *s, int f, int n)
{
    const struct vecf *at = soft_points_of(s, f), way = vecf_less(at[n + s->columns], at[n]);
    const size_t i = soft_row(s, f) + n;
    const float thick = vecf_long(way);
    s->thick[i] = thick;
    s->up[i] = vecf_unit(way);
    s->most[soft_row_of_all(s, f) + n] = least_float(thick * (1 - FLESH_LEAVES), s->soft[n] * FLESH_WAY);
}

/* ---- What of the arms is near ---- */

BOTH_WAYS struct vecf vecf_least(struct vecf a, struct vecf b) { return vecf_is(least_float(a.x, b.x), least_float(a.y, b.y), least_float(a.z, b.z)); }
BOTH_WAYS struct vecf vecf_most(struct vecf a, struct vecf b) { return vecf_is(most_float(a.x, b.x), most_float(a.y, b.y), most_float(a.z, b.z)); }
BOTH_WAYS struct soft_box soft_no_box(void) { struct soft_box b; b.low = vecf_is(SOFT_NOWHERE, SOFT_NOWHERE, SOFT_NOWHERE); b.high = vecf_by(b.low, -1); return b; }
BOTH_WAYS struct soft_box soft_box_and(struct soft_box b, struct vecf at) { b.low = vecf_least(b.low, at); b.high = vecf_most(b.high, at); return b; }
BOTH_WAYS struct soft_box soft_box_both(struct soft_box a, struct soft_box b) { a.low = vecf_least(a.low, b.low); a.high = vecf_most(a.high, b.high); return a; }
BOTH_WAYS struct soft_box soft_box_round(struct vecf a, struct vecf b, struct vecf c) { struct soft_box r; r.low = vecf_least(a, vecf_least(b, c)); r.high = vecf_most(a, vecf_most(b, c)); return r; }
BOTH_WAYS struct soft_box soft_box_wider(struct soft_box b, float by) { const struct vecf way = vecf_is(by, by, by); b.low = vecf_less(b.low, way); b.high = vecf_plus(b.high, way); return b; }
BOTH_WAYS bool soft_apart(const struct soft_box *a, const struct soft_box *b)
{
    return a->low.x > b->high.x || a->high.x < b->low.x || a->low.y > b->high.y || a->high.y < b->low.y || a->low.z > b->high.z || a->high.z < b->low.z;
}

BOTH_WAYS bool soft_node_counts(const struct soft_at *s, int node) { return s->soft[node % s->columns] > 0; }    /* node: on her ribs, or an outermost one */
BOTH_WAYS int soft_run_end(const struct soft_at *s, int run) { const int end = (run + 1) * SOFT_RUN; return end < s->arm_triangles ? end : s->arm_triangles; }
BOTH_WAYS struct soft_box soft_run_box(const struct soft_at *s, int f, int run)
{
    const struct vecf *arm = soft_points_of(s, f) + s->arm_first;
    struct soft_box b = soft_no_box();
    for (int k = run * SOFT_RUN; k < soft_run_end(s, run); k++) for (int m = 0; m < 3; m++) b = soft_box_and(b, arm[s->arms[k].of[m]]);
    return b;
}
BOTH_WAYS void soft_keep_run(const struct soft_at *s, int f, int nth, int run, struct soft_box box)
{
    const size_t i = (size_t)f * soft_runs(s) + nth;
    s->near_which[i] = run;
    s->near_box[i] = box;
}

/* ---- How deep ---- */

/* m from a place to where a way of length 1 meets a triangle; below 0 if it does not. */
BOTH_WAYS float soft_meets(struct vecf from, struct vecf way, struct vecf a, struct vecf b, struct vecf c)
{
    const struct vecf u = vecf_less(b, a), v = vecf_less(c, a), p = vecf_across(way, v);
    const float size = vecf_inner(u, p);
    if (fabsf(size) < SOFT_NO_WIDTH) return -1;
    const struct vecf off = vecf_less(from, a);
    const float x = vecf_inner(off, p) / size;
    if (x < 0 || x > 1) return -1;
    const struct vecf q = vecf_across(off, u);
    const float y = vecf_inner(way, q) / size;
    return y < 0 || x + y > 1 ? -1 : vecf_inner(v, q) / size;
}
struct soft_met { float deep; int triangle; };               /* m below the outermost node; -1: none */
/* The deepest spot in a column where it goes through the skin of an arm, up to so far beyond her ribs. */
BOTH_WAYS struct soft_met soft_deepest(const struct soft_at *s, int f, int n, float beyond)
{
    const struct vecf *at = soft_points_of(s, f), *arm = at + s->arm_first;
    const size_t i = soft_row(s, f) + n, runs = (size_t)f * soft_runs(s);
    const struct vecf top = at[n + s->columns], down = vecf_by(s->up[i], -1), ribs = beyond > 0 ? vecf_plus(at[n], vecf_by(down, beyond)) : at[n];
    const struct soft_box column = soft_box_round(top, ribs, ribs);
    struct soft_met most;
    most.deep = 0;
    most.triangle = -1;
    for (int g = 0; g < s->near_count[f]; g++) {
        if (soft_apart(&s->near_box[runs + g], &column)) continue;
        const int run = s->near_which[runs + g];
        for (int k = run * SOFT_RUN; k < soft_run_end(s, run); k++) {
            const struct vecf a = arm[s->arms[k].of[0]], b = arm[s->arms[k].of[1]], c = arm[s->arms[k].of[2]];
            const struct soft_box box = soft_box_round(a, b, c);
            if (soft_apart(&box, &column)) continue;
            const float deep = soft_meets(top, down, a, b, c);
            if (deep < 0 || deep > s->thick[i] + beyond || (most.triangle >= 0 && deep <= most.deep)) continue;
            most.deep = deep;
            most.triangle = k;
        }
    }
    return most;
}
BOTH_WAYS void soft_needs(const struct soft_at *s, int f, int n)
{
    const float may = s->most[soft_row_of_all(s, f) + n];
    s->need[soft_row(s, f) + n] = 0;
    if (may <= 0) return;
    const struct soft_met met = soft_deepest(s, f, n, 0);
    if (met.triangle >= 0) s->need[soft_row(s, f) + n] = least_float(met.deep + SOFT_GAP_AHEAD, may);
}
