/* cage.c: the cage round a dancer's chest in a frame, no cell of it turned inside out; and whether an arm is near it then.
 * In:     the cage as it was laid (src/shared/soft_cage.h); where her bones are in a frame
 * Out:    where its nodes and the points of her arms are in that frame
 * Test:   tests/4_press/test_cage.c */
#include "cage.h"
#include "both_ways.h"
#include "memory.h"
#include "soft_cage.h"
#include "unfold.h"
#include <stdlib.h>

static const float COULD_PRESS = 0.01f;                      /* m from the outermost layer: from there on a stretch is worked out, so that an arm that comes slowly is met before it touches. One that comes faster is in her in the first frame, which flesh_start is for */
static const float GIVES = 0.02f;                            /* of 1; an arm that is only by what is less soft presses nothing: there the cage ends */

struct cage_inside { struct soft_cage laid; struct small_cells *cells; };

bool cage_begin(struct cage *c, const struct character *her)
{
    struct soft_cage laid;
    *c = (struct cage){ .her = her, .trunk = -1 };
    if (!soft_cage_lay(&laid, her)) return false;
    c->inside = room_for(1, sizeof *c->inside);
    *c->inside = (struct cage_inside){ laid, small_cells_take(laid.size, laid.built) };
    c->trunk = laid.trunk, c->points = laid.points, c->point_count = laid.point_count;
    c->flesh = (struct flesh_of){ laid.size, laid.soft, laid.arms.points.count, laid.arms.triangle_count, laid.arms.triangles };
    return true;
}
void cage_free(struct cage *c)
{
    if (!c->inside) return;
    soft_cage_free(&c->inside->laid);
    small_cells_free(c->inside->cells);
    free(c->inside);
    *c = (struct cage){ .trunk = -1 };
}

void cage_place(const struct cage *c, const struct matrix *places, float (*rest)[3], float (*arms)[3])
{
    struct matrix *seen = seen_from(c->her, places, c->trunk);
    carried_place(&c->inside->laid.nodes, seen, rest);
    unfold(c->inside->cells, rest);
    carried_place(&c->inside->laid.arms.points, seen, arms);
    free(seen);
}
const struct soft_cage *cage_laid(const struct cage *c) { return &c->inside->laid; }
const char *cage_arm_bone(const struct cage *c, int arm_point) { return arms_bone(&c->inside->laid.arms, c->her, arm_point); }

/* ---- Whether an arm is near ---- */

struct box { float low[3], high[3]; };
static void box_take(struct box *b, const float at[3])
{
    for (int i = 0; i < 3; i++) b->low[i] = fminf(b->low[i], at[i]), b->high[i] = fmaxf(b->high[i], at[i]);
}
static const struct box NO_BOX = { { INFINITY, INFINITY, INFINITY }, { -INFINITY, -INFINITY, -INFINITY } };
static bool boxes_meet(const struct box *a, const struct box *b, float off)
{
    for (int i = 0; i < 3; i++) if (a->low[i] > b->high[i] + off || b->low[i] > a->high[i] + off) return false;
    return true;
}
static struct vec vec_at(const float *at) { return vec_is(at[0], at[1], at[2]); }

/* How near two triangles are: the nearest of the corners of each to the other, and 0 if an edge of one goes through the other. Two edges that cross in the air may be nearer by a little. */
static bool triangles_near(const struct vec a[3], const struct vec b[3], double off)
{
    double share[3];
    for (int i = 0; i < 3; i++) if (long_is(way_to_triangle(a[i], b[0], b[1], b[2], share)) < off || long_is(way_to_triangle(b[i], a[0], a[1], a[2], share)) < off) return true;
    for (int turn = 0; turn < 2; turn++) {
        const struct vec *t = turn ? a : b, *e = turn ? b : a, out = across(minus(t[1], t[0]), minus(t[2], t[0]));
        for (int i = 0; i < 3; i++) {
            const struct vec from = e[i], to = e[(i + 1) % 3];
            const double before = inner(out, minus(from, t[0])), after = inner(out, minus(to, t[0]));
            if (before * after >= 0) continue;
            const struct vec at = plus_times(from, minus(to, from), before / (before - after));
            if (long_is(way_to_triangle(at, t[0], t[1], t[2], share)) < off) return true;
        }
    }
    return false;
}

/* A square of four nodes; whether anything may press there. */
static bool square_nodes(const struct cage *c, int x, int y, int z, int n[4])
{
    const struct cage_size s = c->flesh.size;
    const float *soft = &c->flesh.soft[cage_node(s, x, y, s.deep - 1)];    /* over it, on the outermost layer */
    for (int i = 0; i < 4; i++) n[i] = cage_node(s, x + i % 2, y + i / 2, z);
    return fmaxf(fmaxf(soft[0], soft[1]), fmaxf(soft[s.wide], soft[s.wide + 1])) >= GIVES;
}
/* Whether a triangle of an arm is near to a square. rest: of all nodes */
static bool square_is_near(const float (*rest)[3], const int n[4], const struct vec corners[3])
{
    const struct vec at[4] = { vec_at(rest[n[0]]), vec_at(rest[n[1]]), vec_at(rest[n[2]]), vec_at(rest[n[3]]) };
    return triangles_near(corners, (struct vec[3]){ at[0], at[3], at[1] }, COULD_PRESS) || triangles_near(corners, (struct vec[3]){ at[0], at[3], at[2] }, COULD_PRESS);
}

/* Every layer is asked, from the outermost in: an arm may lie in her wholly. */
bool cage_is_touched(const struct cage *c, const float (*rest)[3], const float (*arms)[3])
{
    const struct cage_size s = c->flesh.size;
    const int rows = s.deep * (s.high - 1);
    struct box all = NO_BOX, *of_row = room_for(rows, sizeof *of_row);
    bool touched = false;
    int n[4];
    for (int r = 0; r < rows; r++) {
        of_row[r] = NO_BOX;
        for (int x = 0; x + 1 < s.wide; x++) if (square_nodes(c, x, r % (s.high - 1), s.deep - 1 - r / (s.high - 1), n)) for (int i = 0; i < 4; i++) box_take(&of_row[r], rest[n[i]]);
        if (of_row[r].low[0] <= of_row[r].high[0]) box_take(&all, of_row[r].low), box_take(&all, of_row[r].high);
    }
    for (int t = 0; t < c->flesh.arm_triangles && !touched; t++) {
        const int *of = c->flesh.arm_corners[t];
        const struct vec corners[3] = { vec_at(arms[of[0]]), vec_at(arms[of[1]]), vec_at(arms[of[2]]) };
        struct box arm = NO_BOX;
        for (int i = 0; i < 3; i++) box_take(&arm, arms[of[i]]);
        if (!boxes_meet(&arm, &all, COULD_PRESS)) continue;
        for (int r = 0; r < rows && !touched; r++) {
            if (!boxes_meet(&arm, &of_row[r], COULD_PRESS)) continue;
            for (int x = 0; x + 1 < s.wide && !touched; x++) {
                struct box square = NO_BOX;
                if (!square_nodes(c, x, r % (s.high - 1), s.deep - 1 - r / (s.high - 1), n)) continue;
                for (int i = 0; i < 4; i++) box_take(&square, rest[n[i]]);
                touched = boxes_meet(&arm, &square, COULD_PRESS) && square_is_near(rest, n, corners);
            }
        }
    }
    free(of_row);
    return touched;
}
