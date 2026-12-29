/* soft_chest.c: a dancer's chest that gives way to her own arms: worked out for all frames of a dance at once, and given out for any moment.
 * In:     her file, with one outfit; her dance in it
 * Out:    how far each node of the cage round her chest goes at a moment; how deep an arm is still in her in a frame, and which bone of it
 * Test:   tests/shared/test_soft_chest.c
 *
 * No frame asks for the one before: how deep an arm wants to be in each spot now, and how the skin spreads that. So all are worked out at once (docs/adr/0010-all-frames-at-once-as-matrices.md), and
 * evened over time at last. What is kept of a frame is one number for each column of the cage: the column goes down along itself by so much, and its nodes below evenly less, down to 0 at her ribs. */
#include "soft_chest.h"
#include "memory.h"
#include "soft_drawn.h"
#include "soft_solve.h"
#include <stdlib.h>
#include <string.h>

struct soft_chest {
    struct soft_cage cage;
    struct soft_drawn drawn;
    struct soft_at at;                                       /* what hangs on the outfit alone; its rows lie in these: */
    int *pulls_from, *bones;                                 /* bones: of those that any point goes with, which of hers it is */
    struct pull *pulls;
};
struct soft_goes {
    const struct soft_chest *chest;
    struct frames of;                                        /* of the dance */
    float rate;                                              /* frames a second */
    uint32_t clip_frames;                                    /* so long the dance is */
    uint16_t *steps;                                         /* of each frame, of each column, in SOFT_FINEST */
    uint64_t *left;                                          /* of each frame: soft_left */
    bool *any;                                               /* of each frame: whether anything gives way */
};

/* ---- What hangs on the outfit alone ---- */

/* Puts points behind those that are there. bones_here: of each of her bones the number by which a pull names it, and one more. */
static void add_points(struct soft_chest *c, const struct carried *of, int first, int count, int *bones_here)
{
    struct soft_at *s = &c->at;
    for (int i = first; i < first + count; i++) {
        for (int k = of->first[i]; k < of->first[i + 1]; k++) {
            struct pull p = of->pulls[k];
            if (!bones_here[p.bone]) c->bones[s->bones] = p.bone, bones_here[p.bone] = ++s->bones;
            p.bone = bones_here[p.bone] - 1;
            c->pulls[s->pulls++] = p;
        }
        c->pulls_from[++s->points] = s->pulls;
    }
}
static int pulls_in(const struct carried *c) { return c->count ? c->first[c->count] : 0; }

struct soft_chest *soft_chest_begin(const struct character *her)
{
    struct soft_chest *c = room_for(1, sizeof *c);
    if (!soft_cage_lay(&c->cage, her)) { free(c); return NULL; }
    const struct soft_cage *cage = &c->cage;
    const struct carried *arms = &cage->arms.points, *drawn = &c->drawn.carried;
    struct soft_at *s = &c->at;
    soft_drawn_take(&c->drawn, cage);
    s->size = cage->size, s->columns = cage->size.wide * cage->size.high;
    const int outermost = s->columns * (cage->size.deep - 1);
    int *bones_here = room_for(her->bone_count, sizeof *bones_here);
    c->bones = room_for(her->bone_count, sizeof *c->bones);
    c->pulls_from = room_for((size_t)2 * s->columns + arms->count + drawn->count + 1, sizeof *c->pulls_from);
    c->pulls = room_for((size_t)pulls_in(&cage->nodes) + pulls_in(arms) + pulls_in(drawn), sizeof *c->pulls);
    add_points(c, &cage->nodes, 0, s->columns, bones_here);
    add_points(c, &cage->nodes, outermost, s->columns, bones_here);
    s->arm_first = s->points;
    add_points(c, arms, 0, arms->count, bones_here);
    s->drawn_first = s->points;
    add_points(c, drawn, 0, drawn->count, bones_here);
    free(bones_here);
    s->pulls_from = c->pulls_from, s->all_pulls = c->pulls;
    s->arms = (const struct soft_corners *)cage->arms.triangles, s->arm_triangles = cage->arms.triangle_count;
    s->drawn = (const struct soft_corners *)c->drawn.triangles, s->hers = c->drawn.triangle_count;
    s->lies = c->drawn.all, s->drawn_points = drawn->count;
    s->soft = cage->soft;
    return c;
}
void soft_chest_end(struct soft_chest *c)
{
    if (!c) return;
    soft_cage_free(&c->cage);
    soft_drawn_free(&c->drawn);
    free(c->pulls_from), free(c->pulls), free(c->bones);
    free(c);
}
const struct soft_cage *soft_chest_cage(const struct soft_chest *c) { return &c->cage; }

/* ---- All frames of a dance ---- */

_Static_assert(sizeof(struct seen_by) == sizeof(struct matrix), "goes over to the card as it is");

static struct seen_by *all_seen(const struct soft_chest *c, const struct clip *clip, struct frames of)
{
    const int bones = c->at.bones, trunk = c->cage.trunk;
    const struct character *her = c->cage.her;
    struct seen_by *seen = room_if_any((size_t)(of.last - of.first + 1) * bones, sizeof *seen);    /* NULL: there is no memory for it */
    if (!seen) return NULL;
    int f;                                                   /* OpenMP wants it from outside the loop, in C */
#pragma omp parallel
    {
        struct pose pose;
        if (!pose_create(her, &pose)) stop_for_memory();
#pragma omp for schedule(dynamic, 16)
        for (f = of.first; f <= of.last; f++) {
            pose_take(her, clip, f / (double)clip->rate, &pose);
            pose_place(her, (struct spot){ 0 }, &pose);
            const struct matrix back = undone(&pose.places[trunk]);
            for (int b = 0; b < bones; b++) {
                const struct matrix m = combine(&back, &pose.places[c->bones[b]]);
                memcpy(&seen[(size_t)(f - of.first) * bones + b], &m, sizeof m);
            }
        }
        pose_free(&pose);
    }
    return seen;
}
struct soft_goes *soft_chest_solve(const struct soft_chest *c, const struct clip *clip, struct frames of)
{
    struct soft_goes *g = room_for(1, sizeof *g);
    if (of.first < 0) of.first = 0;
    if (of.last >= (int)clip->frames) of.last = (int)clip->frames - 1;
    *g = (struct soft_goes){ .chest = c, .of = of, .rate = clip->rate, .clip_frames = clip->frames };
    if (of.last < of.first) return g;
    struct soft_at s = c->at;
    const int frames = s.frames = of.last - of.first + 1, columns = s.columns;
    g->steps = room_if_any((size_t)frames * columns, sizeof *g->steps), g->left = room_if_any(frames, sizeof *g->left), g->any = room_if_any(frames, sizeof *g->any);
    struct seen_by *seen = g->steps && g->left && g->any ? all_seen(c, clip, of) : NULL;
    s.seen = seen, s.steps = g->steps, s.left = g->left;
    const bool right = seen && soft_solve(&s);
    free(seen);
    if (!right) { soft_goes_end(g); return NULL; }
    for (int f = 0; f < frames; f++) for (int n = 0; n < columns && !g->any[f]; n++) g->any[f] = g->steps[(size_t)f * columns + n] != 0;
    return g;
}
void soft_goes_end(struct soft_goes *g)
{
    if (!g) return;
    free(g->steps), free(g->left), free(g->any);
    free(g);
}

struct frames soft_goes_frames(const struct soft_goes *g) { return g->of; }
struct soft_still soft_still_in(const struct soft_goes *g, int frame)
{
    const uint64_t left = frame < g->of.first || frame > g->of.last ? 0 : g->left[frame - g->of.first];
    if (!left) return (struct soft_still){ 0 };
    const struct soft_cage *cage = &g->chest->cage;
    return (struct soft_still){ soft_left_deep(left), arms_bone(&cage->arms, cage->her, cage->arms.triangles[soft_left_triangle(left)][0]) };
}

/* ---- At a moment ---- */

static const uint16_t *steps_in(const struct soft_goes *g, int frame)    /* NULL if nothing gives way in it */
{
    const int f = frame - g->of.first;
    return frame < g->of.first || frame > g->of.last || !g->any[f] ? NULL : g->steps + (size_t)f * g->chest->at.columns;
}
bool soft_chest_at(const struct soft_goes *g, double seconds, float share, const struct matrix *places, float (*goes)[3])
{
    const struct soft_cage *cage = &g->chest->cage;
    const int columns = g->chest->at.columns, deep = cage->size.deep;
    if (!(share > 0)) return false;
    const double at = fmax(fmin(seconds * g->rate, (double)g->clip_frames - 1), 0);    /* before its beginning and beyond its end she stays as she is there */
    const int before = (int)at;
    const float of_next = (float)(at - before);
    const uint16_t *one = steps_in(g, before), *next = of_next > 0 ? steps_in(g, before + 1) : NULL;
    if (!one && !next) return false;
    const struct matrix back = undone(&places[cage->trunk]);
    struct matrix *seen = room_for(g->chest->at.bones, sizeof *seen);
    for (int b = 0; b < g->chest->at.bones; b++) seen[b] = combine(&back, &places[g->chest->bones[b]]);
    memset(goes, 0, (size_t)cage_nodes(cage->size) * sizeof *goes);
    for (int n = 0; n < columns; n++) {
        const float down = share * SOFT_FINEST * ((one ? one[n] : 0) * (1 - of_next) + (next ? next[n] : 0) * of_next);
        if (!(down > 0)) continue;
        const int *from = g->chest->pulls_from;
        const struct pull *pulls = g->chest->pulls;
        const struct vector ribs = place_pulled(seen, &pulls[from[n]], from[n + 1] - from[n]), outer = place_pulled(seen, &pulls[from[n + columns]], from[n + columns + 1] - from[n + columns]), up = unit_vector(way_between(ribs, outer));
        for (int z = 1; z < deep; z++) {
            float *node = goes[n + z * columns];
            const float by = down * (float)z / (float)(deep - 1);
            node[0] = -up.x * by, node[1] = -up.y * by, node[2] = -up.z * by;
        }
    }
    free(seen);
    return true;
}
