/* on_her.c: keeps long hair off her and her cape, as both are drawn, by the points of its own locks.
 * In:     the pieces of the hair; her file; where all her bones are in each frame; the lines "lies-on" and "lies-on-back-of" of the dance's text
 * Out:    the ends of the pieces, moved so that the points are far enough off
 * Test:   tests/3_swing/test_hair.c */
#include "on_her.h"
#include "memory.h"
#include <omp.h>
#include <stdlib.h>
#include <string.h>

/* ---- The points of the locks ---- */

static const double OF_HAIR = 0.5;                   /* of 1; what the pieces carry more of is a point of theirs */
static const double ONE_SPOT = 1e-5;                 /* m; points nearer to each other than that are one */
static const double BEYOND_END = 1.2;                /* of a piece; so far along it a point goes with its end and more */
enum { FEW = 14 };                                   /* of each piece */

/* Bones are asked for by a function that gets nothing but a name; so what it holds that against lies here, for each core its own, while it is asked. */
static __declspec(thread) const struct hanging *asked;
static bool is_hair(const char *bone)
{
    for (int i = 0; i < asked->count; i++) if (!strcmp(asked->her->bones[asked->pieces[i].bone].name, bone)) return true;
    return false;
}

static void goes_with(struct lock_point *p, int piece, double share)
{
    int i = 0;
    while (i < p->end_count && p->ends[i].piece != piece) i++;
    if (i == p->end_count) p->ends[p->end_count++] = (struct end){ piece, 0 };
    p->ends[i].share += share;
}

/* What is halfway along a piece goes by half with its end, and by half with the end of the one above. */
static struct lock_point point_of(const struct hanging *hair, const struct skin *skin, int point)
{
    struct lock_point p = { 0 };
    const struct point *is = &skin->points[point];
    for (int k = 0; k < 4; k++) {
        if (!(is->weights[k] > 0)) continue;
        const struct file_joint *joint = &skin->joints[is->joints[k]];
        struct vector seen = place_from(&joint->from_mesh, is->place);
        struct carries *c = &p.carry[p.carry_count++];
        *c = (struct carries){ (int)joint->bone, is->weights[k], { seen.x, seen.y, seen.z } };
        for (int i = 0; i < hair->count; i++) {
            const struct piece *piece = &hair->pieces[i];
            if (piece->bone != c->bone) continue;
            double along = limit(inner(c->seen, piece->tip) / inner(piece->tip, piece->tip), 0, BEYOND_END);
            goes_with(&p, i, c->share * along);
            if (piece->above >= 0) goes_with(&p, piece->above, c->share * fmax(1 - along, 0));
        }
    }
    int most = 0;
    for (int i = 1; i < p.end_count; i++) if (p.ends[i].share > p.ends[most].share) most = i;
    p.piece = p.ends[most].piece;
    return p;
}

static double apart(struct vector a, struct vector b) { return vector_length(way_between(a, b)); }

/* The first one, and then each time the one that is furthest from all that are taken. */
static void take_few(struct on_her *o, int piece, const struct vector *at)
{
    double *off = room_for(o->count, sizeof *off);   /* m, to the nearest that is taken */
    int next = -1;
    for (int i = o->count - 1; i >= 0; i--) if (o->points[i].piece == piece) { off[i] = INFINITY; next = i; }
    for (int taken = 0; taken < FEW && next >= 0; taken++) {
        int now = next;
        o->few[o->few_count++] = o->points[now];
        next = -1;
        for (int i = 0; i < o->count; i++) {
            if (o->points[i].piece != piece) continue;
            off[i] = i == now ? 0 : fmin(off[i], apart(at[i], at[now]));
            if (off[i] > 0 && (next < 0 || off[i] > off[next])) next = i;
        }
    }
    free(off);
}

bool on_her_begin(struct on_her *o, const struct hanging *hair, const struct stage *stage, const struct dance_text *text, int dancer, char why[REASON_ROOM])
{
    struct skin skin;
    *o = (struct on_her){ .stage = stage };
    for (int i = 0; i < text->lies_on_count; i++) {
        if (text->lies_on[i].dancer != dancer) continue;
        if (o->surface_count == MOST_SURFACES) return refuse(why, "there are too many lines \"lies-on\" and \"lies-on-back-of\"; 4 are the most.");
        surface_choose(&o->surfaces[o->surface_count++], hair->her, &text->lies_on[i]);
    }
    if (!o->surface_count) return refuse(why, "her hair lies on her, but no line \"lies-on\" says on what.");
    asked = hair;
    skin_choose_carried(hair->her, is_hair, OF_HAIR, &skin, NULL);
    skin_one_of_each(hair->her, ONE_SPOT, &skin);
    struct vector *at = room_for(skin.count, sizeof *at);
    skin_as_built(hair->her, &skin, at);
    o->count = skin.count;
    o->points = room_for(skin.count, sizeof *o->points);
    o->few = room_for((size_t)hair->count * FEW, sizeof *o->few);
    for (int i = 0; i < skin.count; i++) o->points[i] = point_of(hair, &skin, i);
    for (int i = 0; i < hair->count; i++) take_few(o, i, at);
    free(at);
    skin_free(&skin);
    return true;
}

void on_her_end(struct on_her *o)
{
    for (int i = 0; i < o->surface_count; i++) surface_free(&o->surfaces[i]);
    free(o->points);
    free(o->few);
    *o = (struct on_her){ 0 };
}

/* ---- Kept off ---- */

static const double REACH = 0.07;                    /* m; what is further off a surface, or deeper, has nothing to do with it */
static const double NEAR_NECK = 0.025;               /* m; she is open where her neck ends below her head, so deeper than that it is not to be told there what is in her */
static const double ROUND_BORDER = 3;                /* times as far as it is kept off: further out than that nothing is pushed */
static const double ON_IT = 1e-3;                    /* m; so near to the surface the way to it says nothing about which way is out */
static const double ANY = 1e-5;                      /* of 1; a smaller share of a corner is none */
static const double LEAST_SQUARE = 0.15, NO_SQUARE = 1e-4;    /* a point far up a piece moves that one's end by no more than if its share's square were the first; and none by less than the second */

struct touch { bool there; struct vec place, on, out; };    /* where the point is, the nearest place on the surface, and which way it is to go */
struct keeper {
    const struct on_her *o;
    const struct lock_point *points;
    int count, f, next, cores;
    int *own_hints, *hints;                          /* of each point and surface: the triangle that it was nearest to */
    double off;
    struct touch *touches;                           /* of each point and surface */
    struct near_grid *near_by[MOST_SURFACES];
    struct looks *(*looks)[MOST_SURFACES];           /* of each core */
    struct surface_at from[MOST_SURFACES], to[MOST_SURFACES];
    struct vec *was;                                 /* where the end of each piece is before a push */
};

size_t keeper_hint_count(const struct keeper *k) { return (size_t)k->count * k->o->surface_count; }
void keeper_hints(struct keeper *k, int *hints) { k->hints = hints; }

struct keeper *keeper_begin(const struct on_her *o, bool all, int cores, double off)
{
    struct keeper *k = room_for(1, sizeof *k);
    *k = (struct keeper){ .o = o, .points = all ? o->points : o->few, .count = all ? o->count : o->few_count, .f = -1, .next = -1, .cores = cores, .off = off };
    k->touches = room_for(keeper_hint_count(k), sizeof *k->touches);
    k->own_hints = k->hints = room_for(keeper_hint_count(k), sizeof *k->hints);
    memset(k->hints, -1, keeper_hint_count(k) * sizeof *k->hints);
    k->looks = room_for(cores, sizeof *k->looks);
    k->was = room_for(o->stage->bones, sizeof *k->was);
    for (int s = 0; s < o->surface_count; s++) {
        k->near_by[s] = near_begin(&o->surfaces[s]);
        for (int c = 0; c < cores; c++) k->looks[c][s] = looks_begin(&o->surfaces[s]);
        surface_room(&k->from[s], &o->surfaces[s], o->stage->bones);
        surface_room(&k->to[s], &o->surfaces[s], o->stage->bones);
    }
    return k;
}
void keeper_end(struct keeper *k)
{
    for (int s = 0; s < k->o->surface_count; s++) { near_end(k->near_by[s]); for (int c = 0; c < k->cores; c++) looks_end(k->looks[c][s]); surface_leave(&k->from[s]); surface_leave(&k->to[s]); }
    free(k->touches);
    free(k->own_hints);
    free(k->looks);
    free(k->was);
    free(k);
}

static void take_frames(struct keeper *k, int f, int next)
{
    if (k->f == f && k->next == next) return;
    for (int s = 0; s < k->o->surface_count; s++) {
        const struct surface *on = &k->o->surfaces[s];
        if (k->next == f && f != k->f) { struct surface_at was = k->from[s]; k->from[s] = k->to[s]; k->to[s] = was; }
        else if (k->f != f) surface_place(on, k->o->stage, f, &k->from[s]);
        if (next != f) surface_place(on, k->o->stage, next, &k->to[s]);
        near_from(k->near_by[s], &k->from[s], next != f ? &k->to[s] : &k->from[s]);
    }
    k->f = f;
    k->next = next;
}

static struct vec point_at(const struct lock_point *p, const struct vec *at, const struct quat *round)
{
    struct vec sum = { 0 };
    for (int i = 0; i < p->carry_count; i++) sum = plus_times(sum, plus(at[p->carry[i].bone], turn_vec(round[p->carry[i].bone], p->carry[i].seen)), p->carry[i].share);
    return sum;
}

static bool touches(const struct keeper *k, struct looks *looks, int s, double part, struct vec place, int *hint, struct touch *t)
{
    const struct surface *on = &k->o->surfaces[s];
    const struct surface_at *from = &k->from[s], *to = k->next != k->f ? &k->to[s] : from;
    struct near_place n;
    struct vec faces = { 0 };
    bool border = true, neck = false;
    bool found = near_find(k->near_by[s], looks, part, place, REACH, *hint, &n);
    *hint = n.triangle;
    if (!found) return false;
    for (int c = 0; c < 3; c++) {
        int spot = on->spot[on->body.corners[n.triangle][c]];
        faces = plus_times(faces, mix_vecs(from->out[spot], to->out[spot], part), n.share[c]);
        if (n.share[c] <= ANY) continue;
        border = border && on->border[spot];
        neck = neck || on->neck[spot];
    }
    struct vec way = minus(place, n.at);
    double side = inner(way, faces);
    if (border || (side > 0 && n.far > ROUND_BORDER * k->off) || (side < 0 && n.far > NEAR_NECK && neck)) return false;    /* round a border it may hang down behind */
    *t = (struct touch){ .there = true, .place = place, .on = n.at, .out = n.far < ON_IT ? unit_vec(faces) : times(way, (side < 0 ? -1 : 1) / n.far) };
    return true;
}

void keeper_meet(struct keeper *k, int f, int next, double part, const struct vec *at, const struct quat *round)
{
    take_frames(k, f, next);
    int i, surfaces = k->o->surface_count;
#pragma omp parallel for schedule(static) num_threads(k->cores) if (k->cores > 1)
    for (i = 0; i < k->count; i++) {
        struct vec place = point_at(&k->points[i], at, round);
        struct looks **looks = k->looks[k->cores > 1 ? omp_get_thread_num() : 0];
        for (int s = 0; s < surfaces; s++) {
            struct touch *t = &k->touches[i * surfaces + s];
            if (!touches(k, looks[s], s, part, place, &k->hints[i * surfaces + s], t)) t->there = false;
        }
    }
}

void keeper_again(struct keeper *k, const struct vec *at, const struct quat *round)
{
    for (int i = 0; i < k->count * k->o->surface_count; i++) if (k->touches[i].there) k->touches[i].place = point_at(&k->points[i / k->o->surface_count], at, round);
}

/* The pieces are as they were last set straight; what one point moves counts for the next. */
bool keeper_push(struct keeper *k, struct hanging *hair)
{
    bool any = false;
    for (int i = 0; i < hair->count; i++) k->was[i] = hair->pieces[i].at;
    for (int i = 0; i < k->count * k->o->surface_count; i++) {
        const struct touch *t = &k->touches[i];
        const struct lock_point *p = &k->points[i / k->o->surface_count];
        if (!t->there) continue;
        struct vec now = t->place;
        double square = 0;
        for (int e = 0; e < p->end_count; e++) {
            now = plus_times(now, minus(hair->pieces[p->ends[e].piece].at, k->was[p->ends[e].piece]), p->ends[e].share);
            square += p->ends[e].share * p->ends[e].share;
        }
        double missing = k->off - inner(minus(now, t->on), t->out);
        if (missing <= 0 || square < NO_SQUARE) continue;
        any = true;
        for (int e = 0; e < p->end_count; e++) { struct vec *end = &hair->pieces[p->ends[e].piece].at; *end = plus_times(*end, t->out, missing * p->ends[e].share / fmax(square, LEAST_SQUARE)); }
    }
    return any;
}
