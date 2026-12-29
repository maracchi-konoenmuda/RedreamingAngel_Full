/* drawn.c: lets the flesh down a little further where what is drawn of her would still go through an arm, as her drawn triangles are too large to follow a dent.
 * In:     the cage, where nodes and arms are in a frame, and how far the nodes go by flesh.h
 * Out:    how far each column of nodes has to go down for that, and how far the nodes go then; and how deep the arms still are in what is drawn, and where
 * Test:   tests/4_press/test_drawn.c
 *
 * Her outermost layer has a node each centimetre and lies round an arm; but some of her drawn triangles are 3 cm wide, and such a one goes straight across a dent, and through what lies in it. So each
 * drawn triangle near an arm is looked at, and where a spot of the arm is behind it, the columns of nodes that carry it are let down, by the least that does it. A column is let down evenly from its
 * outermost node to her ribs, never further than flesh gives way there, and never much further than those beside it: so nothing of this is seen as an edge. Cells that would be turned inside out by it,
 * as the flesh there is pressed flat already, are kept open by unfold.c. Each frame is looked at by itself; evened.c sees to it that nothing of it is seen as a jump. */
#include "drawn.h"
#include "both_ways.h"
#include "goes_in.h"
#include "memory.h"
#include "unfold.h"
#include "whose.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double SETTLED = 1e-5;                          /* m */
static const double GAP = 0.0005;                            /* m; so far before what is drawn an arm is to lie */
static const double STEEP = 0.2;                             /* cosine; a triangle that is seen more from its edge than that along the columns is not helped by letting these down */
static const float MOSTLY = 0.5f;                            /* of 1: a triangle is one of her trunk, or of cloth that hangs there, if each of its corners goes with that by more */
static const double LEAVES = 0.07;                           /* of its thickness: so much of a column stays, or its cells would be flat */
static const double SLOPE = 0.5;                             /* m let down for each m from one column to the next, at most */
enum { LOOKS_AGAIN = 4, TURNS = 25 };                        /* so often it is looked at what is behind what; and so often each of these spots is seen to, one after another */
enum { RUN = 16 };                                           /* triangles of an arm that are passed over together if they are far off */
enum { ACROSS = 4 };                                         /* columns round a drawn point */

struct triangle { int points[3]; };                          /* of `all` */
struct bounds { struct vec low, high; };
struct spot_behind { int triangle, arm_triangle; double on[3], deep; };    /* on: of each corner; deep: m along the columns, GAP and all */
struct drawn {
    const struct cage *c;
    struct pressed_point *all; int points_in_all;            /* the cage's points; and after them the corners beside it, which stay where they are: their share is 0 */
    struct triangle *triangles; int count;
    struct carried points;                                   /* all of them, as her bones carry them */
    struct vec (*arm)[3];                                    /* the corners of each triangle of an arm, */
    struct bounds *arm_boxes, *run_boxes;                    /* what it lies in, and what RUN of them one after another lie in */
    int runs;
    float (*carried)[3];                                     /* of each drawn point: where her bones have it, */
    struct vec *is, *out;                                    /* where it is then, and which way the column there goes, 1 long */
    double *down, *most;                                     /* of each column: how far it is let down, and may be */
    struct vec *up;                                          /* of each column: which way it goes */
    struct small_cells *cells;
};

/* ---- Begin and end ---- */

static int point_at(const struct cage *c, uint32_t part, uint32_t vertex)    /* -1 if it does not go with the cage */
{
    int low = 0, high = c->point_count;
    while (low < high) {
        const int middle = (low + high) / 2;
        const struct pressed_point *p = &c->points[middle];
        if (p->part < part || (p->part == part && p->vertex < vertex)) low = middle + 1; else high = middle;
    }
    return low < c->point_count && c->points[low].part == part && c->points[low].vertex == vertex ? low : -1;
}
static int beside(struct drawn *d, uint32_t part, uint32_t vertex)    /* a corner beside the cage, once each time it is asked for */
{
    d->all = more_room(d->all, d->points_in_all, sizeof *d->all);
    d->all[d->points_in_all] = (struct pressed_point){ .part = part, .vertex = vertex };
    return d->points_in_all++;
}
static void take_triangles(struct drawn *d, const struct sorted *s)
{
    const struct character *who = d->c->her;
    for (uint32_t i = 0; i < who->part_count; i++) {
        const struct part *part = &who->parts[i];
        for (uint32_t k = 0; part->shown && k < part->head->patches; k++) {
            if (!is_seen(s, &part->patches[k])) continue;
            for (uint32_t t = part->patches[k].first; t + 2 < part->patches[k].first + part->patches[k].count; t += 3) {
                struct triangle one = { { -1, -1, -1 } };
                bool hers = true, goes = false;
                for (int m = 0; m < 3 && hers; m++) {
                    hers = share_whose(s, part, part->indices[t + m], OF_TRUNK) + share_whose(s, part, part->indices[t + m], HANGS_ON_TRUNK) > MOSTLY;
                    one.points[m] = point_at(d->c, i, part->indices[t + m]);
                    goes = goes || one.points[m] >= 0;
                }
                if (!hers || !goes) continue;
                for (int m = 0; m < 3; m++) if (one.points[m] < 0) one.points[m] = beside(d, i, part->indices[t + m]);
                d->triangles = more_room(d->triangles, d->count, sizeof *d->triangles);
                d->triangles[d->count++] = one;
            }
        }
    }
}
static struct small_cells *cells_as_built(const struct cage *c)
{
    struct pose built;
    float (*at)[3] = room_for(cage_nodes(c->flesh.size), sizeof *at), (*arms)[3] = room_for((size_t)c->flesh.arm_points + 1, sizeof *arms);
    if (!pose_create(c->her, &built)) stop_for_memory();
    pose_take(c->her, &NOTHING_MOVES, 0, &built);
    pose_place(c->her, (struct spot){ 0 }, &built);
    cage_place(c, built.places, at, arms);
    struct small_cells *cells = small_cells_take(c->flesh.size, at);
    pose_free(&built);
    free(at), free(arms);
    return cells;
}
struct drawn *drawn_begin(const struct cage *c)
{
    struct drawn *d = room_for(1, sizeof *d);
    struct sorted s;
    const int columns = c->flesh.size.wide * c->flesh.size.high;
    d->c = c, d->cells = cells_as_built(c);
    for (int i = 0; i < c->point_count; i++) { d->all = more_room(d->all, i, sizeof *d->all); d->all[i] = c->points[i]; }    /* one by one, as more_room has to know how much room there is */
    d->points_in_all = c->point_count;
    sorted_begin(&s, c->her);
    take_triangles(d, &s);
    sorted_free(&s);
    for (int i = 0; i < d->points_in_all; i++) {
        struct pull pulls[4];
        const int count = pulls_of(&c->her->parts[d->all[i].part], d->all[i].vertex, pulls);
        carried_add(&d->points, pulls, count);
    }
    d->runs = (c->flesh.arm_triangles + RUN - 1) / RUN;
    d->arm = room_for(c->flesh.arm_triangles, sizeof *d->arm);
    d->arm_boxes = room_for(c->flesh.arm_triangles, sizeof *d->arm_boxes), d->run_boxes = room_for(d->runs, sizeof *d->run_boxes);
    d->carried = room_for(d->points_in_all, sizeof *d->carried);
    d->is = room_for(d->points_in_all, sizeof *d->is), d->out = room_for(d->points_in_all, sizeof *d->out);
    d->down = room_for(columns, sizeof *d->down), d->most = room_for(columns, sizeof *d->most), d->up = room_for(columns, sizeof *d->up);
    return d;
}
void drawn_end(struct drawn *d)
{
    if (!d) return;
    carried_free(&d->points);
    small_cells_free(d->cells);
    free(d->all), free(d->triangles), free(d->arm), free(d->arm_boxes), free(d->run_boxes), free(d->carried), free(d->is), free(d->out), free(d->down), free(d->most), free(d->up);
    free(d);
}

/* ---- Where all is ---- */

static int column_of(struct cage_size s, uint32_t cell, int corner) { return (int)cell % (s.wide * s.high) + (corner & 1) + (corner >> 1) * s.wide; }
static double share_of(const struct pressed_point *p, int corner) { return (corner & 1 ? p->on[0] : 1 - p->on[0]) * (corner >> 1 ? p->on[1] : 1 - p->on[1]); }
static double layer_of(struct cage_size s, const struct pressed_point *p) { return p->share * (p->cell / (uint32_t)(s.wide * s.high) + p->on[2]) / (s.deep - 1); }    /* 0 at her ribs, 1 outside: by how much it goes down with its columns */

static void find_columns(struct drawn *d, const float (*rest)[3], const float (*goes)[3])
{
    const struct cage_size s = d->c->flesh.size;
    const int columns = s.wide * s.high, top = columns * (s.deep - 1);
    for (int n = 0; n < columns; n++) {
        const struct vec way = minus(vec_of_floats(rest[n + top]), vec_of_floats(rest[n]));
        const double thick = long_is(way), may = fmin(thick * (1 - LEAVES), (double)d->c->flesh.soft[n + top] * FLESH_WAY);
        d->up[n] = unit_vec(way);
        d->most[n] = fmax(may + inner(vec_of_floats(goes[n + top]), d->up[n]), 0);
    }
}
static void place_points(struct drawn *d, const float (*goes)[3])
{
    const struct cage_size s = d->c->flesh.size;
    int i;
#pragma omp parallel for schedule(static)
    for (i = 0; i < d->points_in_all; i++) {
        const struct pressed_point *p = &d->all[i];
        struct vec at = vec_of_floats(d->carried[i]), out = vec_is(0, 0, 0);
        float shares[8];
        double down = 0;
        d->is[i] = at, d->out[i] = out;
        if (!(p->share > 0)) continue;
        corner_shares(p->on, shares);
        for (int k = 0; k < 8; k++) at = plus_times(at, vec_of_floats(goes[corner_node(s, p->cell, k)]), shares[k] * p->share);
        for (int k = 0; k < ACROSS; k++) { const int n = column_of(s, p->cell, k); out = plus_times(out, d->up[n], share_of(p, k)); down += share_of(p, k) * d->down[n]; }
        d->out[i] = unit_vec(out);
        d->is[i] = plus_times(at, d->out[i], -down * layer_of(s, p));
    }
}

/* ---- What is behind what ---- */

static struct bounds box_of(const struct vec v[3]) { struct bounds b; b.low = less_of(less_of(v[0], v[1]), v[2]), b.high = more_of(more_of(v[0], v[1]), v[2]); return b; }
static bool are_apart(const struct bounds *a, const struct bounds *b)
{
    return a->low.x > b->high.x || a->high.x < b->low.x || a->low.y > b->high.y || a->high.y < b->low.y || a->low.z > b->high.z || a->high.z < b->low.z;
}
static void place_arms(struct drawn *d, const float (*arms)[3])
{
    for (int t = 0; t < d->c->flesh.arm_triangles; t++) {
        for (int k = 0; k < 3; k++) d->arm[t][k] = vec_of_floats(arms[d->c->flesh.arm_corners[t][k]]);
        d->arm_boxes[t] = box_of(d->arm[t]);
        struct bounds *run = &d->run_boxes[t / RUN];
        if (t % RUN) run->low = less_of(run->low, d->arm_boxes[t].low), run->high = more_of(run->high, d->arm_boxes[t].high);
        else *run = d->arm_boxes[t];
    }
}

/* A place as a triangle sees it: how much it is over each corner, seen along the way out, and how far over it, in m along that. All of these change evenly from place to place. */
struct seen_place { double on[3], over; };
/* What of an arm's triangle is over hers, or under it: cut off along her three sides, one after another. Returns how many corners that has. */
static int cut_to_hers(struct seen_place all[2 * 3])
{
    int count = 3;
    for (int side = 0; side < 3 && count; side++) {
        struct seen_place was[2 * 3];
        const int before = count;
        memcpy(was, all, before * sizeof *was);
        count = 0;
        for (int i = 0; i < before; i++) {
            const struct seen_place *a = &was[i], *b = &was[(i + 1) % before];
            if (a->on[side] >= 0) all[count++] = *a;
            if ((a->on[side] >= 0) == (b->on[side] >= 0)) continue;
            const double by = a->on[side] / (a->on[side] - b->on[side]);
            struct seen_place *c = &all[count++];
            for (int k = 0; k < 3; k++) c->on[k] = a->on[k] + by * (b->on[k] - a->on[k]);
            c->over = a->over + by * (b->over - a->over);
        }
    }
    return count;
}
/* The spot of an arm's triangle that is deepest behind one of hers; false if none is. */
static bool is_behind(const struct vec arm[3], const struct vec hers[3], struct vec out, struct spot_behind *spot)
{
    const struct vec u = minus(hers[1], hers[0]), v = minus(hers[2], hers[0]), across_it = across(u, v);
    const double area = inner(across_it, out), faces = fabs(area) / fmax(long_is(across_it), 1e-15);
    struct seen_place all[2 * 3];                            /* each side that is cut off gives one corner more at the most */
    const struct seen_place *deepest = NULL;
    if (faces < STEEP) return false;
    for (int k = 0; k < 3; k++) {
        const struct vec from = minus(arm[k], hers[0]);
        all[k].on[1] = inner(across(from, v), out) / area, all[k].on[2] = inner(across(u, from), out) / area;
        all[k].on[0] = 1 - all[k].on[1] - all[k].on[2];
        all[k].over = inner(from, across_it) / area;
    }
    if (fmin(fmin(all[0].over, all[1].over), all[2].over) * faces > GAP) return false;
    const int count = cut_to_hers(all);
    for (int i = 0; i < count; i++) if (all[i].over * faces <= GAP && all[i].over * faces >= -DRAWN_SEES && (!deepest || all[i].over < deepest->over)) deepest = &all[i];
    if (!deepest) return false;
    memcpy(spot->on, deepest->on, sizeof spot->on);
    spot->deep = GAP / faces - deepest->over;
    return true;
}
static struct vec out_of(const struct drawn *d, const int *p) { return unit_vec(plus(plus(d->out[p[0]], d->out[p[1]]), d->out[p[2]])); }
static struct spot_behind *look_behind(const struct drawn *d, int *count)
{
    struct spot_behind *all = NULL;
    int t;
    *count = 0;
#pragma omp parallel for schedule(dynamic, 32) ordered
    for (t = 0; t < d->count; t++) {
        const int *p = d->triangles[t].points;
        const struct vec corners[3] = { d->is[p[0]], d->is[p[1]], d->is[p[2]] }, out = out_of(d, p), reach = vec_is(DRAWN_SEES, DRAWN_SEES, DRAWN_SEES);
        struct bounds box = box_of(corners);
        struct spot_behind *own = NULL;
        int found = 0;
        box.low = minus(box.low, reach), box.high = plus(box.high, reach);
        for (int run = 0; run < d->runs; run++) {
            if (are_apart(&box, &d->run_boxes[run])) continue;
            const int end = (run + 1) * RUN < d->c->flesh.arm_triangles ? (run + 1) * RUN : d->c->flesh.arm_triangles;
            for (int i = run * RUN; i < end; i++) {
                struct spot_behind one = { .triangle = t, .arm_triangle = i };
                if (are_apart(&box, &d->arm_boxes[i]) || !is_behind(d->arm[i], corners, out, &one)) continue;
                own = more_room(own, found, sizeof *own);
                own[found++] = one;
            }
        }
#pragma omp ordered
        for (int i = 0; i < found; i++) { all = more_room(all, *count, sizeof *all); all[(*count)++] = own[i]; }
        free(own);
    }
    return all;
}

/* ---- Let down ---- */

/* Each column round the corners goes down by how much it counts for the spot. False if nothing is lacking there. */
static bool see_to(struct drawn *d, const struct spot_behind *b, const double *before)
{
    const struct cage_size s = d->c->flesh.size;
    int columns[3 * ACROSS];
    double by[3 * ACROSS], all = 0, done = 0;
    for (int m = 0; m < 3; m++) {
        const struct pressed_point *p = &d->all[d->triangles[b->triangle].points[m]];
        for (int k = 0; k < ACROSS; k++) {
            const int i = ACROSS * m + k;
            columns[i] = column_of(s, p->cell, k);
            by[i] = b->on[m] * layer_of(s, p) * share_of(p, k);
            all += by[i] * by[i];
            done += by[i] * (d->down[columns[i]] - before[columns[i]]);
        }
    }
    const double lacks = b->deep - done;
    if (lacks <= SETTLED || all < 1e-6) return false;
    for (int i = 0; i < 3 * ACROSS; i++) d->down[columns[i]] = fmin(d->down[columns[i]] + lacks * by[i] / all, fmax(d->most[columns[i]], d->down[columns[i]]));
    return true;
}
/* No column stays much further out than one beside it. */
static void even_down(struct drawn *d, const float (*rest)[3])
{
    const struct cage_size s = d->c->flesh.size;
    const int columns = s.wide * s.high, top = columns * (s.deep - 1);
    for (int back = 0; back < 2; back++) for (int i = 0; i < columns; i++) {
        const int n = back ? columns - 1 - i : i, x = n % s.wide, y = n / s.wide, step = back ? 1 : -1;
        for (int way = 0; way < 2; way++) {
            const int beside = way ? n + step * s.wide : n + step;
            if (way ? y + step < 0 || y + step >= s.high : x + step < 0 || x + step >= s.wide) continue;
            d->down[n] = fmax(d->down[n], fmin(d->down[beside] - SLOPE * long_is(minus(vec_of_floats(rest[n + top]), vec_of_floats(rest[beside + top]))), d->most[n]));
        }
    }
}

int drawn_columns(const struct drawn *d) { return d->c->flesh.size.wide * d->c->flesh.size.high; }

static void place_all(struct drawn *d, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], const float (*goes)[3])    /* nothing let down yet */
{
    struct matrix *seen = seen_from(d->c->her, places, d->c->trunk);
    carried_place(&d->points, seen, d->carried);
    free(seen);
    place_arms(d, arms);
    find_columns(d, rest, goes);
    memset(d->down, 0, drawn_columns(d) * sizeof *d->down);
}
static struct drawn_told deepest_of(const struct drawn *d, const struct spot_behind *behind, int count)
{
    struct drawn_told told = { .volume = 1, .smallest = 1, .point = -1 };
    for (int i = 0; i < count; i++) {
        const int *p = d->triangles[behind[i].triangle].points;
        const struct vec faces = unit_vec(across(minus(d->is[p[1]], d->is[p[0]]), minus(d->is[p[2]], d->is[p[0]])));
        const float deep = (float)(behind[i].deep * fabs(inner(faces, out_of(d, p))) - GAP);
        if (deep <= told.deep) continue;
        const struct vec at = spot_of_triangle(d->is[p[0]], d->is[p[1]], d->is[p[2]], behind[i].on);
        told.deep = deep, told.point = d->c->flesh.arm_corners[behind[i].arm_triangle][0], told.at = (struct vector){ (float)at.x, (float)at.y, (float)at.z };
    }
    return told;
}

struct drawn_told drawn_look(struct drawn *d, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], const float (*goes)[3], double *down)
{
    const int columns = drawn_columns(d);
    struct drawn_told told;
    double *before = room_for(columns, sizeof *before);
    place_all(d, places, rest, arms, goes);
    for (int look_nth = 0;; look_nth++) {
        int count;
        place_points(d, goes);
        struct spot_behind *behind = look_behind(d, &count);
        if (look_nth == LOOKS_AGAIN || !count) { told = deepest_of(d, behind, count); free(behind); break; }    /* what is left now stays */
        memcpy(before, d->down, columns * sizeof *before);
        for (int turn = 0, any = 1; turn < TURNS && any; turn++) { any = 0; for (int i = 0; i < count; i++) any += see_to(d, &behind[i], before); }
        even_down(d, rest);
        free(behind);
    }
    for (int n = 0; n < columns; n++) down[n] = d->down[n], told.let_down = fmaxf(told.let_down, (float)down[n]);
    free(before);
    return told;
}
struct drawn_told drawn_is(struct drawn *d, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], const float (*goes)[3])
{
    int count;
    place_all(d, places, rest, arms, goes);
    place_points(d, goes);
    struct spot_behind *behind = look_behind(d, &count);
    struct drawn_told told = deepest_of(d, behind, count);
    const struct cells_told cells = cells_are(d->cells, rest, d->c->flesh.soft, goes);
    free(behind);
    told.volume = cells.volume, told.smallest = cells.smallest;
    return told;
}

void drawn_let_down(struct drawn *d, const float (*rest)[3], const double *down, float (*goes)[3])
{
    const int columns = drawn_columns(d), deep = d->c->flesh.size.deep;
    find_columns(d, rest, goes);
    for (int n = 0; n < columns; n++) for (int z = 1; z < deep; z++) {
        const double by = fmin(down[n], d->most[n]) * z / (deep - 1);
        float *node = goes[n + z * columns];
        if (by > 0) node[0] -= (float)(d->up[n].x * by), node[1] -= (float)(d->up[n].y * by), node[2] -= (float)(d->up[n].z * by);
    }
    keep_open(d->cells, rest, d->c->flesh.soft, goes);
}
