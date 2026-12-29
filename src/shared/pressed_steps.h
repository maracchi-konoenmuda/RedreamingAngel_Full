/* pressed_steps.h: how it is worked out how flesh gives way: one stage after another, and all things of a stage at once.
 * In:     flesh and arms (pressed_at.h), and which stage is next
 * Out:    the same, one stage further
 * Test:   tests/4_press/test_flesh.c
 *
 * In which order the stages come says src/4_press/flesh.c. No thing of a stage reads what another writes, but for what only adds up, or keeps the least or the greatest. */
#pragma once
#include "pressed_at.h"

#define CELL_KEEP FLESH_LEAST                                /* no step presses a cell below that */
#define CELL_KEEP_SMALL 0.999f                               /* and one that is below it already, as her bones pressed it together, keeps what it has, but for rounding */
#define FLESH_OVER 1.5f                                      /* times as far as nothing would pull any more a node goes that no arm touches: so what one learns gets to the others in fewer turns */
#define CELL_USES 0.7f                                       /* of what a cell has above CELL_KEEP one node uses up in a turn at the most: so others get some too */
#define FLESH_THERE 1e-6f                                    /* m; what is that near to where it has to be is there */
#define ARM_CLEAR 0.0002f                                    /* m; an arm's triangle that lay in her presses again once it is all outside, and that far */
#define ARM_LETS_GO 0.05f                                    /* m; an arm that is held back by more than that no longer presses: it is somewhere else, and would drag her skin along */
#define BEHIND_RIBS 0.1f                                     /* m; what lies up to so far behind her ribs is in her */
#define NOTHING_NEAR 1e6f                                    /* m; nothing is further away */

enum flesh_stage {
    F_WAS, F_ARM_WAS,                                        /* this frame becomes the one before */
    F_SET, F_ARM_SET,                                        /* a stretch begins: flesh and arms are where they are asked for, and that is where the flesh is at rest in the frame before too */
    F_AIM, F_AIM_AGAIN, F_ARM_AIM,                           /* the next step: `by` of the way from the frame before to this one; or once more to the same */
    F_SHAPES, F_PATCHES, F_NO_PAIRS, F_ARM_TRIANGLES, F_ARM_POINTS, F_ARM_EDGES, F_FAR, F_ARM_CLIP,    /* the cells at rest; what is near what; and how far each may go then */
    F_MOST,                                                  /* no node goes further in a step than `by`, m, but with her bones */
    F_PAIR_PUSHES, F_NODES,                                  /* which: a colour. One step of all its nodes; by: N s/m by s, how hard it is for a node to go anywhere */
    F_CLIP, F_PAIR_BACK, F_ARM_BACK,                         /* arms go back for which no room was made */
    F_PAIR_CUTS, F_CELL_CUTS, F_NODE_CUT, F_ARM_CUT,         /* which: one of those below */
    F_NOT_LOOKED, F_GO, F_ARM_GO,
    F_BEHIND, F_INSIDE, F_CLEAR, F_LET_GO, F_ARM_FREE, F_MARK_NONE, F_MARK_NO_EDGE, F_MARK,    /* which of the arms' triangles press */
    F_NO_COUNT, F_LEFT, F_STUCK, F_TOUCHED, F_MEASURE_CELLS, F_GOES,
    FLESH_STAGES
};
enum { CUT_AGAIN, CUT_STAY, CUT_LOOK, CUT_STANDING };        /* each goes a share of its way; all corners of what is not settled stay where they are; only see whether all is; planes that stand still */

/* How many things a stage has. For C only: on the card nobody asks. */
BOTH_WAYS int flesh_things(const struct flesh_at *f, int stage, int which)
{
    switch (stage) {
    case F_WAS: case F_SET: case F_AIM: case F_AIM_AGAIN: case F_CLIP: case F_NODE_CUT: case F_GO: case F_STUCK: case F_TOUCHED: case F_GOES: return f->nodes;
    case F_ARM_WAS: case F_ARM_SET: case F_ARM_AIM: case F_ARM_POINTS: case F_ARM_CLIP: case F_ARM_BACK: case F_ARM_CUT: case F_ARM_GO: case F_INSIDE: case F_ARM_FREE: case F_MARK_NONE: case F_LEFT: return f->arm_points;
    case F_SHAPES: case F_CELL_CUTS: case F_MEASURE_CELLS: return f->cells;
    case F_PATCHES: return f->patches;
    case F_NO_PAIRS: case F_NO_COUNT: case F_MOST: case F_NOT_LOOKED: return 1;
    case F_ARM_TRIANGLES: case F_CLEAR: case F_LET_GO: case F_MARK: return f->arm_triangles;
    case F_ARM_EDGES: case F_MARK_NO_EDGE: return f->arm_edges;
    case F_FAR: return f->skin_triangles;
    case F_PAIR_PUSHES: case F_PAIR_BACK: case F_PAIR_CUTS: return f->pair_count;
    case F_BEHIND: return f->columns;
    case F_NODES: return f->colour_from[which + 1] - f->colour_from[which];
    }
    return 0;
}

/* ---- Where everything is to go ---- */

BOTH_WAYS void flesh_set(const struct flesh_at *f, int i)
{
    f->at[i] = f->now[i] = f->rest[i] = f->rest_was[i] = f->rest_to[i];
    for (int k = 0; k < PULL_SUMS; k++) f->pulls[PULL_SUMS * i + k] = 0;
    f->node_share[i] = bits_of(1);
}
BOTH_WAYS void flesh_aim(const struct flesh_at *f, int stage, int i, float by)
{
    const bool gives = f->soft[i] > 0;
    f->node_far[i] = bits_of(NOTHING_NEAR);
    if (stage == F_AIM) {
        const struct vecf rest = by >= 1 ? f->rest_to[i] : vecf_towards(f->rest_was[i], f->rest_to[i], by);
        f->before[i] = vecf_plus(f->at[i], vecf_less(rest, f->rest[i]));
        f->rest[i] = rest;
        f->now[i] = gives ? f->before[i] : rest;
    } else f->now[i] = gives ? f->at[i] : f->rest[i];
}
BOTH_WAYS void flesh_arm_aim(const struct flesh_at *f, int i, float by)
{
    f->arm_aim[i] = by >= 1 ? f->arm_to[i] : vecf_towards(f->arm_was[i], f->arm_to[i], by);
    f->arm_far[i] = bits_of(NOTHING_NEAR);
    f->arm_now[i] = f->arm_aim[i];
    if (!f->point_presses[i]) f->arm_at[i] = f->arm_aim[i];
}
BOTH_WAYS struct vecf clipped_to(struct vecf from, struct vecf to, float most)
{
    const float goes = vecf_long(vecf_less(to, from));
    return goes > most ? vecf_towards(from, to, most / goes) : to;
}
BOTH_WAYS struct vecf clipped(struct vecf from, struct vecf to, uint32_t far) { return clipped_to(from, to, NEAR_HALF * float_of(far)); }

/* ---- What is near what ---- */

BOTH_WAYS struct near_box box_of_arm(const struct flesh_at *f, int t)
{
    const int *c = f->arm_triangle + 3 * t;
    struct near_box b = box_of_one(f->arm_at[c[0]]);
    box_takes(&b, f->arm_at[c[1]]);
    box_takes(&b, f->arm_at[c[2]]);
    return b;
}
BOTH_WAYS void flesh_patch(const struct flesh_at *f, int i)
{
    struct near_box b = box_of_one(f->at[f->skin_triangle[3 * f->patch_triangles[i]]]);
    for (int k = 3 * f->patch_triangles[i]; k < 3 * f->patch_triangles[i + 1]; k++) box_takes(&b, f->at[f->skin_triangle[k]]);
    f->patch_box[i] = b;
    f->patch_far[i] = bits_of(NOTHING_NEAR);
}
BOTH_WAYS void flesh_add_pair(const struct flesh_at *f, const struct near_pair *p, struct vecf way, float far)
{
    if (far < NEAR_NOTHING || far >= NEAR_LOOKS) return;
    const uint32_t n = count_one(&f->bits[BIT_PAIRS]);
    if (n >= (uint32_t)f->pair_room) return;                 /* flesh.c sees that, makes more room, and looks again */
    f->pairs[n] = *p;
    f->pairs[n].way = vecf_by(way, 1 / far);
}
/* A triangle of an arm and each node of the surface. It also sees how far away what it does not look at is, for both sides. */
BOTH_WAYS void flesh_arm_triangle(const struct flesh_at *f, int t)
{
    if (!f->presses[t]) return;
    const int *c = f->arm_triangle + 3 * t;
    const struct near_box box = box_of_arm(f, t);
    const struct vecf x = f->arm_at[c[0]], y = f->arm_at[c[1]], z = f->arm_at[c[2]];
    float nearest = NOTHING_NEAR;
    for (int q = 0; q < f->patches; q++) {
        const float between = between_boxes(&box, &f->patch_box[q]), far = most_float(between, NEAR_LOOKS);
        nearest = least_float(nearest, far);
        least_to(&f->patch_far[q], far);
        if (between >= NEAR_LOOKS) continue;
        for (int k = f->patch_points[q]; k < f->patch_points[q + 1]; k++) {
            const struct vecf place = f->at[f->skin_point[k]];
            const struct near_box one = box_of_one(place);
            if (between_boxes(&box, &one) >= NEAR_LOOKS) continue;
            struct near_pair p;
            p.id[0] = f->skin_point[k]; p.id[1] = c[0]; p.id[2] = c[1]; p.id[3] = c[2];
            p.skins = 1; p.pushes = 1; p.weight[0] = 1;
            vecf_on_triangle(place, x, y, z, p.weight + 1);
            const struct vecf way = vecf_less(vecf_of_three(x, y, z, p.weight + 1), place);
            flesh_add_pair(f, &p, way, vecf_long(way));
        }
    }
    for (int k = 0; k < 3; k++) least_to(&f->arm_far[c[k]], nearest);
}
BOTH_WAYS void flesh_arm_point(const struct flesh_at *f, int i)
{
    if (!f->point_presses[i] || float_of(f->arm_far[i]) > NEAR_LOOKS) return;    /* nothing is near any triangle at it */
    const struct vecf place = f->arm_at[i];
    const struct near_box one = box_of_one(place);
    for (int q = 0; q < f->patches; q++) {
        if (between_boxes(&one, &f->patch_box[q]) >= NEAR_LOOKS) continue;
        for (int t = f->patch_triangles[q]; t < f->patch_triangles[q + 1]; t++) {
            const int *c = f->skin_triangle + 3 * t;
            const struct vecf x = f->at[c[0]], y = f->at[c[1]], z = f->at[c[2]];
            struct near_pair p;
            p.id[0] = c[0]; p.id[1] = c[1]; p.id[2] = c[2]; p.id[3] = i;
            p.skins = 3; p.pushes = 1; p.weight[3] = 1;
            vecf_on_triangle(place, x, y, z, p.weight);
            const struct vecf way = vecf_less(place, vecf_of_three(x, y, z, p.weight));
            flesh_add_pair(f, &p, way, vecf_long(way));
        }
    }
}
BOTH_WAYS void flesh_arm_edge(const struct flesh_at *f, int e)
{
    const int *a = f->arm_edge + 2 * e;
    if (!f->edge_presses[e] || float_of(f->arm_far[a[0]]) > NEAR_LOOKS || float_of(f->arm_far[a[1]]) > NEAR_LOOKS) return;
    const struct vecf x = f->arm_at[a[0]], y = f->arm_at[a[1]];
    struct near_box box = box_of_one(x);
    box_takes(&box, y);
    for (int q = 0; q < f->patches; q++) {
        if (between_boxes(&box, &f->patch_box[q]) >= NEAR_LOOKS) continue;
        for (int k = f->patch_edges[q]; k < f->patch_edges[q + 1]; k++) {
            const int *s = f->skin_edge + 2 * k;
            const struct vecf u = f->at[s[0]], v = f->at[s[1]];
            struct near_box other = box_of_one(u);
            box_takes(&other, v);
            if (between_boxes(&box, &other) >= NEAR_LOOKS) continue;
            struct near_pair p;
            float on_skin, on_arm;
            vecfs_on_edges(u, v, x, y, &on_skin, &on_arm);
            p.id[0] = s[0]; p.id[1] = s[1]; p.id[2] = a[0]; p.id[3] = a[1];
            p.skins = 2;
            p.pushes = on_skin > 0 && on_skin < 1 && on_arm > 0 && on_arm < 1;    /* at an end a corner is nearest, and that has a pair of its own */
            p.weight[0] = 1 - on_skin; p.weight[1] = on_skin; p.weight[2] = 1 - on_arm; p.weight[3] = on_arm;
            const struct vecf way = vecf_less(vecf_towards(x, y, on_arm), vecf_towards(u, v, on_skin));
            flesh_add_pair(f, &p, way, vecf_long(way));
        }
    }
}

/* ---- What pulls, and one step ---- */

BOTH_WAYS struct vecf flesh_outwards(const struct flesh_at *f, int n)    /* from her ribs to the outermost node over it, 1 long */
{
    const int base = n % f->columns;
    const struct vecf out = vecf_less(f->rest[f->nodes - f->columns + base], f->rest[base]);
    return vecf_by(out, 1 / most_float(vecf_long(out), NEAR_NOTHING));
}

BOTH_WAYS struct pair_heights flesh_heights(const struct flesh_at *f, const struct near_pair *p, struct vecf *first, struct vecf *last)
{
    for (int k = 0; k < 4; k++) {
        first[k] = k < p->skins ? f->at[p->id[k]] : f->arm_at[p->id[k]];
        last[k] = k < p->skins ? f->now[p->id[k]] : f->arm_now[p->id[k]];
    }
    return heights_of(p, first, last);
}
BOTH_WAYS int colour_of(const struct flesh_at *f, int node) { return (node % f->wide & 1) + 2 * (node % f->columns / f->wide & 1) + 4 * (node / f->columns & 1); }
#define ALL_COLOURS -1
BOTH_WAYS void flesh_pair_pushes(const struct flesh_at *f, int i, int colour)
{
    const struct near_pair *p = &f->pairs[i];
    bool asked = false;
    if (!p->pushes) return;
    for (int k = 0; k < p->skins; k++) asked |= colour == ALL_COLOURS || colour_of(f, p->id[k]) == colour;
    if (!asked) return;
    float between = 0;                                       /* where both are nearest */
    for (int k = 0; k < 4; k++) between += k < p->skins ? -p->weight[k] * vecf_inner(p->way, f->now[p->id[k]]) : p->weight[k] * vecf_inner(p->way, f->arm_now[p->id[k]]);
    if (between >= NEAR_TOUCH) return;
    for (int k = 0; k < p->skins; k++) {
        if (p->weight[k] <= 0 || !(colour == ALL_COLOURS || (colour_of(f, p->id[k]) == colour && f->soft[p->id[k]] > 0))) continue;    /* what cannot give way is not asked */
        const float pull = -NEAR_PUSH * (NEAR_TOUCH - between) * p->weight[k], stiff = NEAR_PUSH * p->weight[k] * p->weight[k];
        const struct vecf w = p->way;
        int64_t *to = f->pulls + PULL_SUMS * p->id[k];
        add_to(to, pull * w.x, WHOLE_OF_PULL); add_to(to + 1, pull * w.y, WHOLE_OF_PULL); add_to(to + 2, pull * w.z, WHOLE_OF_PULL);
        add_to(to + 3, stiff * w.x * w.x, WHOLE_OF_STIFF); add_to(to + 4, stiff * w.y * w.y, WHOLE_OF_STIFF); add_to(to + 5, stiff * w.z * w.z, WHOLE_OF_STIFF);
        add_to(to + 6, stiff * w.x * w.y, WHOLE_OF_STIFF); add_to(to + 7, stiff * w.x * w.z, WHOLE_OF_STIFF); add_to(to + 8, stiff * w.y * w.z, WHOLE_OF_STIFF);
    }
}
/* What the flesh alone does to a node. Each of the 8 blocks of six cells round it, and each neighbour in the skin, is a lane, and these are then added up in their order: on the card a thread does each.
 * All that a lane reads it reads at once, before it reckons anything: the card waits a thousand times as long for a number from its memory as it takes to add two, but no longer for eighty. */
enum { LANES = 8, CELLS_IN_A_BLOCK = 6 };                    /* a node has 24 cells at the most, and 6 neighbours */
/* The corners of a cell among the 8 of its block, as flesh_lists.c cuts it: 1: along x, 2: y, 4: z. */
BOTH_WAYS int corner_in_block(int cell, int corner)
{
    const int of = cell == 0 ? 07310 : cell == 1 ? 07620 : cell == 2 ? 07540 : cell == 3 ? 07150 : cell == 4 ? 07460 : 07230;
    return of >> 3 * corner & 7;
}
#define RING_LEAST 0.002f                                    /* m; her bones may press two nodes together, and nearer than that they do not count as steeper */
struct block { struct vecf now[8]; struct cell_shape shape[CELLS_IN_A_BLOCK]; bool there; };
BOTH_WAYS struct block block_of(const struct flesh_at *f, int n, int lane)    /* the one that has node n in its corner `lane` */
{
    struct block b;
    const int high = f->columns / f->wide, x = n % f->wide - (lane & 1), y = n % f->columns / f->wide - (lane >> 1 & 1), z = n / f->columns - (lane >> 2);
    b.there = x >= 0 && y >= 0 && z >= 0 && x + 1 < f->wide && y + 1 < high && z + 1 < f->deep;
    const int least = b.there ? (z * high + y) * f->wide + x : 0, first = b.there ? CELLS_IN_A_BLOCK * ((z * (high - 1) + y) * (f->wide - 1) + x) : 0;    /* if there is none, the first one is read for nothing */
    for (int k = 0; k < 8; k++) b.now[k] = f->now[least + (k & 1) + (k >> 1 & 1) * f->wide + (k >> 2) * f->columns];
    for (int k = 0; k < CELLS_IN_A_BLOCK; k++) b.shape[k] = f->shape[first + k];
    return b;
}
BOTH_WAYS int corner_of_lane(int cell, int lane) { return lane == corner_in_block(cell, 0) ? 0 : lane == corner_in_block(cell, 1) ? 1 : lane == corner_in_block(cell, 2) ? 2 : lane == corner_in_block(cell, 3) ? 3 : -1; }
BOTH_WAYS struct pulled flesh_lane(const struct flesh_at *f, int n, int lane, const struct block *block)
{
    struct pulled p;
    p.pull = vecf_is(0, 0, 0);
    p.xx = p.yy = p.zz = p.xy = p.xz = p.yz = 0;
    const int ring = f->ring_from[n] + lane;
    if (block->there) {
        float volume = 0, at_rest = 0;
        struct vecf out = vecf_is(0, 0, 0);
        for (int cell = 0; cell < CELLS_IN_A_BLOCK; cell++) {
            const int corner = corner_of_lane(cell, lane);
            const struct vecf a = block->now[corner_in_block(cell, 0)], b = block->now[corner_in_block(cell, 1)], d = block->now[corner_in_block(cell, 2)], e = block->now[corner_in_block(cell, 3)];
            if (block->shape[cell].volume <= 0) continue;
            volume += six_volumes(a, b, d, e) * f->hand / 6;
            at_rest += block->shape[cell].volume;
            if (corner < 0) continue;
            out = vecf_plus(out, vecf_by(volume_grows(a, b, d, e, corner), f->hand / 6));
            cell_pulls(&block->shape[cell], a, b, d, e, corner, &p);
        }
        block_pulls(volume, at_rest, out, &p);
    }
    if (ring < f->ring_from[n + 1]) {
        const int m = f->ring[ring];
        const struct vecf apart = vecf_less(f->rest[m], f->rest[n]);
        skin_pulls(vecf_less(vecf_less(f->now[m], f->now[n]), apart), most_float(vecf_long(apart), RING_LEAST), &p);
    }
    return p;
}
BOTH_WAYS struct pulled flesh_all_lanes(const struct flesh_at *f, int n, const struct pulled *lanes)    /* and what holds it to its place */
{
    struct pulled p = lanes[0];
    for (int k = 1; k < LANES; k++) {
        const struct pulled *q = &lanes[k];
        p.pull = vecf_plus(p.pull, q->pull);
        p.xx += q->xx; p.yy += q->yy; p.zz += q->zz; p.xy += q->xy; p.xz += q->xz; p.yz += q->yz;
    }
    ties_pull(vecf_less(f->now[n], f->rest[n]), flesh_outwards(f, n), &p);
    const float held = FLESH_HELD * (1 - f->soft[n]) / f->soft[n];
    p.pull = vecf_plus(p.pull, vecf_by(vecf_less(f->rest[n], f->now[n]), held));
    pulled_all_ways(&p, held);
    return p;
}
BOTH_WAYS struct pulled flesh_pulls(const struct flesh_at *f, int n)
{
    struct pulled lanes[LANES];
    for (int k = 0; k < LANES; k++) { const struct block b = block_of(f, n, k); lanes[k] = flesh_lane(f, n, k, &b); }
    return flesh_all_lanes(f, n, lanes);
}
/* Where a node goes in a turn: to where nothing pulls at it any more, but no further from its place at rest than it may. */
BOTH_WAYS struct vecf flesh_step(const struct flesh_at *f, int n, struct pulled p, float drag)
{
    int64_t *sum = f->pulls + PULL_SUMS * n;
    const float by = sum[3] || sum[4] || sum[5] ? 1 : FLESH_OVER;
    p.pull = vecf_plus(p.pull, vecf_is(sum[0] / WHOLE_OF_PULL, sum[1] / WHOLE_OF_PULL, sum[2] / WHOLE_OF_PULL));
    p.xx += sum[3] / WHOLE_OF_STIFF; p.yy += sum[4] / WHOLE_OF_STIFF; p.zz += sum[5] / WHOLE_OF_STIFF;
    p.xy += sum[6] / WHOLE_OF_STIFF; p.xz += sum[7] / WHOLE_OF_STIFF; p.yz += sum[8] / WHOLE_OF_STIFF;
    for (int k = 0; k < PULL_SUMS; k++) sum[k] = 0;
    p.pull = vecf_plus(p.pull, vecf_by(vecf_less(f->before[n], f->now[n]), drag));
    pulled_all_ways(&p, drag);
    const struct vecf to = clipped_to(f->before[n], vecf_plus(f->now[n], vecf_by(step_of(&p), by)), float_of(f->bits[BIT_MOST]));
    return vecf_plus(f->rest[n], way_allowed(vecf_less(to, f->rest[n]), flesh_outwards(f, n), f->soft[n] * FLESH_WAY));
}
/* The share of that way until one of its cells, of those of a lane, has used up most of what it may still give: with one corner on its way its volume changes evenly. So no cell is inside out between two turns either. */
BOTH_WAYS float flesh_step_share(const struct flesh_at *f, int lane, const struct block *block, struct vecf to)
{
    float share = 1;
    for (int cell = 0; cell < CELLS_IN_A_BLOCK && block->there; cell++) {
        const int corner = corner_of_lane(cell, lane);
        const float at_rest = block->shape[cell].volume;
        if (corner < 0 || at_rest <= 0) continue;
        const struct vecf a = block->now[corner_in_block(cell, 0)], b = block->now[corner_in_block(cell, 1)], d = block->now[corner_in_block(cell, 2)], e = block->now[corner_in_block(cell, 3)];
        const float first = six_volumes(a, b, d, e) * f->hand, room = CELL_USES * most_float(first - CELL_KEEP * 6 * at_rest, 0);
        const float less = first - six_volumes(corner == 0 ? to : a, corner == 1 ? to : b, corner == 2 ? to : d, corner == 3 ? to : e) * f->hand;
        if (less > room) share = least_float(share, room / less);
    }
    return share;
}
BOTH_WAYS void flesh_node(const struct flesh_at *f, int n, float drag)
{
    const struct vecf to = flesh_step(f, n, flesh_pulls(f, n), drag);
    float share = 1;
    for (int k = 0; k < LANES; k++) { const struct block b = block_of(f, n, k); share = least_float(share, flesh_step_share(f, k, &b, to)); }
    f->now[n] = vecf_towards(f->now[n], to, share);
}

/* ---- How far each may go ---- */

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
