/* drawn_body.c: the surface of somebody's body as it is drawn, clothes and all: whether a place is in her, and where on her it is nearest to.
 * In:     a character, which bones carry the part of her that is asked for, and where the points of that part are in a pose
 * Out:    the triangles of that part, and which of them are seen from outside; the nearest place on them
 * Test:   tests/3_clear/test_chest.c */
#include "drawn_body.h"
#include "memory.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

static struct vec exactly(struct vector v) { return (struct vec){ v.x, v.y, v.z }; }

/* ---- Which triangles ---- */

static const double CARRIED = 0.5;           /* of 1; what the bones carry more of is of that part */
static const double NO_TRIANGLE = 1e-9;      /* m2; twice what one has at least that is one */
static const double BESIDE = 0.004;          /* m; so far on both sides of a triangle it is asked whether one is in her */

/* How often the surface goes round a place: 1 inside of it, 0 outside, and something between where it is open. */
static double goes_round(const struct drawn_body *b, const struct vec *at, struct vec place)
{
    double sum = 0;
    for (int t = 0; t < b->count; t++) {
        struct vec p = minus(at[b->corners[t][0]], place), q = minus(at[b->corners[t][1]], place), r = minus(at[b->corners[t][2]], place);
        double far_p = long_is(p), far_q = long_is(q), far_r = long_is(r);
        sum += atan2(inner(p, across(q, r)), far_p * far_q * far_r + inner(p, q) * far_r + inner(q, r) * far_p + inner(r, p) * far_q);
    }
    return sum / (2 * HALF_ROUND);
}

static void find_outer(struct drawn_body *b, const struct vec *at)
{
    int t;
#pragma omp parallel for schedule(dynamic, 64)
    for (t = 0; t < b->count; t++) {
        struct vec p = at[b->corners[t][0]], q = at[b->corners[t][1]], r = at[b->corners[t][2]];
        struct vec middle = times(plus(plus(p, q), r), 1 / 3.0), out = times(unit_vec(across(minus(q, p), minus(r, p))), BESIDE);
        b->outer[t] = goes_round(b, at, plus(middle, out)) < 0.5 && goes_round(b, at, minus(middle, out)) > 0.5;
    }
}

static void take_triangles(struct drawn_body *b, const struct character *c, const int *first, const int *kept, const struct vector *at)
{
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *part = &c->parts[i];
        if (first[i] < 0) continue;
        for (uint32_t k = 0; k + 2 < part->head->indices; k += 3) {
            int corners[3];
            bool whole = true;
            for (int n = 0; n < 3; n++) { corners[n] = kept[first[i] + part->indices[k + n]]; whole = whole && corners[n] >= 0; }
            if (!whole) continue;
            struct vec p = exactly(at[corners[0]]);
            if (long_is(across(minus(exactly(at[corners[1]]), p), minus(exactly(at[corners[2]]), p))) <= NO_TRIANGLE) continue;
            memcpy(b->corners[b->count++], corners, sizeof corners);
        }
    }
}

void drawn_body_choose(const struct character *c, bool (*carries)(const char *bone), struct drawn_body *b)
{
    size_t vertices = 0, indices = 0;
    int *first = room_for(c->part_count, sizeof *first);
    for (uint32_t i = 0; i < c->part_count; i++) {
        bool shown = c->parts[i].head->shown == PART_SHOWN;
        first[i] = shown ? (int)vertices : -1;
        if (shown) { vertices += c->parts[i].head->vertices; indices += c->parts[i].head->indices; }
    }
    int *kept = room_for(vertices, sizeof *kept);
    *b = (struct drawn_body){ .corners = room_for(indices / 3, sizeof *b->corners) };
    skin_choose_carried(c, carries, CARRIED, &b->skin, kept);
    struct vector *at = room_for(b->skin.count, sizeof *at);
    struct vec *exact = room_for(b->skin.count, sizeof *exact);
    skin_as_built(c, &b->skin, at);
    for (int i = 0; i < b->skin.count; i++) exact[i] = exactly(at[i]);
    take_triangles(b, c, first, kept, at);
    b->outer = room_for(b->count, sizeof *b->outer);
    find_outer(b, exact);
    free(first);
    free(kept);
    free(at);
    free(exact);
}

void drawn_body_free(struct drawn_body *b)
{
    skin_free(&b->skin);
    free(b->corners);
    free(b->outer);
    *b = (struct drawn_body){ 0 };
}

/* ---- The nearest place ---- */

static void shares(double *to, double a, double b, double c) { to[0] = a; to[1] = b; to[2] = c; }

/* The place on a triangle that is nearest: a corner, on an edge, or within it. */
static void nearest_on(struct vec place, struct vec a, struct vec b, struct vec c, double *share)
{
    struct vec ab = minus(b, a), ac = minus(c, a), from_a = minus(place, a), from_b = minus(place, b), from_c = minus(place, c);
    double b_a = inner(ab, from_a), c_a = inner(ac, from_a), b_b = inner(ab, from_b), c_b = inner(ac, from_b), b_c = inner(ab, from_c), c_c = inner(ac, from_c);
    if (b_a <= 0 && c_a <= 0) { shares(share, 1, 0, 0); return; }
    if (b_b >= 0 && c_b <= b_b) { shares(share, 0, 1, 0); return; }
    if (c_c >= 0 && b_c <= c_c) { shares(share, 0, 0, 1); return; }
    double of_a = b_b * c_c - b_c * c_b, of_b = b_c * c_a - b_a * c_c, of_c = b_a * c_b - b_b * c_a;
    if (of_c <= 0 && b_a >= 0 && b_b <= 0) { double w = b_a / (b_a - b_b); shares(share, 1 - w, w, 0); return; }
    if (of_b <= 0 && c_a >= 0 && c_c <= 0) { double w = c_a / (c_a - c_c); shares(share, 1 - w, 0, w); return; }
    if (of_a <= 0 && c_b >= b_b && b_c >= c_c) { double w = (c_b - b_b) / (c_b - b_b + b_c - c_c); shares(share, 0, 1 - w, w); return; }
    double all = of_a + of_b + of_c;
    shares(share, of_a / all, of_b / all, of_c / all);
}

bool drawn_body_nearest(const struct drawn_body *b, const struct vector *at, struct vec place, double within, struct nearest *n)
{
    static const double LONGEST_EDGE = 0.05;    /* m; a triangle whose first corner is that much further than the best so far is not looked at */
    *n = (struct nearest){ .triangle = -1, .far = within };
    for (int t = 0; t < b->count; t++) {
        if (!b->outer[t]) continue;
        struct vec p = exactly(at[b->corners[t][0]]);
        double near_by = n->far + LONGEST_EDGE, share[3];
        if (fabs(p.x - place.x) > near_by || fabs(p.y - place.y) > near_by || fabs(p.z - place.z) > near_by) continue;
        struct vec q = exactly(at[b->corners[t][1]]), r = exactly(at[b->corners[t][2]]);
        nearest_on(place, p, q, r, share);
        struct vec way = minus(plus(plus(times(p, share[0]), times(q, share[1])), times(r, share[2])), place);
        double far = long_is(way);
        if (far >= n->far) continue;
        *n = (struct nearest){ t, { share[0], share[1], share[2] }, far, way };
    }
    if (n->triangle < 0) return false;
    n->way = unit_vec(n->way);
    return true;
}

/* ---- Straight ahead ---- */

/* She is looked at from the front: the triangles over each cell of a grid. The grid is made only once a place lies within her bounds. */
static const double CELL = 0.02;             /* m */
struct over { int triangle, next; };
struct look_ahead {
    const struct drawn_body *body;
    struct ahead_of of;
    struct vec *flat, low, high;             /* the points: x aside, y up and z ahead */
    int wide, tall, cells, *cell, over_count, over_room;
    struct over *over;
    bool has_grid;
};

struct look_ahead *look_ahead_begin(const struct drawn_body *b)
{
    struct look_ahead *l = room_for(1, sizeof *l);
    l->body = b;
    l->flat = room_for(b->skin.count, sizeof *l->flat);
    return l;
}
void look_ahead_end(struct look_ahead *l)
{
    if (!l) return;
    free(l->flat);
    free(l->cell);
    free(l->over);
    free(l);
}

static struct vec seen_flat(const struct ahead_of *of, struct vec place)
{
    struct vec way = minus(place, of->middle);
    return (struct vec){ inner(way, of->aside), inner(way, of->up), inner(way, of->ahead) };
}
static struct vec less_of(struct vec a, struct vec b) { return (struct vec){ fmin(a.x, b.x), fmin(a.y, b.y), fmin(a.z, b.z) }; }
static struct vec more_of(struct vec a, struct vec b) { return (struct vec){ fmax(a.x, b.x), fmax(a.y, b.y), fmax(a.z, b.z) }; }

void look_ahead_from(struct look_ahead *l, const struct vector *at, const struct ahead_of *of)
{
    l->of = *of;
    l->has_grid = false;
    l->low = (struct vec){ INFINITY, INFINITY, INFINITY };
    l->high = times(l->low, -1);
    for (int i = 0; i < l->body->skin.count; i++) {
        l->flat[i] = seen_flat(of, exactly(at[i]));
        l->low = less_of(l->low, l->flat[i]);
        l->high = more_of(l->high, l->flat[i]);
    }
}

static int cell_of(double at, double from) { return (int)((at - from) / CELL); }

static struct over *roomier(struct over *had, int *room)    /* twice as much */
{
    enum { AT_FIRST = 4096 };
    struct over *now = room_for(*room ? 2 * (size_t)*room : AT_FIRST, sizeof *now);
    if (*room) memcpy(now, had, *room * sizeof *now);
    free(had);
    *room = *room ? 2 * *room : AT_FIRST;
    return now;
}

static void make_grid(struct look_ahead *l)
{
    l->wide = cell_of(l->high.x, l->low.x) + 1;
    l->tall = cell_of(l->high.y, l->low.y) + 1;
    if (l->wide * l->tall > l->cells) { free(l->cell); l->cells = l->wide * l->tall; l->cell = room_for(l->cells, sizeof *l->cell); }
    for (int i = 0; i < l->wide * l->tall; i++) l->cell[i] = -1;
    l->over_count = 0;
    for (int t = 0; t < l->body->count; t++) {
        const int *corner = l->body->corners[t];
        struct vec a = l->flat[corner[0]], b = l->flat[corner[1]], c = l->flat[corner[2]], from = less_of(less_of(a, b), c), to = more_of(more_of(a, b), c);
        for (int y = cell_of(from.y, l->low.y); y <= cell_of(to.y, l->low.y); y++) for (int x = cell_of(from.x, l->low.x); x <= cell_of(to.x, l->low.x); x++) {
            int *head = &l->cell[y * l->wide + x];
            if (l->over_count == l->over_room) l->over = roomier(l->over, &l->over_room);
            l->over[l->over_count] = (struct over){ t, *head };
            *head = l->over_count++;
        }
    }
    l->has_grid = true;
}

bool look_ahead_is_in(struct look_ahead *l, struct vec place)
{
    struct vec p = seen_flat(&l->of, place);
    if (!(p.x > l->low.x && p.y > l->low.y && p.z > l->low.z && p.x < l->high.x && p.y < l->high.y && p.z < l->high.z)) return false;
    if (!l->has_grid) make_grid(l);
    int comes_out = 0;
    for (int i = l->cell[cell_of(p.y, l->low.y) * l->wide + cell_of(p.x, l->low.x)]; i >= 0; i = l->over[i].next) {
        const int *corner = l->body->corners[l->over[i].triangle];
        struct vec a = minus(l->flat[corner[0]], p), b = minus(l->flat[corner[1]], p), c = minus(l->flat[corner[2]], p);
        double u = b.x * c.y - b.y * c.x, v = c.x * a.y - c.y * a.x, w = a.x * b.y - a.y * b.x, all = u + v + w;
        bool hits = (u >= 0 && v >= 0 && w >= 0) || (u <= 0 && v <= 0 && w <= 0);
        if (hits && all != 0 && (u * a.z + v * b.z + w * c.z) / all > 0) comes_out += all > 0 ? 1 : -1;
    }
    return comes_out > 0;
}
