/* near.c: finds the triangle of a surface that is nearest to a place, by a grid, while the surface goes from one frame to the next.
 * In:     a surface, and where it is in two frames
 * Out:    the nearest triangle, and where on it
 * Test:   tests/3_swing/test_hair.c */
#include "near.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double CELL = 0.02;                     /* m; about as large as a triangle, so that few lie in one cell */

struct box { struct vec low, high; };                /* round a triangle, in both frames */
struct near_grid {
    const struct surface *s;
    const struct surface_at *from, *to;
    struct box *boxes, all;
    int size[3], cell_room, *starts, those_room, *those;    /* starts: of each cell, and behind the last one, where its triangles begin in those */
};
struct looks { int now, *looked; };                  /* of each triangle: at which look it was looked at last, as it may lie in several cells */

static struct vec exactly(struct vector v) { return (struct vec){ v.x, v.y, v.z }; }
static struct vec less_of(struct vec a, struct vec b) { return (struct vec){ fmin(a.x, b.x), fmin(a.y, b.y), fmin(a.z, b.z) }; }
static struct vec more_of(struct vec a, struct vec b) { return (struct vec){ fmax(a.x, b.x), fmax(a.y, b.y), fmax(a.z, b.z) }; }
static void widen(struct box *b, struct vec p) { b->low = less_of(b->low, p); b->high = more_of(b->high, p); }
static struct box nothing(void) { return (struct box){ { INFINITY, INFINITY, INFINITY }, { -INFINITY, -INFINITY, -INFINITY } }; }

struct near_grid *near_begin(const struct surface *s)
{
    struct near_grid *n = room_for(1, sizeof *n);
    n->s = s;
    n->boxes = room_for(s->body.count, sizeof *n->boxes);
    return n;
}
void near_end(struct near_grid *n)
{
    if (!n) return;
    free(n->boxes);
    free(n->starts);
    free(n->those);
    free(n);
}

struct looks *looks_begin(const struct surface *s)
{
    struct looks *l = room_for(1, sizeof *l);
    l->looked = room_for(s->body.count, sizeof *l->looked);
    return l;
}
void looks_end(struct looks *l)
{
    if (!l) return;
    free(l->looked);
    free(l);
}

struct cells { int from[3], to[3]; };                /* the last ones too */
static int cell_at(double at, double low) { return (int)floor((at - low) / CELL); }
static struct cells cells_of(const struct near_grid *n, const struct box *b)
{
    return (struct cells){ { cell_at(b->low.x, n->all.low.x), cell_at(b->low.y, n->all.low.y), cell_at(b->low.z, n->all.low.z) },
                           { cell_at(b->high.x, n->all.low.x), cell_at(b->high.y, n->all.low.y), cell_at(b->high.z, n->all.low.z) } };
}
static int number_of(const struct near_grid *n, int x, int y, int z) { return (z * n->size[1] + y) * n->size[0] + x; }

/* First how many lie in each cell, then where those of each begin, and then they are put there. */
static void fill(struct near_grid *n, bool put)
{
    for (int t = 0; t < n->s->body.count; t++) {
        struct cells c = cells_of(n, &n->boxes[t]);
        for (int z = c.from[2]; z <= c.to[2]; z++) for (int y = c.from[1]; y <= c.to[1]; y++) for (int x = c.from[0]; x <= c.to[0]; x++) {
            int *start = &n->starts[number_of(n, x, y, z)];
            if (put) n->those[--*start] = t; else ++*start;
        }
    }
}

static int *room_at_least(int *had, int *room, int count)
{
    if (count <= *room) return had;
    free(had);
    *room = count + count / 4;
    return room_for(*room, sizeof *had);
}

void near_from(struct near_grid *n, const struct surface_at *from, const struct surface_at *to)
{
    n->from = from;
    n->to = to;
    n->all = nothing();
    for (int t = 0; t < n->s->body.count; t++) {
        struct box b = nothing();
        for (int k = 0; k < 3; k++) { int corner = n->s->body.corners[t][k]; widen(&b, exactly(from->points[corner])); widen(&b, exactly(to->points[corner])); }
        n->boxes[t] = b;
        widen(&n->all, b.low);
        widen(&n->all, b.high);
    }
    if (!n->s->body.count) return;
    struct cells all = cells_of(n, &n->all);
    for (int k = 0; k < 3; k++) n->size[k] = all.to[k] + 1;
    int cells = n->size[0] * n->size[1] * n->size[2];
    n->starts = room_at_least(n->starts, &n->cell_room, cells + 1);
    memset(n->starts, 0, (cells + 1) * sizeof *n->starts);
    fill(n, false);
    for (int i = 1; i <= cells; i++) n->starts[i] += n->starts[i - 1];    /* where each one ends; as they are put there, that goes back to where it begins */
    n->those = room_at_least(n->those, &n->those_room, n->starts[cells]);
    fill(n, true);
}

static double beyond(struct vec place, const struct box *b)    /* m2: at least so far, squared, is it from there to what is in the box */
{
    struct vec off = { fmax(fmax(b->low.x - place.x, place.x - b->high.x), 0), fmax(fmax(b->low.y - place.y, place.y - b->high.y), 0), fmax(fmax(b->low.z - place.z, place.z - b->high.z), 0) };
    return inner(off, off);
}

static void look_at(const struct near_grid *n, struct looks *l, int t, double part, struct vec place, struct near_place *best)
{
    struct vec at[3];
    double share[3];
    if (l->looked[t] == l->now) return;
    l->looked[t] = l->now;
    if (beyond(place, &n->boxes[t]) >= best->far * best->far) return;
    for (int k = 0; k < 3; k++) { int corner = n->s->body.corners[t][k]; at[k] = mix_vecs(exactly(n->from->points[corner]), exactly(n->to->points[corner]), part); }
    drawn_body_on_triangle(place, at[0], at[1], at[2], share);
    struct vec on = plus(plus(times(at[0], share[0]), times(at[1], share[1])), times(at[2], share[2]));
    double far = long_is(minus(on, place));
    if (far < best->far) *best = (struct near_place){ t, { share[0], share[1], share[2] }, far, on };
}

/* From the cell that it is in outwards, ring by ring, until all that is further out is further away than the best so far. */
bool near_find(const struct near_grid *n, struct looks *l, double part, struct vec place, double within, int hint, struct near_place *best)
{
    *best = (struct near_place){ .triangle = -1, .far = within };
    if (!n->s->body.count || beyond(place, &n->all) >= within * within) return false;
    int is[3] = { cell_at(place.x, n->all.low.x), cell_at(place.y, n->all.low.y), cell_at(place.z, n->all.low.z) };
    l->now++;
    if (hint >= 0) look_at(n, l, hint, part, place, best);
    for (int ring = 0; (ring - 1) * CELL < best->far; ring++) {
        for (int z = max(is[2] - ring, 0); z <= min(is[2] + ring, n->size[2] - 1); z++) for (int y = max(is[1] - ring, 0); y <= min(is[1] + ring, n->size[1] - 1); y++) {
            bool side = abs(z - is[2]) == ring || abs(y - is[1]) == ring;
            for (int x = is[0] - ring; x <= is[0] + ring; x += side || !ring ? 1 : 2 * ring) {
                if (x < 0 || x >= n->size[0]) continue;
                int cell = number_of(n, x, y, z);
                for (int i = n->starts[cell]; i < n->starts[cell + 1]; i++) look_at(n, l, n->those[i], part, place, best);
            }
        }
    }
    return best->triangle >= 0;
}
