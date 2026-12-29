/* pressed_flesh.h: soft flesh as a cage of nodes linked by small tetrahedra, and arms that press into it: how it is told, and what decides how it gives way.
 * In:     nothing
 * Out:    the layout of the cage; what is asked of a frame and what comes back
 * Test:   tests/4_press/test_apart.c
 *
 * Read by C and by CUDA, as both_ways.h, so that both give the same. */
#pragma once
#include "both_ways.h"

/* A cage lies round her chest in layers, from her ribs out to beyond her clothes. Node (x, y, z): x round her from her right to her left, y up her, z outwards. */
struct cage_size { int wide, high, deep; };                  /* nodes each way */
BOTH_WAYS int cage_node(struct cage_size s, int x, int y, int z) { return (z * s.high + y) * s.wide + x; }
BOTH_WAYS int cage_nodes(struct cage_size s) { return s.wide * s.high * s.deep; }

/* What stays the same in all frames. All places are in metres, as seen from the bone of her spine that her chest hangs on, so that her walking and turning moves nothing here. */
struct flesh_of {
    struct cage_size size;
    const float *soft;                                       /* of each node: 0 for one that goes with her bones and nothing else, up to 1 */
    int arm_points, arm_triangles;
    const int (*arm_corners)[3];
};
/* A frame: where the nodes would be if nothing pressed, and where the points of her arms are to be. */
struct flesh_asked { const float (*rest)[3], (*arms)[3]; };
/* What comes back of a frame. */
struct flesh_told {
    float left_in;                                           /* m; so far the arm that is furthest from where it was to be stays before it, as the flesh gives no further. 0: all arrived */
    float behind;                                            /* m; so far a node that is not soft at all, and has to go where her bones go, stays behind them: then cells are jammed, and that does not come undone by itself */
    float pushes;                                            /* how hard the flesh pushes back in all, in newton */
    float volume;                                            /* of the soft cells, against how large they are at rest: 1 is the same */
    float smallest;                                          /* the cell that is pressed together most, against its size at rest: above 0, or it would be inside out */
    int touching;                                            /* outer nodes that an arm touches */
};

/* ---- Places, in floats ----
 *
 * All below is in floats, as the card is 64 times as quick in them, and a place in the cage is told to 0.00003 mm by them. */
struct vecf { float x, y, z; };
BOTH_WAYS struct vecf vecf_is(float x, float y, float z) { struct vecf s; s.x = x; s.y = y; s.z = z; return s; }
BOTH_WAYS struct vecf vecf_plus(struct vecf a, struct vecf b) { return vecf_is(a.x + b.x, a.y + b.y, a.z + b.z); }
BOTH_WAYS struct vecf vecf_less(struct vecf a, struct vecf b) { return vecf_is(a.x - b.x, a.y - b.y, a.z - b.z); }
BOTH_WAYS struct vecf vecf_by(struct vecf a, float by) { return vecf_is(a.x * by, a.y * by, a.z * by); }
BOTH_WAYS float vecf_inner(struct vecf a, struct vecf b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
BOTH_WAYS struct vecf vecf_across(struct vecf a, struct vecf b) { return vecf_is(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
BOTH_WAYS float vecf_long(struct vecf a) { return sqrtf(vecf_inner(a, a)); }
BOTH_WAYS struct vecf vecf_towards(struct vecf a, struct vecf b, float share) { return vecf_plus(a, vecf_by(vecf_less(b, a), share)); }
BOTH_WAYS float least_float(float a, float b) { return a < b ? a : b; }
BOTH_WAYS float most_float(float a, float b) { return a > b ? a : b; }

/* ---- How flesh gives way ----
 *
 * The energy of a small tetrahedron, for each m3 of it at rest: stable Neo-Hookean (Smith, de Goes and Kim 2018) without its last term, which here is not needed, as no cell is let turn inside out.
 * F tells how it is stretched against its shape at rest, |F|^2 is 3 there, and J, its volume, 1. */
#define FLESH_SHEAR 1000.0f                                  /* Pa; how firmly it keeps its shape. Fat has some 500 to 3000 */
#define FLESH_VOLUME 9000.0f                                 /* Pa; how firmly each tetrahedron keeps its volume, */
#define FLESH_BLOCK 3000.0f                                  /* Pa; and how firmly all six between 8 nodes do together: hardly more, as flesh that keeps its volume swells beside an arm and takes the clothes along */
#define FLESH_VOLUME_IS (1 + FLESH_SHEAR / FLESH_VOLUME)     /* the volume it would like against the first term, so that both together are at rest at 1 */
#define FLESH_FIRMER 0.2f                                    /* of the shear: a term that grows with (|F|^2 - 3)^2, and is nothing at first: so the deeper, the more it pushes back */
#define FLESH_FULL 0.35f                                     /* of its volume at rest: a cell pressed together to less than that pushes back more and more, */
#define FLESH_LEAST 0.08f                                    /* and without end towards that: so an arm that wants to go deeper than there is room before the bone stays before it, and no cell jams */
#define FLESH_NEARLY 0.004f                                  /* of its volume: nearer to that than this it is not reckoned, so that the numbers stay such that floats can hold them */
#define FLESH_AT_FULL 60000.0f                               /* Pa; how firmly: as its volume is kept otherwise, and then some thousand times that */
#define FLESH_SKIN 150.0f                                    /* N/m; the outermost layer is skin with cloth on it: a node there is drawn along by one beside it so firmly, for each metre that it goes less far. So a dent is wide and has no steep sides, */
#define FLESH_SKIN_FIRMER 2.0f                               /* and the more so the steeper it gets: as one goes as much further than the next as they lie apart, 1 + 2 times that as firmly. Cloth hardly stretches */
#define FLESH_TIED 300.0f                                    /* N/m; a node is held so firmly to its place round her and up her: flesh is tied to the ribs by its fibres, so it gives way inwards and clothes stay where they are, */
#define FLESH_SLIDES 0.005f                                  /* m; and further than that it does not go along her at all, or an edge of cloth would be seen to be dragged */
#define FLESH_SWELLS 0.008f                                  /* m; nor further out than that: rather it loses some volume */
#define FLESH_HELD 4.0f                                      /* N/m; a node that is half soft is held so firmly to its place at rest; at soft 1 not at all, and towards 0 more and more */
#define FLESH_WAY 0.075f                                     /* m; so far a node with soft 1 may go at the most, and one with soft 0.3 only 0.3 of that: so it fades to nothing at the edge without a step */

/* What pulls at a node, and how that changes as it goes: always the way to less, as no part of it is below 0. */
struct pulled { struct vecf pull; float xx, yy, zz, xy, xz, yz; };
BOTH_WAYS void pulled_along(struct pulled *p, struct vecf way, float by)
{
    p->xx += by * way.x * way.x; p->yy += by * way.y * way.y; p->zz += by * way.z * way.z;
    p->xy += by * way.x * way.y; p->xz += by * way.x * way.z; p->yz += by * way.y * way.z;
}
BOTH_WAYS void pulled_all_ways(struct pulled *p, float by) { p->xx += by; p->yy += by; p->zz += by; }

/* A cell at rest: of each of its corners 1 to 3 how what is stretched changes as it goes (corner 0 is less all three); and its volume, m3. Volume 0: it is none at rest already, and does nothing. */
struct cell_shape { struct vecf of[3]; float volume; };
#define CELL_LEAST 1e-10f                                    /* m3; a cell of 1 cm has 1.7e-7. One smaller than this is no cell */
BOTH_WAYS float six_volumes(struct vecf a, struct vecf b, struct vecf c, struct vecf d) { return vecf_inner(vecf_less(b, a), vecf_across(vecf_less(c, a), vecf_less(d, a))); }
BOTH_WAYS struct cell_shape cell_shape_of(struct vecf a, struct vecf b, struct vecf c, struct vecf d, float hand)    /* hand: -1 if the cage runs the other way round, or 1 */
{
    struct cell_shape s;
    const struct vecf u = vecf_less(b, a), v = vecf_less(c, a), w = vecf_less(d, a);
    const float six = vecf_inner(u, vecf_across(v, w));
    s.volume = six * hand / 6;
    if (!(s.volume > CELL_LEAST)) { s.volume = 0; s.of[0] = s.of[1] = s.of[2] = vecf_is(0, 0, 0); return s; }
    s.of[0] = vecf_by(vecf_across(v, w), 1 / six);
    s.of[1] = vecf_by(vecf_across(w, u), 1 / six);
    s.of[2] = vecf_by(vecf_across(u, v), 1 / six);
    return s;
}

/* How a cell that is pressed together further than FLESH_FULL pushes back, and how that changes: the barrier of Li and others (Incremental Potential Contact, 2020), in how much of its volume is left. */
BOTH_WAYS void full_pushes(float is, float *push, float *stiff)
{
    *push = *stiff = 0;
    if (is >= FLESH_FULL) return;
    const float left = most_float(is - FLESH_LEAST, FLESH_NEARLY), gone = left + FLESH_LEAST - FLESH_FULL, share = logf(left / (FLESH_FULL - FLESH_LEAST)), part = gone / left;
    *push = -FLESH_AT_FULL * gone * (2 * share + part);
    *stiff = FLESH_AT_FULL * (part * part - 4 * part - 2 * share);
}

/* How six times the volume of a cell changes as a corner goes. */
BOTH_WAYS struct vecf volume_grows(struct vecf a, struct vecf b, struct vecf c, struct vecf d, int corner)
{
    const struct vecf u = vecf_less(b, a), v = vecf_less(c, a), w = vecf_less(d, a);
    if (corner == 1) return vecf_across(v, w);
    if (corner == 2) return vecf_across(w, u);
    if (corner == 3) return vecf_across(u, v);
    return vecf_by(vecf_plus(vecf_plus(vecf_across(v, w), vecf_across(w, u)), vecf_across(u, v)), -1);
}

/* What a cell does to one of its corners. */
BOTH_WAYS void cell_pulls(const struct cell_shape *s, struct vecf a, struct vecf b, struct vecf c, struct vecf d, int corner, struct pulled *p)
{
    if (s->volume <= 0) return;
    const struct vecf u = vecf_less(b, a), v = vecf_less(c, a), w = vecf_less(d, a);
    const struct vecf g = corner == 1 ? s->of[0] : corner == 2 ? s->of[1] : corner == 3 ? s->of[2] : vecf_by(vecf_plus(vecf_plus(s->of[0], s->of[1]), s->of[2]), -1);
    /* The rows of F. */
    const struct vecf x = vecf_plus(vecf_plus(vecf_by(s->of[0], u.x), vecf_by(s->of[1], v.x)), vecf_by(s->of[2], w.x));
    const struct vecf y = vecf_plus(vecf_plus(vecf_by(s->of[0], u.y), vecf_by(s->of[1], v.y)), vecf_by(s->of[2], w.y));
    const struct vecf z = vecf_plus(vecf_plus(vecf_by(s->of[0], u.z), vecf_by(s->of[1], v.z)), vecf_by(s->of[2], w.z));
    const float more = vecf_inner(x, x) + vecf_inner(y, y) + vecf_inner(z, z) - 3, stretched = most_float(more, 0);
    const struct vecf yz = vecf_across(y, z), zx = vecf_across(z, x), xy = vecf_across(x, y);
    const float is = vecf_inner(x, yz);
    const struct vecf along = vecf_is(vecf_inner(x, g), vecf_inner(y, g), vecf_inner(z, g)), out = vecf_is(vecf_inner(yz, g), vecf_inner(zx, g), vecf_inner(xy, g));
    const float v0 = s->volume, shear = FLESH_SHEAR * (1 + 2 * FLESH_FIRMER * stretched);
    float full, stiff;
    full_pushes(is, &full, &stiff);
    p->pull = vecf_less(p->pull, vecf_by(along, v0 * shear));
    p->pull = vecf_less(p->pull, vecf_by(out, v0 * (FLESH_VOLUME * (is - FLESH_VOLUME_IS) + full)));
    pulled_all_ways(p, v0 * shear * vecf_inner(g, g));
    if (stretched > 0) pulled_along(p, along, v0 * 4 * FLESH_FIRMER * FLESH_SHEAR);
    pulled_along(p, out, v0 * (FLESH_VOLUME + stiff));
}
/* What the six between 8 nodes do together to one of these: volume: m3, now and at rest; out: how their volume changes as the node goes, m2. It changes evenly, as each of them does. */
BOTH_WAYS void block_pulls(float volume, float at_rest, struct vecf out, struct pulled *p)
{
    if (at_rest <= 0) return;
    p->pull = vecf_less(p->pull, vecf_by(out, FLESH_BLOCK * (volume / at_rest - 1)));
    pulled_along(p, out, FLESH_BLOCK / at_rest);
}

/* A way of a node from its place at rest, as far as it may go: out: outwards from her ribs there, 1 long. */
BOTH_WAYS struct vecf way_allowed(struct vecf goes, struct vecf out, float most)
{
    const float up = vecf_inner(goes, out);
    struct vecf aside = vecf_less(goes, vecf_by(out, up));
    const float slides = vecf_long(aside);
    if (slides > FLESH_SLIDES) aside = vecf_by(aside, FLESH_SLIDES / slides);
    goes = vecf_plus(aside, vecf_by(out, least_float(up, FLESH_SWELLS)));
    const float whole = vecf_long(goes);
    return whole > most ? vecf_by(goes, most / whole) : goes;
}
/* What ties it to its place aside of that. */
BOTH_WAYS void ties_pull(struct vecf goes, struct vecf out, struct pulled *p)
{
    p->pull = vecf_less(p->pull, vecf_by(vecf_less(goes, vecf_by(out, vecf_inner(goes, out))), FLESH_TIED));
    pulled_all_ways(p, FLESH_TIED);
    pulled_along(p, out, -FLESH_TIED);
}
/* What the skin does to a node by one beside it: more: m, how much further that one goes; apart: m, how far both are from each other at rest. */
BOTH_WAYS void skin_pulls(struct vecf more, float apart, struct pulled *p)
{
    const float steep = 2 * FLESH_SKIN_FIRMER / (apart * apart), by = FLESH_SKIN * (1 + steep * vecf_inner(more, more));
    p->pull = vecf_plus(p->pull, vecf_by(more, by));
    pulled_all_ways(p, by);
    pulled_along(p, more, 2 * FLESH_SKIN * steep);
}

/* The step after which nothing pulls any more, as far as one can tell from here. */
BOTH_WAYS struct vecf step_of(const struct pulled *p)
{
    const float a = p->yy * p->zz - p->yz * p->yz, b = p->xz * p->yz - p->xy * p->zz, c = p->xy * p->yz - p->xz * p->yy, all = p->xx * a + p->xy * b + p->xz * c;
    if (!(all > 0)) return vecf_is(0, 0, 0);
    const float d = p->xx * p->zz - p->xz * p->xz, e = p->xy * p->xz - p->xx * p->yz, f = p->xx * p->yy - p->xy * p->xy;
    const struct vecf q = p->pull;
    return vecf_is((a * q.x + b * q.y + c * q.z) / all, (b * q.x + d * q.y + e * q.z) / all, (c * q.x + e * q.y + f * q.z) / all);
}
