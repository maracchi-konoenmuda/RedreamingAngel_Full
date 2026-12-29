/* unfold.c: opens the cells of the cage that her bones have turned inside out or pressed flat, where the drawn skin itself folds: between and under her breasts, in an armpit; and those that are let down too far.
 * In:     the nodes as she was built, and as her bones carry them in a frame; and how far they go then
 * Out:    the same, with no cell smaller than a share of what it was; and how much of their volume the cells keep
 * Test:   tests/4_press/test_cage.c
 *
 * Each small tetrahedron that is too small gets as large as it has to be by the shortest ways of its four corners, one after another, and all again until none is too small. It goes by the frame alone, and
 * as the ways are the shorter the less is missing, the nodes go smoothly from frame to frame; where nothing folds, nothing moves.
 *
 * drawn.c lets columns down by themselves, beside others that stay. In flesh that is pressed flat already, and leans, that turns cells inside out. These are opened in the same way, mostly by what lies
 * between her ribs and the outermost layer: that one is what is seen, and has just been let down as far as it has to be. */
#include "unfold.h"
#include "memory.h"
#include <stdlib.h>

static const double LEAST_LEFT = 0.25;                       /* of its volume as she was built. The flesh presses it together further, and needs room for that */
static const double MAY_LACK = 0.02;                         /* less than that is still missing: then it is enough */
enum { ROUNDS = 200 };                                       /* at most; a frame takes 2 to 3 ms in all */
static const double LEAST_OPEN = 0.05;                       /* of its volume at rest: so much flesh that is let down keeps. That which an arm presses has some 0.08 at the least, by itself, and is left alone */
static const double OUTERMOST_YIELDS = 0.1;                  /* of what others do: so what is drawn stays out of the arm. With 0 some cells right under it cannot be opened */

struct small_cells { int nodes, outermost, count; struct small_cell { int nodes[4]; double was; } *of; };    /* was: six times its volume, below 0 as places are left-handed */

static struct vec at_node(const float (*nodes)[3], int n) { return vec_of_floats(nodes[n]); }
static double six_times(const float (*nodes)[3], const int n[4])
{
    const struct vec a = at_node(nodes, n[0]);
    return inner(minus(at_node(nodes, n[1]), a), across(minus(at_node(nodes, n[2]), a), minus(at_node(nodes, n[3]), a)));
}

struct small_cells *small_cells_take(struct cage_size size, const float (*built)[3])
{
    static const int BETWEEN[6][2] = { { 1, 3 }, { 1, 5 }, { 2, 3 }, { 2, 6 }, { 4, 5 }, { 4, 6 } };    /* corners, x + 2 y + 4 z: each goes from the first one, 0, by these two to the last one, 7, as in the solver */
    struct small_cells *s = room_for(1, sizeof *s);
    s->nodes = cage_nodes(size), s->outermost = s->nodes - size.wide * size.high;
    s->of = room_for((size_t)s->nodes * 6, sizeof *s->of);
    for (int z = 0; z + 1 < size.deep; z++) for (int y = 0; y + 1 < size.high; y++) for (int x = 0; x + 1 < size.wide; x++) for (int k = 0; k < 6; k++) {
        struct small_cell *c = &s->of[s->count++];
        for (int i = 0; i < 4; i++) {
            const int corner = i == 0 ? 0 : i == 3 ? 7 : BETWEEN[k][i - 1];
            c->nodes[i] = cage_node(size, x + (corner & 1), y + (corner >> 1 & 1), z + (corner >> 2));
        }
        c->was = six_times(built, c->nodes);
    }
    return s;
}
void small_cells_free(struct small_cells *s)
{
    if (!s) return;
    free(s->of);
    free(s);
}

static void push(float node[3], struct vec way, double by) { node[0] += (float)(way.x * by), node[1] += (float)(way.y * by), node[2] += (float)(way.z * by); }

void unfold(const struct small_cells *s, float (*nodes)[3])
{
    for (int round = 0; round < ROUNDS; round++) {
        double most = 0;                                     /* that was missing */
        for (int i = 0; i < s->count; i++) {
            const struct small_cell *c = &s->of[i];
            const struct vec a = at_node(nodes, c->nodes[0]), u = minus(at_node(nodes, c->nodes[1]), a), v = minus(at_node(nodes, c->nodes[2]), a), w = minus(at_node(nodes, c->nodes[3]), a);
            const struct vec by_u = across(v, w), by_v = across(w, u), by_w = across(u, v), by_a = times(plus(plus(by_u, by_v), by_w), -1);    /* how its size changes as each corner goes */
            const double missing = LEAST_LEFT - inner(u, by_u) / c->was, all = inner(by_a, by_a) + inner(by_u, by_u) + inner(by_v, by_v) + inner(by_w, by_w);
            if (missing <= 0 || all == 0) continue;
            most = fmax(most, missing);
            const double by = missing * c->was / all;
            push(nodes[c->nodes[0]], by_a, by), push(nodes[c->nodes[1]], by_u, by), push(nodes[c->nodes[2]], by_v, by), push(nodes[c->nodes[3]], by_w, by);
        }
        if (most < MAY_LACK) return;
    }
}

/* ---- Of flesh that is let down ---- */

static bool is_cell(double six_at_rest) { return fabs(six_at_rest) > 6 * CELL_LEAST; }    /* the solver knows no smaller ones either */
static struct vec node_is(const float (*rest)[3], const float (*goes)[3], int n) { return plus(vec_of_floats(rest[n]), vec_of_floats(goes[n])); }

void keep_open(const struct small_cells *s, const float (*rest)[3], const float *soft, float (*goes)[3])
{
    bool *stirs = room_for(s->nodes, sizeof *stirs);         /* nodes that were pushed: only cells beside these are looked at again */
    for (int round = 0; round < ROUNDS; round++) {
        double most = 0;
        for (int i = 0; i < s->count; i++) {
            const int *n = s->of[i].nodes;
            if (round && !stirs[n[0]] && !stirs[n[1]] && !stirs[n[2]] && !stirs[n[3]]) continue;
            const struct vec a = node_is(rest, goes, n[0]), u = minus(node_is(rest, goes, n[1]), a), v = minus(node_is(rest, goes, n[2]), a), w = minus(node_is(rest, goes, n[3]), a);
            struct vec by[4] = { { 0 }, across(v, w), across(w, u), across(u, v) };
            const double was = six_times(rest, n), missing = LEAST_OPEN - inner(u, by[1]) / was;
            double yields[4], all = 0;
            if (!is_cell(was) || missing <= 0) continue;
            by[0] = times(plus(plus(by[1], by[2]), by[3]), -1);
            for (int k = 0; k < 4; k++) yields[k] = soft[n[k]] <= 0 ? 0 : n[k] >= s->outermost ? OUTERMOST_YIELDS : 1, all += yields[k] * inner(by[k], by[k]);
            if (all == 0) continue;
            most = fmax(most, missing);
            for (int k = 0; k < 4; k++) if (yields[k] > 0) push(goes[n[k]], by[k], yields[k] * missing * was / all), stirs[n[k]] = true;
        }
        if (most < MAY_LACK) break;
    }
    free(stirs);
}

struct cells_told cells_are(const struct small_cells *s, const float (*rest)[3], const float *soft, const float (*goes)[3])
{
    double at_rest = 0, all = 0, smallest = 1;
    for (int i = 0; i < s->count; i++) {
        const int *n = s->of[i].nodes;
        const struct vec a = node_is(rest, goes, n[0]);
        const double was = six_times(rest, n), is = inner(minus(node_is(rest, goes, n[1]), a), across(minus(node_is(rest, goes, n[2]), a), minus(node_is(rest, goes, n[3]), a))) / was;
        if (!is_cell(was) || (soft[n[0]] <= 0 && soft[n[1]] <= 0 && soft[n[2]] <= 0 && soft[n[3]] <= 0)) continue;
        smallest = fmin(smallest, is), at_rest += fabs(was), all += is * fabs(was);
    }
    return (struct cells_told){ at_rest > 0 ? (float)(all / at_rest) : 1, (float)smallest };
}
