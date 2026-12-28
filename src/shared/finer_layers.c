/* finer_layers.c: keeps what lies close under something else from being bent out through it: a lining, the skin under a pattern, the hair under a clasp.
 * In:     her triangles, and how their edges leave their corners
 * Out:    which triangles have to stay flat, so that what was in front stays in front
 * Test:   tests/shared/test_finer.c
 *
 * It looks at her as she is built. What lies close over something else is carried by the same bones, so it stays so in the dance. */
#include "finer_inside.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

static const float LEFT_OF_GAP = 0.5f;       /* so much of the gap between two sheets has to be left */
static const float ENOUGH_GAP = 0.0003f;     /* m; as much is enough, however wide it was. The points looked at are up to a fourth of an edge apart, and in between it may be less */
static const float NO_GAP = 1e-6f;           /* m; the two lie on each other, and neither is in front */
static const float BESIDE = 0.02f;           /* so far beside a triangle, as a share of it, a point still counts as over it */

enum { SAMPLES = (FINER_CUTS + 1) * (FINER_CUTS + 2) / 2 };
struct share { float u, v; };
/* A point of one triangle that lies over or under another; gap: along the way out of the other, how far. */
struct meeting { uint32_t piece, other; struct share at, below; float gap; };
struct meetings { struct meeting *of; size_t count, room; };

static struct f3 as_f3(struct vector v) { return f3_is(v.x, v.y, v.z); }

static struct f3 flat_at(const struct finer_work *w, uint32_t piece, struct share s)
{
    const struct vector *at[3];
    for (int k = 0; k < 3; k++) at[k] = &w->vertex[w->piece[piece].corner[k]]->position;
    return f3_mix(f3_mix(as_f3(*at[0]), s.u, as_f3(*at[1]), s.v), 1, as_f3(*at[2]), 1 - s.u - s.v);
}

static struct f3 bent_at_share(const struct finer_work *w, uint32_t piece, struct share s)
{
    const struct piece *p = &w->piece[piece];
    const struct round_triangle *t = &w->to->parts[p->part].triangles[piece - w->first_piece[p->part]];
    struct f3 at[3], way[6];
    uint32_t kind[6];
    for (int k = 0; k < 3; k++) at[k] = as_f3(w->vertex[p->corner[k]]->position);
    for (int k = 0; k < 6; k++) { way[k] = t->end[k].way; kind[k] = t->end[k].kind; }
    return round_place(at, way, kind, s.u, s.v);
}

static struct share sample(int n)
{
    int i = 0;
    while (n > FINER_CUTS - i) n -= FINER_CUTS + 1 - i++;
    return (struct share){ (float)i / FINER_CUTS, (float)n / FINER_CUTS };
}

/* The box round a triangle, wider by as much as it bends out. */
struct box { float from[3], to[3], bends; };

static struct box *boxes_of(const struct finer_work *w)
{
    struct box *boxes = room_for(w->pieces, sizeof *boxes);
    for (uint32_t i = 0; i < w->pieces; i++) {
        struct box *b = &boxes[i];
        *b = (struct box){ { 1e9f, 1e9f, 1e9f }, { -1e9f, -1e9f, -1e9f }, 0 };
        for (int n = 0; n < SAMPLES; n++) b->bends = fmaxf(b->bends, f3_long(f3_mix(bent_at_share(w, i, sample(n)), 1, flat_at(w, i, sample(n)), -1)));
        for (int k = 0; k < 9; k++) {
            float at = (&w->vertex[w->piece[i].corner[k / 3]]->position.x)[k % 3];
            b->from[k % 3] = fminf(b->from[k % 3], at - b->bends);
            b->to[k % 3] = fmaxf(b->to[k % 3], at + b->bends);
        }
    }
    return boxes;
}

/* All boxes, sorted into the cells of a grid that they reach into. Two that touch are in one cell together at least once. */
static const float CELL = 0.02f;             /* m; about the size of a triangle */
enum { CELLS = 1 << 16 };                    /* cells far apart may share a number; that costs a look and nothing else */
struct cells { uint32_t *first, *boxes; };   /* first: of each cell where its boxes begin; one more, where all end */
static int cell_of(float at) { return (int)floorf(at / CELL); }
static uint32_t cell_number(int x, int y, int z) { return ((uint32_t)x * 73856093u ^ (uint32_t)y * 19349663u ^ (uint32_t)z * 83492791u) & (CELLS - 1); }

static struct cells sort_into_cells(const struct box *boxes, uint32_t count)
{
    struct cells c = { room_for(CELLS + 2, sizeof *c.first), NULL };
    for (int fill = 0; fill < 2; fill++) {   /* first count, then put each at its place */
        for (uint32_t i = 0; i < count; i++)
            for (int x = cell_of(boxes[i].from[0]); x <= cell_of(boxes[i].to[0]); x++)
                for (int y = cell_of(boxes[i].from[1]); y <= cell_of(boxes[i].to[1]); y++)
                    for (int z = cell_of(boxes[i].from[2]); z <= cell_of(boxes[i].to[2]); z++)
                        if (fill) c.boxes[c.first[cell_number(x, y, z) + 1]++] = i; else c.first[cell_number(x, y, z) + 2]++;
        if (fill) return c;
        for (uint32_t k = 2; k < CELLS + 2; k++) c.first[k] += c.first[k - 1];
        c.boxes = room_for(c.first[CELLS + 1], sizeof *c.boxes);
    }
    return c;
}

static bool touch(const struct finer_work *w, const struct piece *p, const struct piece *q)
{
    for (int k = 0; k < 9; k++) if (w->spot[p->corner[k / 3]] == w->spot[q->corner[k % 3]]) return true;
    return false;
}

static void add(struct meetings *all, struct meeting m)
{
    if (all->count == all->room) {
        struct meeting *larger = room_for(all->room = 2 * all->room + 1024, sizeof *larger);
        for (size_t i = 0; i < all->count; i++) larger[i] = all->of[i];
        free(all->of);
        all->of = larger;
    }
    all->of[all->count++] = m;
}

/* bend: of both together. The points of one that lie over or under the other, so close that bending could change it. If the two go through each other already, there is no order to keep. */
static void meet(const struct finer_work *w, uint32_t one, uint32_t other, float bend, struct meetings *all)
{
    const struct piece *q = &w->piece[other];
    struct f3 a = flat_at(w, other, (struct share){ 1, 0 }), b = flat_at(w, other, (struct share){ 0, 1 }), c = flat_at(w, other, (struct share){ 0, 0 });
    struct f3 ca = f3_mix(a, 1, c, -1), cb = f3_mix(b, 1, c, -1), out = as_f3(q->out);
    float aa = f3_inner(ca, ca), ab = f3_inner(ca, cb), bb = f3_inner(cb, cb), area = aa * bb - ab * ab;
    size_t before = all->count;
    bool over = false, under = false;
    for (int n = 0; n < SAMPLES && area > 0; n++) {
        struct f3 from_c = f3_mix(flat_at(w, one, sample(n)), 1, c, -1);
        float gap = f3_inner(from_c, out), x = f3_inner(from_c, ca), y = f3_inner(from_c, cb), u = (x * bb - y * ab) / area, v = (y * aa - x * ab) / area;
        over |= gap > NO_GAP;
        under |= gap < -NO_GAP;
        if (u < -BESIDE || v < -BESIDE || u + v > 1 + BESIDE || fabsf(gap) < NO_GAP || fabsf(gap) > bend + ENOUGH_GAP) continue;
        add(all, (struct meeting){ one, other, sample(n), { u, v }, gap });
    }
    if (over && under) all->count = before;
}

static struct meetings find_meetings(const struct finer_work *w)
{
    struct box *boxes = boxes_of(w);
    struct cells cells = sort_into_cells(boxes, w->pieces);
    struct meetings all = { 0 };
    for (uint32_t cell = 0; cell < CELLS; cell++)
        for (uint32_t i = cells.first[cell]; i < cells.first[cell + 1]; i++)
            for (uint32_t k = i + 1; k < cells.first[cell + 1]; k++) {
                uint32_t one = cells.boxes[i], other = cells.boxes[k];
                const struct box *a = &boxes[one], *b = &boxes[other];
                bool apart = a->bends + b->bends <= 0;
                for (int n = 0; n < 3; n++) apart |= a->from[n] > b->to[n] || b->from[n] > a->to[n];
                /* They may meet in many cells: only the first one of these counts. */
                if (apart || cell_number(cell_of(fmaxf(a->from[0], b->from[0])), cell_of(fmaxf(a->from[1], b->from[1])), cell_of(fmaxf(a->from[2], b->from[2]))) != cell) continue;
                if (one == other || w->space[w->piece[one].part] != w->space[w->piece[other].part] || touch(w, &w->piece[one], &w->piece[other])) continue;
                meet(w, one, other, a->bends + b->bends, &all);
                meet(w, other, one, a->bends + b->bends, &all);
            }
    free(boxes);
    free(cells.first);
    free(cells.boxes);
    return all;
}

/* One more look; true if anything had to be made flat. The one that comes nearer to the other stays flat, so that of a pattern on a limb the limb does, where it cannot be seen. */
static bool flatten(struct finer_work *w, const struct meetings *all)
{
    bool any = false;
    for (size_t i = 0; i < all->count; i++) {
        const struct meeting *m = &all->of[i];
        struct piece *p = &w->piece[m->piece], *q = &w->piece[m->other];
        if (p->flat && q->flat) continue;
        float side = m->gap > 0 ? 1.0f : -1.0f, least = fminf(LEFT_OF_GAP * fabsf(m->gap), ENOUGH_GAP);
        float moves = f3_inner(f3_mix(bent_at_share(w, m->piece, m->at), 1, flat_at(w, m->piece, m->at), -1), as_f3(q->out)) * side;
        float other = f3_inner(f3_mix(bent_at_share(w, m->other, m->below), 1, flat_at(w, m->other, m->below), -1), as_f3(q->out)) * side;
        if (fabsf(m->gap) + moves - other >= least) continue;
        if ((-moves > other && !p->flat) || q->flat) p->flat = true; else q->flat = true;
        any = true;
    }
    return any;
}

void finer_keep_layers(struct finer_work *w)
{
    struct meetings all = find_meetings(w);
    while (flatten(w, &all)) finer_find_ends(w);    /* each time at least one more triangle is flat, so it comes to an end */
    free(all.of);
}
