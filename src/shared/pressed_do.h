/* pressed_do.h: which of an arm's triangles press, what is told of a frame, and the table of all stages of pressed_steps.h.
 * In:     flesh and arms (pressed_at.h), a stage, and which thing of it
 * Out:    that thing, one stage further
 * Test:   tests/4_press/test_flesh.c */
#pragma once
#include "pressed_steps.h"

/* ---- Which of the arms' triangles press ---- */

BOTH_WAYS void flesh_behind(const struct flesh_at *f, int i)
{
    const struct vecf in = vecf_less(f->rest[i], f->rest[i + f->columns]);
    f->at[f->nodes + i] = vecf_plus(f->rest[i], vecf_by(in, BEHIND_RIBS / most_float(vecf_long(in), NEAR_NOTHING)));
}
BOTH_WAYS bool is_in_flesh(const struct flesh_at *f, struct vecf place)
{
    float round = 0;
    for (int t = 0; t < f->hulls; t++) { const int *c = f->hull + 3 * t; round += seen_round(place, f->at[c[0]], f->at[c[1]], f->at[c[2]]); }
    return fabsf(round) >= 0.5f;
}
/* Whether a point of an arm that does not press is in her, and how deep; or whether one that is held back would be, where it has to be. */
enum { INSIDE_ASIDE, INSIDE_ALL, INSIDE_HELD_BACK };
BOTH_WAYS void flesh_inside(const struct flesh_at *f, int i, int which)
{
    const struct vecf place = which == INSIDE_HELD_BACK ? f->arm_aim[i] : f->arm_at[i];
    float nearest = NOTHING_NEAR;
    f->inside[i] = 0;
    if (f->point_presses[i] && which == INSIDE_ASIDE) return;
    if (!is_in_flesh(f, place)) return;
    f->inside[i] = 1;
    if (which == INSIDE_HELD_BACK) return;
    for (int t = 0; t < f->skin_triangles; t++) {
        const int *c = f->skin_triangle + 3 * t;
        float w[3];
        vecf_on_triangle(place, f->at[c[0]], f->at[c[1]], f->at[c[2]], w);
        nearest = least_float(nearest, vecf_long(vecf_less(place, vecf_of_three(f->at[c[0]], f->at[c[1]], f->at[c[2]], w))));
    }
    most_to(&f->bits[BIT_DEEP], nearest);
}
BOTH_WAYS bool triangles_are_clear(const struct vecf *a, const struct vecf *b)    /* neither goes through the other, and they are apart */
{
    float w[3], on_a, on_b;
    for (int k = 0; k < 3; k++) {
        vecf_on_triangle(a[k], b[0], b[1], b[2], w);
        if (vecf_long(vecf_less(a[k], vecf_of_three(b[0], b[1], b[2], w))) < ARM_CLEAR) return false;
        vecf_on_triangle(b[k], a[0], a[1], a[2], w);
        if (vecf_long(vecf_less(b[k], vecf_of_three(a[0], a[1], a[2], w))) < ARM_CLEAR) return false;
        if (edge_goes_through(a[k], a[(k + 1) % 3], b[0], b[1], b[2]) || edge_goes_through(b[k], b[(k + 1) % 3], a[0], a[1], a[2])) return false;
        for (int l = 0; l < 3; l++) {
            vecfs_on_edges(a[k], a[(k + 1) % 3], b[l], b[(l + 1) % 3], &on_a, &on_b);
            if (vecf_long(vecf_less(vecf_towards(a[k], a[(k + 1) % 3], on_a), vecf_towards(b[l], b[(l + 1) % 3], on_b))) < ARM_CLEAR) return false;
        }
    }
    return true;
}
/* Whether a triangle of an arm is all outside, given that none of its corners is in her. */
BOTH_WAYS bool is_clear(const struct flesh_at *f, const struct vecf *arm)
{
    struct near_box box = box_of_one(arm[0]);
    box_takes(&box, arm[1]);
    box_takes(&box, arm[2]);
    for (int q = 0; q < f->patches; q++) {
        if (between_boxes(&box, &f->patch_box[q]) >= ARM_CLEAR) continue;
        for (int k = f->patch_triangles[q]; k < f->patch_triangles[q + 1]; k++) {
            const int *s = f->skin_triangle + 3 * k;
            const struct vecf skin[3] = { f->at[s[0]], f->at[s[1]], f->at[s[2]] };
            struct near_box other = box_of_one(skin[0]);
            box_takes(&other, skin[1]);
            box_takes(&other, skin[2]);
            if (between_boxes(&box, &other) < ARM_CLEAR && !triangles_are_clear(arm, skin)) return false;
        }
    }
    return true;
}
/* A triangle that is held back presses no longer if it is too far behind, or if there is room for it where it has to be: it may only hang on a fold of her skin. What is free then goes there, and may press again at once. */
BOTH_WAYS void flesh_let_go(const struct flesh_at *f, int t)
{
    const int *c = f->arm_triangle + 3 * t;
    const struct vecf aim[3] = { f->arm_aim[c[0]], f->arm_aim[c[1]], f->arm_aim[c[2]] };
    float behind = 0;
    if (!f->presses[t]) return;
    for (int k = 0; k < 3; k++) behind = most_float(behind, vecf_long(vecf_less(f->arm_at[c[k]], aim[k])));
    if (behind > ARM_LETS_GO || (behind > 0 && !f->inside[c[0]] && !f->inside[c[1]] && !f->inside[c[2]] && is_clear(f, aim))) f->presses[t] = 0;
}
BOTH_WAYS void flesh_clear(const struct flesh_at *f, int t)
{
    const int *c = f->arm_triangle + 3 * t;
    const struct vecf arm[3] = { f->arm_at[c[0]], f->arm_at[c[1]], f->arm_at[c[2]] };
    if (f->presses[t] || f->inside[c[0]] || f->inside[c[1]] || f->inside[c[2]]) return;
    if (is_clear(f, arm)) f->presses[t] = 1;
    else most_to(&f->bits[BIT_DEEP], ARM_CLEAR);
}
BOTH_WAYS void flesh_mark(const struct flesh_at *f, int t)
{
    if (!f->presses[t]) { count_one(&f->bits[BIT_ASIDE]); return; }
    for (int k = 0; k < 3; k++) { most_to(&f->point_presses[f->arm_triangle[3 * t + k]], 1); most_to(&f->edge_presses[f->triangle_edges[3 * t + k]], 1); }
}

/* ---- What is told of it ---- */

BOTH_WAYS void flesh_touched(const struct flesh_at *f, int n)
{
    int64_t *sum = f->pulls + PULL_SUMS * n;
    const bool touched = sum[3] || sum[4] || sum[5];
    for (int k = 0; k < PULL_SUMS; k++) sum[k] = 0;
    most_to(&f->bits[BIT_FURTHEST], vecf_long(vecf_less(f->at[n], f->rest[n])));
    if (!touched) return;
    if (n / f->columns == f->deep - 1) count_one(&f->bits[BIT_TOUCHING]);
    if (f->soft[n] > 0) add_to(&f->wholes[WHOLE_PUSHES], vecf_long(flesh_pulls(f, n).pull), WHOLE_OF_PULL);    /* as much as the arm pushes it, or it would go on */
}
BOTH_WAYS void flesh_measure_cell(const struct flesh_at *f, int i)
{
    const int *c = f->cell_nodes + 4 * i;
    const float rest = f->shape[i].volume, is = six_volumes(f->at[c[0]], f->at[c[1]], f->at[c[2]], f->at[c[3]]) * f->hand / 6;
    if (rest <= 0) return;
    least_to(&f->bits[BIT_SMALLEST], most_float(is / rest, 0));
    if (f->soft[c[0]] <= 0 && f->soft[c[1]] <= 0 && f->soft[c[2]] <= 0 && f->soft[c[3]] <= 0) return;
    add_to(&f->wholes[WHOLE_VOLUME], is, WHOLE_OF_VOLUME);
    add_to(&f->wholes[WHOLE_VOLUME_AT_REST], rest, WHOLE_OF_VOLUME);
}
BOTH_WAYS void flesh_no_count(const struct flesh_at *f)
{
    f->bits[BIT_LEFT] = f->bits[BIT_DEEP] = f->bits[BIT_FURTHEST] = f->bits[BIT_STUCK] = 0;
    f->bits[BIT_ASIDE] = f->bits[BIT_TOUCHING] = 0;
    f->bits[BIT_SMALLEST] = bits_of(NOTHING_NEAR);
    for (int k = 0; k < FLESH_WHOLES; k++) f->wholes[k] = 0;
}

/* ---- All stages ---- */

BOTH_WAYS void flesh_do_one(const struct flesh_at *f, int stage, int which, float by, int i)
{
    switch (stage) {
    case F_WAS: f->rest_was[i] = f->rest_to[i]; break;
    case F_ARM_WAS: f->arm_was[i] = f->arm_to[i]; break;
    case F_SET: flesh_set(f, i); break;
    case F_ARM_SET:
        f->arm_was[i] = f->arm_aim[i] = f->arm_at[i] = f->arm_now[i] = f->arm_to[i];
        f->arm_share[i] = bits_of(1);
        for (int k = 0; k < BACK_SUMS; k++) f->arm_back[BACK_SUMS * i + k] = 0;
        break;
    case F_AIM: case F_AIM_AGAIN: flesh_aim(f, stage, i, by); break;
    case F_ARM_AIM: flesh_arm_aim(f, i, by); break;
    case F_SHAPES: { const int *c = f->cell_nodes + 4 * i; f->shape[i] = cell_shape_of(f->rest[c[0]], f->rest[c[1]], f->rest[c[2]], f->rest[c[3]], f->hand); break; }
    case F_PATCHES: flesh_patch(f, i); break;
    case F_NO_PAIRS: f->bits[BIT_PAIRS] = 0; break;
    case F_ARM_TRIANGLES: flesh_arm_triangle(f, i); break;
    case F_ARM_POINTS: flesh_arm_point(f, i); break;
    case F_ARM_EDGES: flesh_arm_edge(f, i); break;
    case F_FAR: for (int k = 0; k < 3; k++) least_to(&f->node_far[f->skin_triangle[3 * i + k]], float_of(f->patch_far[f->triangle_patch[i]])); break;
    case F_ARM_CLIP: f->arm_now[i] = clipped(f->arm_at[i], f->arm_now[i], f->arm_far[i]); break;
    case F_PAIR_PUSHES: flesh_pair_pushes(f, i, which); break;
    case F_MOST: f->bits[BIT_MOST] = bits_of(by); break;
    case F_NODES: flesh_node(f, f->by_colour[f->colour_from[which] + i], by); break;
    case F_CLIP: f->now[i] = clipped(f->at[i], f->now[i], f->node_far[i]); break;
    case F_PAIR_BACK: flesh_pair_back(f, i); break;
    case F_ARM_BACK: flesh_arm_goes_back(f, i); break;
    case F_PAIR_CUTS: flesh_pair_cuts(f, i, which); break;
    case F_CELL_CUTS: flesh_cell_cuts(f, i, which); break;
    case F_NODE_CUT: cut_short(f->at[i], &f->now[i], &f->node_share[i]); break;
    case F_ARM_CUT: cut_short(f->arm_at[i], &f->arm_now[i], &f->arm_share[i]); break;
    case F_NOT_LOOKED: f->bits[BIT_UNSETTLED] = 0; break;
    case F_GO: f->at[i] = f->now[i] = f->soft[i] > 0 ? f->now[i] : gone(f->now[i], f->rest[i]); break;
    case F_ARM_GO: f->arm_at[i] = f->arm_now[i] = gone(f->arm_now[i], f->arm_aim[i]); break;
    case F_BEHIND: flesh_behind(f, i); break;
    case F_INSIDE: flesh_inside(f, i, which); break;
    case F_CLEAR: flesh_clear(f, i); break;
    case F_LET_GO: flesh_let_go(f, i); break;
    case F_ARM_FREE: if (!f->point_presses[i]) f->arm_at[i] = f->arm_now[i] = f->arm_aim[i]; break;
    case F_MARK_NONE: f->point_presses[i] = 0; break;
    case F_MARK_NO_EDGE: f->edge_presses[i] = 0; break;
    case F_MARK: flesh_mark(f, i); break;
    case F_NO_COUNT: flesh_no_count(f); break;
    case F_LEFT: if (f->point_presses[i]) most_to(&f->bits[BIT_LEFT], vecf_long(vecf_less(f->arm_at[i], f->arm_aim[i]))); break;
    case F_STUCK: if (f->soft[i] <= 0) most_to(&f->bits[BIT_STUCK], vecf_long(vecf_less(f->at[i], f->rest[i]))); break;
    case F_TOUCHED: flesh_touched(f, i); break;
    case F_MEASURE_CELLS: flesh_measure_cell(f, i); break;
    case F_GOES: f->goes[i] = vecf_less(f->at[i], f->rest[i]); break;
    }
}
