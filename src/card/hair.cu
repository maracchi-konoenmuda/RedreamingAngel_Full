/* hair.cu: pushes long hair off the surfaces that it lies on, her body and her cape, in many frames at once.
 * In:     these surfaces in every frame, once; and for each push where the bones that carry the hair's points are in some of the frames, and where its pieces end
 * Out:    where these end after that push, and in which frames anything was pushed
 * Test:   tests/3_swing/test_pushed_off.c
 *
 * src/3_swing/on_her.c does the same frame by frame, and both have to give the same. So what decides is worked out in doubles by held_off.h, which both read.
 * Where each point is, and where on each surface it is nearest to, does not wait for any other point: that is done all at once. What one point pushes counts for the next one,
 * so in a frame that goes in their order; but all frames go side by side. */
#include "hair.h"
#include "kept_room.h"
#include "nearest.h"

enum { NONE = -1 };                                          /* of the triangles */

/* A surface on the card. Of what is there for each frame, all of one frame comes before the next. */
struct laid {
    int points, spots, triangles, groups;
    const struct grouped *grouped;
    const int *place, *spot;                                 /* place: of each triangle its number in the groups' order */
    const bool *border, *neck;                               /* of each spot */
    const float3 *at;
    const struct vec *out, *low;                             /* out: of each spot; low: of each frame */
    const struct ball *balls, *group_balls;
};
struct laid_all { struct laid those[MOST_SURFACES]; };       /* so that a kernel gets them by value */

struct surface_room {
    struct card_surface is;
    struct groups groups;
    bool is_grouped;
    kept_room<int, FETCHED> place_from, spot_from;
    kept_room<bool, FETCHED> border_from, neck_from;
    kept_room<float3, FETCHED> at_from;
    kept_room<struct vec, FETCHED> out_from, low_from;
    kept_room<struct grouped, ON_CARD> grouped;
    kept_room<int, ON_CARD> place, spot;
    kept_room<bool, ON_CARD> border, neck;
    kept_room<float3, ON_CARD> at;
    kept_room<struct vec, ON_CARD> out, low;
    kept_room<struct ball, ON_CARD> balls, group_balls;
};

struct card_hair {
    struct card_hair_size size;
    struct surface_room surfaces[MOST_SURFACES];
    kept_room<struct lock_point, FETCHED> points_from;
    kept_room<int, FETCHED> frames_from, any_to;
    kept_room<struct vec, FETCHED> at_from, ends_from, ends_to;
    kept_room<struct quat, FETCHED> round_from;
    kept_room<struct lock_point, ON_CARD> points;
    kept_room<int, ON_CARD> frames, any, hints;              /* hints: of each point and surface in each frame, the triangle that it was nearest to, or NONE */
    kept_room<struct vec, ON_CARD> at, ends, pushed;
    kept_room<struct quat, ON_CARD> round;
    kept_room<struct touch, ON_CARD> touches;
};

/* ---- A surface in some more frames ---- */

__global__ static void look_over(struct laid s, int first, int frames, struct ball *balls)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i >= (size_t)frames * s.triangles) return;
    const size_t f = first + i / s.triangles, t = i % s.triangles;
    balls[f * s.triangles + t] = ball_of_triangle(s.at + f * s.points, s.grouped[t], FURTHEST_ASKED);
}
__global__ static void look_over_groups(struct laid s, int first, int frames, struct ball *group_balls)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i >= (size_t)frames * s.groups) return;
    const size_t f = first + i / s.groups, g = i % s.groups;
    group_balls[f * s.groups + g] = ball_of_group(s.at + f * s.points, s.grouped, s.balls + f * s.triangles, (int)g * IN_A_GROUP, min((int)(g + 1) * IN_A_GROUP, s.triangles));
}

/* ---- Each point against each surface ---- */

__device__ static struct vec_box box_of(const struct near_by &s, int t)
{
    struct vec_box b = { least_of(s.at, s.grouped[t].corner), most_of(s.at, s.grouped[t].corner) };
    return b;
}

__global__ static void meet(struct card_hair_size size, struct laid_all all, int count, const int *frames, const struct lock_point *points, const struct vec *at, const struct quat *round, int *hints, struct touch *touches)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x, in_a_frame = (size_t)size.points * size.surfaces;
    if (i >= count * in_a_frame) return;
    const int n = (int)(i / in_a_frame), point = (int)(i % in_a_frame / size.surfaces), surface = (int)(i % size.surfaces);
    const size_t f = frames[n];
    const struct laid &s = all.those[surface];
    int *hint = &hints[f * in_a_frame + i % in_a_frame];
    touches[i].there = false;
    if (!s.triangles) return;

    const struct vec place = lock_point_at(&points[point], at + (size_t)n * size.bones, round + (size_t)n * size.bones), low = s.low[f];
    const struct near_by near_by = { s.triangles, s.groups, s.grouped, s.at + f * s.points, s.balls + f * s.triangles, s.group_balls + f * s.groups };
    const int begins = *hint == NONE ? NONE : s.place[*hint], was = *hint;
    const struct found found = nearest_of(near_by, place, REACH, begins, [=](int a, int b) {
        const int is_a = near_by.grouped[a].is, is_b = near_by.grouped[b].is;
        if (is_b == was) return false;
        const struct vec_box round_a = box_of(near_by, a), round_b = box_of(near_by, b);
        return is_met_first(place, low, &round_a, is_a, &round_b, is_b);
    });
    *hint = found.is < 0 ? NONE : near_by.grouped[found.is].is;
    if (found.is < 0) return;

    const int3 corner = near_by.grouped[found.is].corner;
    const int those[3] = { corner.x, corner.y, corner.z };
    const struct vec a = exactly(near_by.at[corner.x]), b = exactly(near_by.at[corner.y]), c = exactly(near_by.at[corner.z]);
    double share[3];
    struct corner_faces corners[3];
    struct touch t;
    on_triangle(place, a, b, c, share);
    for (int k = 0; k < 3; k++) {
        const int spot = s.spot[those[k]];
        corners[k] = { s.out[f * s.spots + spot], s.border[spot], s.neck[spot] };
    }
    if (touch_is(place, spot_of_triangle(a, b, c, share), found.far, share, corners, size.off, &t)) touches[i] = t;
}

/* ---- And one after another, in each frame ---- */

/* Most points are far enough off, and only what a point before them has pushed can change that. So as many points as there are threads look at the same time whether something is to be pushed.
 * The first that has something pushes; those behind it look again, as what they saw no longer holds; and so on until none has any. That is the same as going from point to point. */
__global__ static void push(struct card_hair_size size, const struct lock_point *points, const struct touch *touches, const struct vec *ends, struct vec *pushed, int *any)
{
    __shared__ int first_to_push;
    const int n = blockIdx.x, me = threadIdx.x, in_a_frame = size.points * size.surfaces;
    const struct vec *was = ends + (size_t)n * size.pieces;
    struct vec *now = pushed + (size_t)n * size.pieces;
    int pushes = 0;
    for (int i = me; i < size.pieces; i += THREADS) now[i] = was[i];
    for (int first = 0; first < in_a_frame; first += THREADS) {
        const int i = first + me;
        const struct lock_point *p = &points[min(i, in_a_frame - 1) / size.surfaces];
        struct touch t;
        t.there = false;
        if (i < in_a_frame) t = touches[(size_t)n * in_a_frame + i];
        for (int looks_from = 0;;) {                         /* those before it are done */
            if (me == 0) first_to_push = THREADS;
            __syncthreads();
            struct to_move m = { 0, 0 };
            if (t.there && me >= looks_from) m = touch_misses(p, &t, size.off, was, now);
            if (m.missing) atomicMin(&first_to_push, me);
            __syncthreads();
            const int is = first_to_push;
            if (is == THREADS) break;
            if (me == is) touch_push(p, &t, m, now);
            looks_from = is + 1;
            pushes++;
            __syncthreads();
        }
    }
    if (me == 0) any[n] = pushes;
}

/* ---- What the program calls ---- */

template <typename T> static bool put(kept_room<T, FETCHED> &from, kept_room<T, ON_CARD> &on_card, const T *those, size_t count)
{
    if (!from.for_so_many(count) || !on_card.for_so_many(count)) return false;
    if (count) memcpy(from.at, those, count * sizeof(T));
    return !count || to_card(on_card, from, count);
}

static bool begin_surface(struct surface_room *s, const struct card_surface *is, int frames)
{
    s->is = *is;
    if (!is->triangles) return true;
    bool *all = new bool[is->triangles];
    memset(all, true, is->triangles);
    const bool grouped = groups_begin(&s->groups, is->points, is->triangles, is->corners, all);
    delete[] all;
    return grouped && s->place_from.for_so_many(is->triangles) && s->place.for_so_many(is->triangles) && s->grouped.for_so_many(is->triangles)
        && put(s->spot_from, s->spot, is->spot, is->points) && put(s->border_from, s->border, is->border, is->spots) && put(s->neck_from, s->neck, is->neck, is->spots)
        && s->at.for_so_many((size_t)frames * is->points) && s->out.for_so_many((size_t)frames * is->spots) && s->low.for_so_many(frames)
        && s->balls.for_so_many((size_t)frames * is->triangles) && s->group_balls.for_so_many((size_t)frames * s->groups.count);
}

struct card_hair *hair_begin(const struct card_hair_size *size, const struct card_surface *surfaces, const struct lock_point *points)
{
    struct card_hair *h = new struct card_hair();
    const size_t hints = (size_t)size->frames * size->points * size->surfaces;
    h->size = *size;
    bool right = put(h->points_from, h->points, points, size->points) && h->hints.for_so_many(hints) && !failed(cudaMemsetAsync(h->hints.at, 0xFF, hints * sizeof(int), 0));    /* all bits set: NONE */
    for (int s = 0; right && s < size->surfaces; s++) right = begin_surface(&h->surfaces[s], &surfaces[s], size->frames);
    if (right && !failed(cudaDeviceSynchronize())) return h;
    hair_end(h);
    return NULL;
}

struct card_laid hair_lay_room(struct card_hair *h, int surface, int frames)
{
    struct surface_room *s = &h->surfaces[surface];
    struct card_laid room = { NULL, NULL, NULL };
    if (!s->at_from.for_so_many((size_t)frames * s->is.points) || !s->out_from.for_so_many((size_t)frames * s->is.spots) || !s->low_from.for_so_many(frames)) return room;
    room.points = (float (*)[3])s->at_from.at;
    room.out = s->out_from.at;
    room.low = s->low_from.at;
    return room;
}

static struct laid laid_is(const struct surface_room *s)
{
    struct laid l = { s->is.points, s->is.spots, s->is.triangles, s->groups.count, s->grouped.at, s->place.at, s->spot.at, s->border.at, s->neck.at, s->at.at, s->out.at, s->low.at, s->balls.at, s->group_balls.at };
    return l;
}

template <typename T> static bool put_behind(kept_room<T, ON_CARD> &to, size_t behind, const kept_room<T, FETCHED> &from, size_t count) { return !failed(cudaMemcpyAsync(to.at + behind, from.at, count * sizeof(T), cudaMemcpyHostToDevice, 0)); }

bool hair_lay(struct card_hair *h, int surface, int first, int frames)
{
    struct surface_room *s = &h->surfaces[surface];
    const int triangles = s->is.triangles;
    if (!triangles) return true;
    if (!s->is_grouped) {
        groups_sort(&s->groups, s->at_from.at);
        for (int t = 0; t < triangles; t++) s->place_from.at[s->groups.those.at[t].is] = t;
        if (!to_card(s->grouped, s->groups.those, triangles) || !to_card(s->place, s->place_from, triangles)) return false;
        s->is_grouped = true;
    }
    if (!put_behind(s->at, (size_t)first * s->is.points, s->at_from, (size_t)frames * s->is.points) || !put_behind(s->out, (size_t)first * s->is.spots, s->out_from, (size_t)frames * s->is.spots) || !put_behind(s->low, first, s->low_from, frames)) return false;
    look_over<<<teams_for((size_t)frames * triangles), THREADS>>>(laid_is(s), first, frames, s->balls.at);
    look_over_groups<<<teams_for((size_t)frames * s->groups.count), THREADS>>>(laid_is(s), first, frames, s->group_balls.at);
    return !failed(cudaGetLastError()) && !failed(cudaDeviceSynchronize());    /* what lies in the room beside the card may be overwritten next */
}

struct card_hung hair_room(struct card_hair *h, int count)
{
    const size_t bones = (size_t)count * h->size.bones, pieces = (size_t)count * h->size.pieces;
    struct card_hung room = { NULL, NULL, NULL, NULL };
    if (!h->frames_from.for_so_many(count) || !h->at_from.for_so_many(bones) || !h->round_from.for_so_many(bones) || !h->ends_from.for_so_many(pieces) || !h->ends_to.for_so_many(pieces) || !h->any_to.for_so_many(count)) return room;
    if (!h->frames.for_so_many(count) || !h->at.for_so_many(bones) || !h->round.for_so_many(bones) || !h->ends.for_so_many(pieces) || !h->pushed.for_so_many(pieces) || !h->any.for_so_many(count)) return room;
    if (!h->touches.for_so_many((size_t)count * h->size.points * h->size.surfaces)) return room;
    room.frames = h->frames_from.at;
    room.at = h->at_from.at;
    room.round = h->round_from.at;
    room.ends = h->ends_from.at;
    return room;
}

struct card_pushed hair_push(struct card_hair *h, int count)
{
    const struct card_hair_size size = h->size;
    const size_t bones = (size_t)count * size.bones, pieces = (size_t)count * size.pieces;
    struct card_pushed pushed = { NULL, NULL };
    struct laid_all all = {};
    for (int s = 0; s < size.surfaces; s++) all.those[s] = laid_is(&h->surfaces[s]);
    if (!to_card(h->frames, h->frames_from, count) || !to_card(h->at, h->at_from, bones) || !to_card(h->round, h->round_from, bones) || !to_card(h->ends, h->ends_from, pieces)) return pushed;
    meet<<<teams_for((size_t)count * size.points * size.surfaces), THREADS>>>(size, all, count, h->frames.at, h->points.at, h->at.at, h->round.at, h->hints.at, h->touches.at);
    push<<<count, THREADS>>>(size, h->points.at, h->touches.at, h->ends.at, h->pushed.at, h->any.at);
    if (failed(cudaGetLastError()) || !from_card(h->ends_to, h->pushed, pieces) || !from_card(h->any_to, h->any, count) || failed(cudaDeviceSynchronize())) return pushed;
    pushed.ends = h->ends_to.at;
    pushed.any = h->any_to.at;
    return pushed;
}

void hair_end(struct card_hair *h)
{
    if (!h) return;
    for (int i = 0; i < MOST_SURFACES; i++) {
        struct surface_room *s = &h->surfaces[i];
        s->groups.those.leave(), s->groups.corners.leave(), s->groups.outer.leave();
        s->place_from.leave(), s->spot_from.leave(), s->border_from.leave(), s->neck_from.leave(), s->at_from.leave(), s->out_from.leave(), s->low_from.leave();
        s->grouped.leave(), s->place.leave(), s->spot.leave(), s->border.leave(), s->neck.leave(), s->at.leave(), s->out.leave(), s->low.leave(), s->balls.leave(), s->group_balls.leave();
    }
    h->points_from.leave(), h->frames_from.leave(), h->any_to.leave(), h->at_from.leave(), h->ends_from.leave(), h->ends_to.leave(), h->round_from.leave();
    h->points.leave(), h->frames.leave(), h->any.leave(), h->hints.leave(), h->at.leave(), h->ends.leave(), h->pushed.leave(), h->round.leave(), h->touches.leave();
    delete h;
}
