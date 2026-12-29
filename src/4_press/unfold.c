/* unfold.c: opens the cells of the cage that her bones have turned inside out or pressed flat, where the drawn skin itself folds: between and under her breasts, in an armpit.
 * In:     the nodes as she was built, and as her bones carry them in a frame
 * Out:    the same, with no cell smaller than a share of what it was
 * Test:   tests/4_press/test_cage.c
 *
 * Each small tetrahedron that is too small gets as large as it has to be by the shortest ways of its four corners, one after another, and all again until none is too small. It goes by the frame alone, and
 * as the ways are the shorter the less is missing, the nodes go smoothly from frame to frame; where nothing folds, nothing moves. */
#include "unfold.h"
#include "memory.h"
#include <stdlib.h>

static const double LEAST_LEFT = 0.25;                       /* of its volume as she was built. The flesh presses it together further, and needs room for that */
static const double MAY_LACK = 0.02;                           /* less than that is still missing: then it is enough */
enum { ROUNDS = 200 };                                       /* at most; a frame takes 2 to 3 ms in all */

struct small_cells { int count; struct small_cell { int nodes[4]; double was; } *of; };    /* was: six times its volume, below 0 as places are left-handed */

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
    s->of = room_for((size_t)cage_nodes(size) * 6, sizeof *s->of);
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
