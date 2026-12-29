/* soft_behind.h: looks at each drawn triangle of a soft chest whether an arm shows through it, and has the columns that carry it go further, or tells how deep the arm is.
 * In:     where all is in a frame, and how far the columns go (soft_at.h)
 * Out:    how far these columns have to go; or how deep an arm is still in her, and which of its triangles
 * Test:   tests/shared/test_soft_chest.c
 *
 * Read by C and by CUDA. There is a column each centimetre, but some of her drawn triangles are 3 cm wide, and such a one goes straight across a dent, and through what lies in it. */
#pragma once
#include "soft_deep.h"

#define SOFT_GAP 0.0005f                                     /* m; so far before what is drawn an arm is to lie */
#define SOFT_SEES 0.015f                                     /* m; what lies further behind what is drawn is somewhere else and does not go through it: that the columns tell */
#define SOFT_STEEP 0.2f                                      /* cosine; a triangle that is seen more from its edge than that along the columns is not helped by letting these down */
#define SOFT_SETTLED 1e-5f                                   /* m; so much more, or rounding would leave an arm just before the gap */
#define SOFT_HARDLY 1e-6f                                    /* of 1; a spot whose columns move it by less than the root of that cannot be helped */
#define SOFT_BEYOND 0.05f                                    /* m; so far behind her ribs an arm is still told: in front, and at her sides, that is within her trunk */
enum { SOFT_ACROSS = 4, SOFT_CARRY = 3 * SOFT_ACROSS };      /* columns round a drawn point, and round a triangle */

/* A drawn triangle in a frame: its corners, which way the columns there go, and by which share each of the columns moves its corner. */
struct soft_hers { struct vecf is[3], out; int columns[SOFT_CARRY]; float by[SOFT_CARRY]; };
BOTH_WAYS struct soft_hers soft_hers_is(const struct soft_at *s, int f, int triangle)
{
    const struct vecf *at = soft_points_of(s, f) + s->drawn_first, *up = s->up + soft_row(s, f);
    const float *goes = s->goes + soft_row_of_all(s, f);
    struct soft_hers h;
    h.out = vecf_is(0, 0, 0);
    for (int m = 0; m < 3; m++) {
        const int point = s->drawn[triangle].of[m];
        const struct pressed_point *p = &s->lies[point];
        const int cell = (int)p->cell, column = cell % s->columns;
        const float layer = p->share * (cell / s->columns + p->on[2]) / (s->size.deep - 1);    /* 0 on her ribs, 1 outside */
        struct vecf out = vecf_is(0, 0, 0);
        h.is[m] = at[point];
        for (int k = 0; k < SOFT_ACROSS; k++) {
            const int q = SOFT_ACROSS * m + k, n = column + (k & 1) + (k >> 1) * s->size.wide;
            const float share = (k & 1 ? p->on[0] : 1 - p->on[0]) * (k >> 1 ? p->on[1] : 1 - p->on[1]);
            h.columns[q] = n;
            h.by[q] = 0;
            if (!(p->share > 0)) continue;
            h.by[q] = layer * share;
            out = vecf_plus(out, vecf_by(up[n], share));
            h.is[m] = vecf_less(h.is[m], vecf_by(up[n], share * layer * goes[n]));
        }
        h.out = vecf_plus(h.out, vecf_unit(out));
    }
    h.out = vecf_unit(h.out);
    return h;
}

/* A place as a triangle sees it: how much it is over each corner, seen along the way out, and how far over it, in m along that. All of these change evenly from place to place. */
struct soft_seen { float on[3], over; };
/* What of an arm's triangle is over hers, or under it: cut off along her three sides, one after another, which gives one corner more each at the most. Gives back how many corners that has. */
BOTH_WAYS int soft_cut(struct soft_seen *all)
{
    struct soft_seen was[6];
    int count = 3;
    for (int side = 0; side < 3 && count; side++) {
        const int before = count;
        for (int m = 0; m < before; m++) was[m] = all[m];
        count = 0;
        for (int m = 0; m < before; m++) {
            const struct soft_seen *a = &was[m], *b = &was[(m + 1) % before];
            if (a->on[side] >= 0) all[count++] = *a;
            if ((a->on[side] >= 0) == (b->on[side] >= 0)) continue;
            const float by = a->on[side] / (a->on[side] - b->on[side]);
            struct soft_seen *c = &all[count++];
            for (int j = 0; j < 3; j++) c->on[j] = a->on[j] + by * (b->on[j] - a->on[j]);
            c->over = a->over + by * (b->over - a->over);
        }
    }
    return count;
}
struct soft_spot { struct soft_seen at; int triangle; };     /* triangle: of an arm, or -1 */
struct soft_flat { struct vecf u, v, across; float area, faces; };    /* of a triangle of hers: two edges, what is square to both; and how much of it is seen along the columns, and by which cosine */
BOTH_WAYS void soft_look_at(const struct soft_hers *h, const struct soft_flat *t, const struct vecf *arm, int triangle, struct soft_spot *worst)
{
    struct soft_seen all[6];
    float least = SOFT_NOWHERE;
    for (int m = 0; m < 3; m++) {
        const struct vecf way = vecf_less(arm[m], h->is[0]);
        all[m].on[1] = vecf_inner(vecf_across(way, t->v), h->out) / t->area;
        all[m].on[2] = vecf_inner(vecf_across(t->u, way), h->out) / t->area;
        all[m].on[0] = 1 - all[m].on[1] - all[m].on[2];
        all[m].over = vecf_inner(way, t->across) / t->area;
        least = least_float(least, all[m].over);
    }
    if (least * t->faces > SOFT_GAP || least >= worst->at.over) return;
    const int count = soft_cut(all);
    for (int m = 0; m < count; m++) {
        if (all[m].over * t->faces > SOFT_GAP || all[m].over * t->faces < -SOFT_SEES || all[m].over >= worst->at.over) continue;
        worst->at = all[m];
        worst->triangle = triangle;
    }
}
/* tells: only says how deep the arm is; otherwise the columns get to know. */
BOTH_WAYS void soft_behind(const struct soft_at *s, int f, int triangle, bool tells)
{
    if (!s->near_count[f]) return;
    const struct soft_hers h = soft_hers_is(s, f, triangle);
    struct soft_flat t;
    t.u = vecf_less(h.is[1], h.is[0]);
    t.v = vecf_less(h.is[2], h.is[0]);
    t.across = vecf_across(t.u, t.v);
    t.area = vecf_inner(t.across, h.out);
    const float size = vecf_long(t.across);
    if (size < SOFT_NO_WIDTH) return;
    t.faces = fabsf(t.area) / size;
    if (t.faces < SOFT_STEEP) return;
    const struct vecf *arm = soft_points_of(s, f) + s->arm_first;
    const struct soft_box box = soft_box_wider(soft_box_round(h.is[0], h.is[1], h.is[2]), SOFT_SEES);
    const size_t runs = (size_t)f * soft_runs(s);
    struct soft_spot worst;
    worst.at.over = SOFT_NOWHERE;
    worst.triangle = -1;
    for (int g = 0; g < s->near_count[f]; g++) {
        if (soft_apart(&s->near_box[runs + g], &box)) continue;
        const int run = s->near_which[runs + g];
        for (int k = run * SOFT_RUN; k < soft_run_end(s, run); k++) {
            const struct vecf corners[3] = { arm[s->arms[k].of[0]], arm[s->arms[k].of[1]], arm[s->arms[k].of[2]] };
            const struct soft_box round = soft_box_round(corners[0], corners[1], corners[2]);
            if (!soft_apart(&round, &box)) soft_look_at(&h, &t, corners, k, &worst);
        }
    }
    if (worst.triangle < 0) return;
    if (tells) { if (worst.at.over < 0) soft_tell(s, f, -worst.at.over * t.faces, worst.triangle); return; }
    const float lacks = SOFT_GAP / t.faces - worst.at.over + SOFT_SETTLED;
    float by[SOFT_CARRY], all = 0;
    for (int q = 0; q < SOFT_CARRY; q++) { by[q] = h.by[q] * worst.at.on[q / SOFT_ACROSS]; all += by[q] * by[q]; }
    if (all < SOFT_HARDLY || lacks <= 0) return;
    for (int q = 0; q < SOFT_CARRY; q++) {                   /* each goes by how much it counts for that spot: together the least that does it */
        const size_t of_all = soft_row_of_all(s, f) + h.columns[q];
        if (by[q] > 0) soft_raise(&s->need[soft_row(s, f) + h.columns[q]], least_float(s->goes[of_all] + lacks * by[q] / all, most_float(s->most[of_all], 0)));
    }
}
/* An arm that lies further behind what is drawn than soft_behind sees, as she can give way no further, or as it is behind her ribs. */
BOTH_WAYS void soft_far_behind(const struct soft_at *s, int f, int n)
{
    const size_t of_all = soft_row_of_all(s, f) + n;
    if (s->most[of_all] <= 0) return;
    const struct soft_met met = soft_deepest(s, f, n, SOFT_BEYOND);
    if (met.triangle >= 0 && met.deep - s->goes[of_all] > SOFT_SEES) soft_tell(s, f, met.deep - s->goes[of_all], met.triangle);
}
