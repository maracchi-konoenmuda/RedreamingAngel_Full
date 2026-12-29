/* pressed_near.h: where a triangle of flesh and one of an arm come near each other, how hard they push there, and how far each may go so that none ever goes through the other.
 * In:     where their corners are, where nothing is in anything, and where they would go
 * Out:    the pairs that are near; the share of its way that each corner may go
 * Test:   tests/4_press/test_flesh.c
 *
 * After Divide and Truncate (arXiv 2604.15513): a plane is put between any two that are near, and each stays on its side. Here the plane may move along while both go, as long as it keeps its direction:
 * then flesh that gives way makes room for the arm behind it within one step. That holds as all go straight and evenly: who is on its side of the plane at first and at last is so all the while.
 * It may turn too, from how it lies at first to how it would lie at last: flesh that bends round an arm needs that.
 * But all this holds only if both go as far as they said. So whoever is cut short makes it be looked at once more, and what then still is not settled is cut by planes that stand still, which holds whatever others do. */
#pragma once
#include "pressed_flesh.h"

#define NEAR_LOOKS 0.006f                                    /* m; pairs are looked for that far. What is further apart goes less than half of that in a step */
#define NEAR_HALF 0.45f                                      /* of the way between two that were not looked at: so far each may go, and a tenth is left */
#define NEAR_TOUCH 0.0025f                                   /* m; from there on flesh and arm push each other */
#define NEAR_PUSH 40000.0f                                   /* N/m; so firmly, for each pair: far firmer than flesh, which gives way instead */
#define NEAR_BACK 0.0003f                                    /* m; an arm that the flesh does not make room for goes back until it is that far before it */
#define NEAR_KEEP 0.0001f                                    /* m; no step leaves less than that between two, or than half of what was there */
#define NEAR_SURE 0.9f                                       /* of that is enough, so that rounding does not count as a fault */
#define NEAR_NOTHING 1e-7f                                   /* m; nearer than that no way from one to the other can be told */

/* The two sides of a pair have four corners between them: the first `skins` are nodes of the flesh, the others points of an arm. */
struct near_pair { int id[4], skins; float weight[4]; struct vecf way; int pushes; };    /* way: from the flesh to the arm, 1 long; weight: of each corner, where its side is nearest; pushes: 0 if another pair does it for this one */

/* ---- What is nearest ---- */

BOTH_WAYS void weights_are(float *w, float a, float b, float c) { w[0] = a; w[1] = b; w[2] = c; }
BOTH_WAYS void vecf_on_triangle(struct vecf place, struct vecf a, struct vecf b, struct vecf c, float *w)    /* as on_triangle in both_ways.h, in floats */
{
    const struct vecf ab = vecf_less(b, a), ac = vecf_less(c, a), from_a = vecf_less(place, a), from_b = vecf_less(place, b), from_c = vecf_less(place, c);
    const float b_a = vecf_inner(ab, from_a), c_a = vecf_inner(ac, from_a), b_b = vecf_inner(ab, from_b), c_b = vecf_inner(ac, from_b), b_c = vecf_inner(ab, from_c), c_c = vecf_inner(ac, from_c);
    if (b_a <= 0 && c_a <= 0) { weights_are(w, 1, 0, 0); return; }
    if (b_b >= 0 && c_b <= b_b) { weights_are(w, 0, 1, 0); return; }
    if (c_c >= 0 && b_c <= c_c) { weights_are(w, 0, 0, 1); return; }
    const float of_a = b_b * c_c - b_c * c_b, of_b = b_c * c_a - b_a * c_c, of_c = b_a * c_b - b_b * c_a;
    if (of_c <= 0 && b_a >= 0 && b_b <= 0) { const float s = b_a / (b_a - b_b); weights_are(w, 1 - s, s, 0); return; }
    if (of_b <= 0 && c_a >= 0 && c_c <= 0) { const float s = c_a / (c_a - c_c); weights_are(w, 1 - s, 0, s); return; }
    if (of_a <= 0 && c_b >= b_b && b_c >= c_c) { const float s = (c_b - b_b) / (c_b - b_b + b_c - c_c); weights_are(w, 0, 1 - s, s); return; }
    const float all = of_a + of_b + of_c;
    if (!(all > 0)) { weights_are(w, 1, 0, 0); return; }
    weights_are(w, of_a / all, of_b / all, of_c / all);
}
BOTH_WAYS struct vecf vecf_of_three(struct vecf a, struct vecf b, struct vecf c, const float *w) { return vecf_plus(vecf_plus(vecf_by(a, w[0]), vecf_by(b, w[1])), vecf_by(c, w[2])); }

BOTH_WAYS float within_edge(float s) { return s < 0 ? 0.0f : s > 1 ? 1.0f : s; }
#define EDGE_LEAST 1e-14f                                    /* m2; a shorter edge than 0.0001 mm is a point */
BOTH_WAYS void vecfs_on_edges(struct vecf a, struct vecf b, struct vecf c, struct vecf d, float *on_ab, float *on_cd)    /* after Ericson, Real-Time Collision Detection, 5.1.9 */
{
    const struct vecf u = vecf_less(b, a), v = vecf_less(d, c), r = vecf_less(a, c);
    const float uu = vecf_inner(u, u), vv = vecf_inner(v, v), vr = vecf_inner(v, r), ur = vecf_inner(u, r), uv = vecf_inner(u, v);
    float s = 0, t = 0;
    if (uu > EDGE_LEAST && vv > EDGE_LEAST) {
        const float square = uu * vv - uv * uv;
        s = square > 1e-6f * uu * vv ? within_edge((uv * vr - ur * vv) / square) : 0;    /* alongside each other any will do */
        t = (uv * s + vr) / vv;
        if (t < 0) { t = 0; s = within_edge(-ur / uu); } else if (t > 1) { t = 1; s = within_edge((uv - ur) / uu); }
    } else if (vv > EDGE_LEAST) t = within_edge(vr / vv);
    else if (uu > EDGE_LEAST) s = within_edge(-ur / uu);
    *on_ab = s;
    *on_cd = t;
}

/* Whether an edge goes through a triangle. */
BOTH_WAYS bool edge_goes_through(struct vecf p, struct vecf q, struct vecf a, struct vecf b, struct vecf c)
{
    const float before = six_volumes(a, b, c, p), after = six_volumes(a, b, c, q);
    if ((before > 0) == (after > 0)) return false;
    const float u = six_volumes(p, q, a, b), v = six_volumes(p, q, b, c), w = six_volumes(p, q, c, a);
    return (u >= 0 && v >= 0 && w >= 0) || (u <= 0 && v <= 0 && w <= 0);
}

/* How much of all round a place a triangle takes up, seen from it: over a closed surface that is all for a place in it, and nothing outside. */
BOTH_WAYS float seen_round(struct vecf place, struct vecf a, struct vecf b, struct vecf c)    /* 1: all round */
{
    const struct vecf u = vecf_less(a, place), v = vecf_less(b, place), w = vecf_less(c, place);
    const float x = vecf_long(u), y = vecf_long(v), z = vecf_long(w);
    return atan2f(vecf_inner(u, vecf_across(v, w)), x * y * z + vecf_inner(u, v) * z + vecf_inner(v, w) * x + vecf_inner(w, u) * y) / 6.2831853f;
}

struct near_box { struct vecf low, high; };
BOTH_WAYS struct near_box box_of_one(struct vecf a) { struct near_box b; b.low = b.high = a; return b; }
BOTH_WAYS void box_takes(struct near_box *b, struct vecf a)
{
    b->low = vecf_is(least_float(b->low.x, a.x), least_float(b->low.y, a.y), least_float(b->low.z, a.z));
    b->high = vecf_is(most_float(b->high.x, a.x), most_float(b->high.y, a.y), most_float(b->high.z, a.z));
}
BOTH_WAYS float between_boxes(const struct near_box *a, const struct near_box *b)    /* m; no two spots in them are nearer than that */
{
    return vecf_long(vecf_is(most_float(most_float(a->low.x - b->high.x, b->low.x - a->high.x), 0), most_float(most_float(a->low.y - b->high.y, b->low.y - a->high.y), 0), most_float(most_float(a->low.z - b->high.z, b->low.z - a->high.z), 0)));
}

/* ---- What a pair does ---- */

/* Where the corners of a pair are along its way, at first and at last, from where the flesh is nearest at first. */
struct pair_heights { float first[4], last[4], skin_first, skin_last, arm_first, arm_last; };
BOTH_WAYS struct pair_heights heights_of(const struct near_pair *p, const struct vecf *first, const struct vecf *last)
{
    struct pair_heights h;
    struct vecf from = vecf_is(0, 0, 0);
    for (int k = 0; k < p->skins; k++) from = vecf_plus(from, vecf_by(first[k], p->weight[k]));
    h.skin_first = h.skin_last = -1e9f;
    h.arm_first = h.arm_last = 1e9f;
    for (int k = 0; k < 4; k++) {
        h.first[k] = vecf_inner(p->way, vecf_less(first[k], from));
        h.last[k] = vecf_inner(p->way, vecf_less(last[k], from));
        if (k < p->skins) { h.skin_first = most_float(h.skin_first, h.first[k]); h.skin_last = most_float(h.skin_last, h.last[k]); }
        else { h.arm_first = least_float(h.arm_first, h.first[k]); h.arm_last = least_float(h.arm_last, h.last[k]); }
    }
    return h;
}

/* From the flesh to the arm, where both are nearest, wherever their corners are now; and the middle of that. */
BOTH_WAYS struct vecf pair_way(int skins, const struct vecf *c, struct vecf *middle)
{
    float w[3], on_skin, on_arm;
    struct vecf skin, arm;
    if (skins == 1) { vecf_on_triangle(c[0], c[1], c[2], c[3], w); skin = c[0]; arm = vecf_of_three(c[1], c[2], c[3], w); }
    else if (skins == 3) { vecf_on_triangle(c[3], c[0], c[1], c[2], w); skin = vecf_of_three(c[0], c[1], c[2], w); arm = c[3]; }
    else { vecfs_on_edges(c[0], c[1], c[2], c[3], &on_skin, &on_arm); skin = vecf_towards(c[0], c[1], on_skin); arm = vecf_towards(c[2], c[3], on_arm); }
    *middle = vecf_towards(skin, arm, 0.5f);
    return vecf_less(arm, skin);
}
/* Whether a plane that goes and turns evenly from how it lies between them at first to how it lies at last keeps both sides apart all the while. How far a corner is from such a plane goes along a
 * parabola in time, and that is nowhere less than the least of its three numbers here. If one went through the other, the way between them has turned round, and the middle one is below 0. */
BOTH_WAYS bool pair_stays_apart(const struct near_pair *p, const struct vecf *first, const struct vecf *last, float apart)    /* apart: m; so far both together from the plane */
{
    struct vecf middle_first, middle_last;
    const struct vecf before = pair_way(p->skins, first, &middle_first), after = pair_way(p->skins, last, &middle_last);
    const float far_before = vecf_long(before), far_after = vecf_long(after);
    if (far_before < NEAR_NOTHING || far_after < apart) return false;
    const struct vecf n = vecf_by(before, 1 / far_before), m = vecf_by(after, 1 / far_after);
    for (int k = 0; k < 4; k++) {
        const struct vecf d = vecf_less(first[k], middle_first), e = vecf_less(last[k], middle_last);
        const float side = k < p->skins ? -1.0f : 1.0f;
        if (least_float(side * vecf_inner(n, d), least_float(side * vecf_inner(m, e), side * (vecf_inner(n, e) + vecf_inner(m, d)) / 2)) < NEAR_SURE * apart / 2) return false;
    }
    return true;
}

/* Between which two heights both sides have to stay apart: the flesh ends below `flesh`, the arm above `arm`. False if both may go as they would. standing: the plane between them stands still. */
struct pair_limits { float flesh, arm; };
BOTH_WAYS float pair_keeps(const struct pair_heights *h) { return least_float(NEAR_KEEP, most_float(h->arm_first - h->skin_first, 0) / 2); }
BOTH_WAYS bool pair_is_cut(const struct pair_heights *h, bool standing, struct pair_limits *to)
{
    const float between = most_float(h->arm_first - h->skin_first, 0), keep = pair_keeps(h);
    float flesh = h->skin_last, arm = h->arm_last;
    if (standing) { flesh = most_float(flesh, h->skin_first); arm = least_float(arm, h->arm_first); }
    if (arm - flesh >= NEAR_SURE * keep) return false;
    if (flesh <= h->skin_first) { to->flesh = flesh; to->arm = flesh + keep; }
    else if (arm >= h->arm_first) { to->arm = arm; to->flesh = arm - keep; }
    else {                                                   /* both come: each gets as much of the room as it goes itself */
        const float skin_goes = flesh - h->skin_first, arm_goes = h->arm_first - arm;
        to->flesh = h->skin_first + (between - keep) * (skin_goes / (skin_goes + arm_goes));
        to->arm = to->flesh + keep;
    }
    return true;
}
BOTH_WAYS float share_until(float first, float last, float limit) { return within_edge((limit - first) / (last - first)); }    /* of a way from first to last, if it ends at limit */
