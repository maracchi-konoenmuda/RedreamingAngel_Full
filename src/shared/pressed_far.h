/* pressed_far.h: how far each may go at the end of a step, so that nothing ends in anything and no cell turns inside out; and arms go back for which no room was made.
 * In:     where flesh and arms are for sure, where they would go, and the pairs that are near (pressed_at.h)
 * Out:    the share of its way that each may go
 * Test:   tests/4_press/test_apart.c
 *
 * These are stages of pressed_steps.h too. What a single pair does stands in pressed_near.h. */
#pragma once
#include "pressed_steps.h"

#define CELL_KEEP_SMALL 0.999f                               /* a cell that is below CELL_KEEP already, as her bones pressed it together, keeps what it has, but for rounding */

BOTH_WAYS void flesh_pair_back(const struct flesh_at *f, int i)
{
    const struct near_pair *p = &f->pairs[i];
    struct vecf first[4], last[4];
    const struct pair_heights h = flesh_heights(f, p, first, last);
    float between = 0, all = 0;                              /* of the two spots where they were nearest */
    if (!p->pushes) return;
    for (int k = 0; k < 4; k++) { between += k < p->skins ? -p->weight[k] * h.last[k] : p->weight[k] * h.last[k]; if (k >= p->skins) all += p->weight[k] * p->weight[k]; }
    const float back = least_float(NEAR_BACK, most_float(h.arm_first - h.skin_first, 0)) - between;
    if (back <= 0) return;
    for (int k = p->skins; k < 4; k++) {
        const float own = back * p->weight[k] / all;
        int64_t *to = f->arm_back + BACK_SUMS * p->id[k];
        if (own <= 0) continue;
        add_to(to, own * own * p->way.x, WHOLE_OF_BACK_SQUARE); add_to(to + 1, own * own * p->way.y, WHOLE_OF_BACK_SQUARE); add_to(to + 2, own * own * p->way.z, WHOLE_OF_BACK_SQUARE);
        add_to(to + 3, own, WHOLE_OF_BACK);
    }
}
BOTH_WAYS void flesh_arm_goes_back(const struct flesh_at *f, int i)
{
    int64_t *sum = f->arm_back + BACK_SUMS * i;
    if (sum[3] > 0) f->arm_now[i] = clipped(f->arm_at[i], vecf_plus(f->arm_now[i], vecf_by(vecf_is((float)sum[0], (float)sum[1], (float)sum[2]), WHOLE_OF_BACK / WHOLE_OF_BACK_SQUARE / (float)sum[3])), f->arm_far[i]);
    for (int k = 0; k < BACK_SUMS; k++) sum[k] = 0;
}
BOTH_WAYS void flesh_pair_cuts(const struct flesh_at *f, int i, int how)
{
    const struct near_pair *p = &f->pairs[i];
    struct vecf first[4], last[4];
    struct pair_limits to;
    if (how == CUT_STANDING && !f->bits[BIT_UNSETTLED]) return;
    const struct pair_heights h = flesh_heights(f, p, first, last);
    if (!pair_is_cut(&h, how == CUT_STANDING, &to) || (how != CUT_STANDING && pair_stays_apart(p, first, last, pair_keeps(&h)))) return;
    if (how == CUT_LOOK) { most_to(&f->bits[BIT_UNSETTLED], 1); return; }
    for (int k = 0; k < 4 && how == CUT_STAY; k++) least_to(k < p->skins ? &f->node_share[p->id[k]] : &f->arm_share[p->id[k]], 0);
    for (int k = 0; k < 4 && how != CUT_STAY; k++) {
        if (k < p->skins && h.last[k] > to.flesh) least_to(&f->node_share[p->id[k]], share_until(h.first[k], h.last[k], to.flesh));
        if (k >= p->skins && h.last[k] < to.arm) least_to(&f->arm_share[p->id[k]], share_until(h.first[k], h.last[k], to.arm));
    }
}
/* A cell may not turn inside out. Its corners do not come to lie in one plane as long as each goes less than half the way between any corner and the side before it, or any two edges that do not meet. */
BOTH_WAYS void flesh_cell_cuts(const struct flesh_at *f, int i, int how)
{
    const struct cell_shape *s = &f->shape[i];
    const int *c = f->cell_nodes + 4 * i;
    if (s->volume <= 0 || (how == CUT_STANDING && !f->bits[BIT_UNSETTLED])) return;
    const struct vecf x = f->at[c[0]], y = f->at[c[1]], z = f->at[c[2]], w = f->at[c[3]];
    const float first = six_volumes(x, y, z, w) * f->hand;
    if (how != CUT_STANDING) {
        const float last = six_volumes(f->now[c[0]], f->now[c[1]], f->now[c[2]], f->now[c[3]]) * f->hand;
        if (last >= least_float(CELL_KEEP * 6 * s->volume, CELL_KEEP_SMALL * first)) return;
        if (how == CUT_LOOK) { most_to(&f->bits[BIT_UNSETTLED], 1); return; }
        for (int k = 0; k < 4; k++) least_to(&f->node_share[c[k]], how == CUT_STAY ? 0 : 0.5f);
        return;
    }
    const struct vecf a = vecf_less(y, x), b = vecf_less(z, x), d = vecf_less(w, x), ab = vecf_less(z, y), bd = vecf_less(w, z), da = vecf_less(w, y);
    float widest = vecf_long(vecf_across(a, b));
    widest = most_float(widest, vecf_long(vecf_across(a, d))); widest = most_float(widest, vecf_long(vecf_across(b, d))); widest = most_float(widest, vecf_long(vecf_across(ab, da)));
    widest = most_float(widest, vecf_long(vecf_across(a, bd))); widest = most_float(widest, vecf_long(vecf_across(b, da))); widest = most_float(widest, vecf_long(vecf_across(d, ab)));
    const float spare = first - CELL_KEEP * 6 * s->volume;    /* and all four together take no more than most of what it has above the least: each a fifth, and it gets as much smaller as that times one of these areas */
    const float most = widest > 0 && spare > 0 ? least_float(NEAR_HALF * first, 0.2f * spare) / widest : 0;
    for (int k = 0; k < 4; k++) {
        const float goes = vecf_long(vecf_less(f->now[c[k]], f->at[c[k]]));
        if (goes > most) least_to(&f->node_share[c[k]], most / goes);
    }
}
BOTH_WAYS void cut_short(struct vecf at, struct vecf *now, uint32_t *share)
{
    const float by = float_of(*share);
    if (by < 1) *now = by > 0 ? vecf_towards(at, *now, by) : at;
    *share = bits_of(1);
}
BOTH_WAYS struct vecf gone(struct vecf now, struct vecf to) { return vecf_long(vecf_less(to, now)) < FLESH_THERE ? to : now; }
