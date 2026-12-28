/* near.c: finds the triangle of a surface that is nearest to a place, by a tree of boxes round its triangles, while the surface goes from one frame to the next.
 * In:     a surface, and where it is in two frames
 * Out:    the nearest triangle, and where on it
 * Test:   tests/3_swing/test_near.c
 *
 * Which triangles lie side by side is found out once, as skin and clothes hold together; from frame to frame only the boxes go along. */
#include "near.h"
#include "held_off.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

enum { IN_A_LEAF = 4, MOST_DEEP = 40 };              /* triangles: with fewer there are more boxes to go along in each frame, with more there is more to look at; and nodes that wait to be looked at: a tree cut in halves is never deeper than some 20 */

struct box { struct vector low, high; };             /* in floats, as the points are, so it is exact */
struct node { struct box box; int first, count, other; };    /* its triangles, in the order of the tree. Its one half is the next node, the other half that one; 0: it is a leaf */
struct near_tree {
    const struct surface *s;
    const struct surface_at *from, *to;
    int node_count, needle_count, *those, *needles;  /* those: the triangles in the order of the tree */
    struct node *nodes;
    struct box *boxes;                               /* round each of these, in both frames */
};

struct near_tree *near_begin(const struct surface *s)
{
    struct near_tree *n = room_for(1, sizeof *n);
    n->s = s;
    n->those = room_for(s->body.count, sizeof *n->those);
    n->needles = room_for(s->body.count, sizeof *n->needles);
    n->boxes = room_for(s->body.count, sizeof *n->boxes);
    n->nodes = room_for(2 * (size_t)s->body.count, sizeof *n->nodes);
    return n;
}
void near_end(struct near_tree *n)
{
    if (!n) return;
    free(n->those);
    free(n->needles);
    free(n->boxes);
    free(n->nodes);
    free(n);
}

/* ---- Which lie side by side ---- */

struct in_row { float at[3]; int triangle; };        /* the sum of its corners */
static __declspec(thread) int axis;                  /* qsort's function gets nothing else to go by */
static int by_place(const void *a, const void *b)
{
    const struct in_row *x = a, *y = b;
    return x->at[axis] != y->at[axis] ? (x->at[axis] < y->at[axis] ? -1 : 1) : x->triangle - y->triangle;
}

static void cut_in_halves(struct near_tree *n, struct in_row *row, int first, int count)
{
    int is = n->node_count++;
    n->nodes[is] = (struct node){ .first = first, .count = count };
    if (count <= IN_A_LEAF) return;
    float low[3] = { INFINITY, INFINITY, INFINITY }, high[3] = { -INFINITY, -INFINITY, -INFINITY };
    for (int i = first; i < first + count; i++) for (int k = 0; k < 3; k++) { low[k] = fminf(low[k], row[i].at[k]); high[k] = fmaxf(high[k], row[i].at[k]); }
    axis = 0;
    for (int k = 1; k < 3; k++) if (high[k] - low[k] > high[axis] - low[axis]) axis = k;
    qsort(row + first, count, sizeof *row, by_place);
    cut_in_halves(n, row, first, count / 2);
    n->nodes[is].other = n->node_count;
    cut_in_halves(n, row, first + count / 2, count - count / 2);
}
static void make_tree(struct near_tree *n)
{
    int count = n->s->body.count;
    struct in_row *row = room_for(count, sizeof *row);
    for (int t = 0; t < count; t++) {
        const int *k = n->s->body.corners[t];
        struct vector a = n->from->points[k[0]], b = n->from->points[k[1]], c = n->from->points[k[2]];
        row[t] = (struct in_row){ { a.x + b.x + c.x, a.y + b.y + c.y, a.z + b.z + c.z }, t };
    }
    cut_in_halves(n, row, 0, count);
    for (int t = 0; t < count; t++) n->those[t] = row[t].triangle;
    free(row);
}

/* ---- The boxes, in two frames ---- */

static float least(float a, float b) { return a < b ? a : b; }
static float most(float a, float b) { return a > b ? a : b; }
static struct box round_both(struct box a, struct box b)
{
    return (struct box){ { least(a.low.x, b.low.x), least(a.low.y, b.low.y), least(a.low.z, b.low.z) }, { most(a.high.x, b.high.x), most(a.high.y, b.high.y), most(a.high.z, b.high.z) } };
}
static struct box round_triangle(const struct vector *points, const int *k)
{
    struct box a = { points[k[0]], points[k[0]] }, b = { points[k[1]], points[k[1]] }, c = { points[k[2]], points[k[2]] };
    return round_both(round_both(a, b), c);
}
/* One that is a needle only on the way between two frames is not known for one, and could be passed over. That does no harm: only C asks for places between frames, and gives the same each time. */
static bool needle_in(const struct vector *points, const int *k) { return is_needle(exactly(points[k[0]]), exactly(points[k[1]]), exactly(points[k[2]]), FURTHEST_ASKED); }

void near_from(struct near_tree *n, const struct surface_at *from, const struct surface_at *to)
{
    n->from = from;
    n->to = to;
    n->needle_count = 0;
    if (!n->s->body.count) return;
    if (!n->node_count) make_tree(n);
    for (int i = 0; i < n->s->body.count; i++) {
        const int *k = n->s->body.corners[n->those[i]];
        n->boxes[i] = round_triangle(from->points, k);
        if (to != from) n->boxes[i] = round_both(n->boxes[i], round_triangle(to->points, k));
        if (needle_in(from->points, k) || (to != from && needle_in(to->points, k))) n->needles[n->needle_count++] = n->those[i];
    }
    for (int i = n->node_count - 1; i >= 0; i--) {
        struct node *is = &n->nodes[i];
        is->box = is->other ? round_both(n->nodes[i + 1].box, n->nodes[is->other].box) : n->boxes[is->first];
        for (int t = is->first + 1; !is->other && t < is->first + is->count; t++) is->box = round_both(is->box, n->boxes[t]);
    }
}

/* ---- The nearest ---- */

static double off_by(double at, float low, float high) { return at < low ? low - at : at > high ? at - high : 0; }
static double beyond(struct vec place, const struct box *b)    /* m2: at least so far, squared, is it from there to what is in the box */
{
    double x = off_by(place.x, b->low.x, b->high.x), y = off_by(place.y, b->low.y, b->high.y), z = off_by(place.z, b->low.z, b->high.z);
    return x * x + y * y + z * z;
}
static double limit_for(double best) { return (best + MAY_BE_OFF) * (best + MAY_BE_OFF); }

static struct vec corner_at(const struct near_tree *n, int t, int corner, double part)
{
    int k = n->s->body.corners[t][corner];
    struct vec at = exactly(n->from->points[k]);
    return n->from == n->to ? at : mix_vecs(at, exactly(n->to->points[k]), part);
}
static struct vec_box exact_box(const struct near_tree *n, int t)
{
    const int *k = n->s->body.corners[t];
    struct box b = round_both(round_triangle(n->from->points, k), round_triangle(n->to->points, k));
    return (struct vec_box){ exactly(b.low), exactly(b.high) };
}
static void look_at(const struct near_tree *n, int t, double part, struct vec place, int hint, struct near_place *best)
{
    double share[3];
    struct vec a = corner_at(n, t, 0, part), b = corner_at(n, t, 1, part), c = corner_at(n, t, 2, part);
    on_triangle(place, a, b, c, share);
    struct vec on = spot_of_triangle(a, b, c, share);
    double far = long_is(minus(on, place));
    if (!(far <= best->far)) return;
    if (far == best->far) {
        if (best->triangle < 0 || best->triangle == hint || best->triangle == t) return;
        struct vec_box is = exact_box(n, t), other = exact_box(n, best->triangle);
        if (!is_met_first(place, exactly(n->nodes[0].box.low), &is, t, &other, best->triangle)) return;
    }
    *best = (struct near_place){ t, { share[0], share[1], share[2] }, far, on };
}

/* What is nearer is looked into first, so that most of the rest is further away than the best so far. */
bool near_find(const struct near_tree *n, double part, struct vec place, double within, int hint, struct near_place *best)
{
    struct { int node; double off; } waits[MOST_DEEP];
    int left = 0;
    *best = (struct near_place){ .triangle = -1, .far = within };
    if (!n->s->body.count) return false;
    if (hint >= 0) look_at(n, hint, part, place, hint, best);
    for (int i = 0; i < n->needle_count; i++) look_at(n, n->needles[i], part, place, hint, best);
    waits[left].node = 0, waits[left++].off = beyond(place, &n->nodes[0].box);
    while (left) {
        int is = waits[--left].node;
        const struct node *node = &n->nodes[is];
        if (waits[left].off > limit_for(best->far)) continue;
        if (!node->other) {
            for (int i = node->first; i < node->first + node->count; i++) if (n->those[i] != hint && beyond(place, &n->boxes[i]) <= limit_for(best->far)) look_at(n, n->those[i], part, place, hint, best);
            continue;
        }
        double one = beyond(place, &n->nodes[is + 1].box), other = beyond(place, &n->nodes[node->other].box);
        bool one_first = one <= other;
        waits[left].node = one_first ? node->other : is + 1, waits[left++].off = one_first ? other : one;
        waits[left].node = one_first ? is + 1 : node->other, waits[left++].off = one_first ? one : other;
    }
    return best->triangle >= 0;
}
