/* held_off.h: a point of long hair and the surface that it lies on: where the point is, whether it is too near, and how it pushes the pieces of the hair off.
 * In:     where the bones are; where on the surface the point is nearest to (both_ways.h); where the pieces of the hair end
 * Out:    these ends, pushed so that the point is far enough off
 * Test:   tests/3_swing/test_pushed_off.c
 *
 * Read by C and by CUDA, as both_ways.h, so that both give the same to the last digit. How a point is carried by the ends of pieces (struct end, LEAST_SQUARE) goes for all that hangs. */
#pragma once
#include "both_ways.h"

/* A point of a lock as it is drawn: which bones carry it, and by which share it goes with the ends of which pieces. */
enum { MOST_CARRY = 4, MOST_GO = 2 * MOST_CARRY, MOST_SURFACES = 4 };
struct end { int piece; double share; };
struct carries { int bone; double share; struct vec seen; };    /* seen: where the point is, as that bone sees it */
struct lock_point { int piece, carry_count, end_count; struct carries carry[MOST_CARRY]; struct end ends[MOST_GO]; };    /* piece: with which it goes most */

BOTH_WAYS struct vec lock_point_at(const struct lock_point *p, const struct vec *at, const struct quat *round)
{
    struct vec sum = vec_is(0, 0, 0);
    for (int i = 0; i < p->carry_count; i++) sum = plus_times(sum, plus(at[p->carry[i].bone], turn_vec(round[p->carry[i].bone], p->carry[i].seen)), p->carry[i].share);
    return sum;
}

/* ---- Of two triangles that are equally near, the one that counts ---- */

/* The edge between two triangles is as near by either of them, and one of the two has to count. That is the one that whoever looks for it cell by cell meets first: from the cell that the
 * place is in outwards, ring by ring, in each ring from the least z, y and x on, and in a cell from the last triangle back. So the dance has always been made. */
#define CELL 0.02                            /* m */
struct vec_box { struct vec low, high; };    /* round a triangle */
struct met { int ring, z, y, x; };

BOTH_WAYS int cell_at(double at, double low) { return (int)floor((at - low) / CELL); }
BOTH_WAYS int cells_off(int is, int from, int to) { return is < from ? from - is : is > to ? is - to : 0; }
BOTH_WAYS int more_cells(int a, int b) { return a > b ? a : b; }
BOTH_WAYS struct met is_met(struct vec place, struct vec low, const struct vec_box *b)    /* low: of all triangles */
{
    int x = cell_at(place.x, low.x), y = cell_at(place.y, low.y), z = cell_at(place.z, low.z);
    int from_x = cell_at(b->low.x, low.x), to_x = cell_at(b->high.x, low.x), from_y = cell_at(b->low.y, low.y), to_y = cell_at(b->high.y, low.y), from_z = cell_at(b->low.z, low.z), to_z = cell_at(b->high.z, low.z);
    struct met m;
    m.ring = more_cells(more_cells(cells_off(x, from_x, to_x), cells_off(y, from_y, to_y)), cells_off(z, from_z, to_z));
    for (m.z = from_z; m.z <= to_z; m.z++) for (m.y = from_y; m.y <= to_y; m.y++) for (m.x = from_x; m.x <= to_x; m.x++)
        if (more_cells(more_cells(cells_off(m.x, x, x), cells_off(m.y, y, y)), cells_off(m.z, z, z)) == m.ring) return m;
    return m;                                /* not come to: one of its cells is in that ring */
}
BOTH_WAYS bool is_met_first(struct vec place, struct vec low, const struct vec_box *a, int triangle_a, const struct vec_box *b, int triangle_b)
{
    struct met of_a = is_met(place, low, a), of_b = is_met(place, low, b);
    if (of_a.ring != of_b.ring) return of_a.ring < of_b.ring;
    if (of_a.z != of_b.z) return of_a.z < of_b.z;
    if (of_a.y != of_b.y) return of_a.y < of_b.y;
    if (of_a.x != of_b.x) return of_a.x < of_b.x;
    return triangle_a > triangle_b;
}

/* ---- Whether it is too near ---- */

#define REACH 0.07                           /* m; what is further off a surface, or deeper, has nothing to do with it */
#define FURTHEST_ASKED 1.0                   /* m; as far off no triangle can be taken for one within reach: what on_triangle is off by grows with the square of that (is_needle) */
#define NEAR_NECK 0.025                      /* m; she is open where her neck ends below her head, so deeper than that it is not to be told there what is in her */
#define ROUND_BORDER 3                       /* times as far as it is kept off: further out than that nothing is pushed, as the points before it do not push it in by that much in one go */
#define ON_IT 1e-3                           /* m; so near to the surface the way to it says nothing about which way is out */
#define ANY_SHARE 1e-5                       /* of 1; a smaller share of a corner is none */

/* A corner of the nearest triangle: which way is out there, and whether it is at the border of the surface, or of her neck, where her body is open below her head. */
struct corner_faces { struct vec out; bool border, neck; };
struct touch { bool there; struct vec place, on, out; };    /* where the point is, the nearest place on the surface, and which way it is to go */

/* on: the nearest place, far away, by which share of each corner. off: so far it is kept off. */
BOTH_WAYS bool touch_is(struct vec place, struct vec on, double far_off, const double *share, const struct corner_faces *corners, double off, struct touch *t)
{
    struct vec faces = vec_is(0, 0, 0), way = minus(place, on);
    bool border = true, neck = false;
    for (int c = 0; c < 3; c++) {
        faces = plus_times(faces, corners[c].out, share[c]);
        if (share[c] <= ANY_SHARE) continue;
        border = border && corners[c].border;
        neck = neck || corners[c].neck;
    }
    double side = inner(way, faces);
    if (border || (side > 0 && far_off > ROUND_BORDER * off) || (side < 0 && far_off > NEAR_NECK && neck)) return false;    /* round a border it may hang down behind */
    t->there = true;
    t->place = place;
    t->on = on;
    t->out = far_off < ON_IT ? unit_vec(faces) : times(way, (side < 0 ? -1 : 1) / far_off);
    return true;
}

/* ---- Pushed off ---- */

#define NO_SQUARE 1e-4                       /* what moves a piece's end by a share whose square is less moves none */
#define LEAST_SQUARE 0.15                    /* a spot far up a piece moves that one's end by no more than if its share's square were so much */

/* was: the end of each piece when it was seen where the point is; now: where the points before this one have pushed it. */
struct to_move { double missing, square; };  /* missing: m, so much further it has to go; 0: nothing is to be pushed */

BOTH_WAYS struct to_move touch_misses(const struct lock_point *p, const struct touch *t, double off, const struct vec *was, const struct vec *now)
{
    struct vec is = t->place;
    struct to_move m;
    m.square = 0;
    for (int e = 0; e < p->end_count; e++) {
        const struct end *end = &p->ends[e];
        is = plus_times(is, minus(now[end->piece], was[end->piece]), end->share);
        m.square += end->share * end->share;
    }
    m.missing = off - inner(minus(is, t->on), t->out);
    if (m.missing <= 0 || m.square < NO_SQUARE) m.missing = 0;
    return m;
}
BOTH_WAYS void touch_push(const struct lock_point *p, const struct touch *t, struct to_move m, struct vec *now)
{
    for (int e = 0; e < p->end_count; e++) now[p->ends[e].piece] = plus_times(now[p->ends[e].piece], t->out, m.missing * p->ends[e].share / fmax(m.square, LEAST_SQUARE));
}
