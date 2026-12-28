/* in_body.cu: which of many places are in somebody's body as it is drawn, and which triangle of her surface each is nearest to, in many poses at once.
 * In:     the triangles of her body; for each pose where their corners are, which way she looks, and the places
 * Out:    of each place the nearest triangle, or -1 if it is not in her or none is near enough
 * Test:   tests/shared/test_in_body.c
 *
 * src/shared/in_body.c does the same on the processor's cores, and both have to give the same. So what decides is worked out in doubles by both_ways.h, which both read.
 * Here each place first looks at groups of triangles that lie side by side, then roughly at each triangle of the groups that are left, and exactly at the few left of these:
 *     whether it is in her: at the squares that a triangle lies over, the same whole numbers as in C, and that a group does; then whether a line straight ahead clearly
 *     goes by, in floats, as the card is 64 times as quick in these as in doubles;
 *     which is nearest: as nearest.h has it. */
#include "in_body.h"
#include "nearest.h"
#include "kept_room.h"

struct over { int from_x, from_y, to_x, to_y; };             /* the squares that something lies over, the last ones too */
struct box { struct vec low, high; };

struct body_size { int points, triangles, groups, outer_groups, places, poses; double within; };

struct card_body {
    struct body_size size;
    bool is_grouped;
    struct groups groups;
    kept_room<float3, FETCHED> at_from, places_from;
    kept_room<struct ahead_of, FETCHED> of_from;
    kept_room<int, FETCHED> answers_to, inside_count_to;
    kept_room<struct grouped, ON_CARD> grouped;
    kept_room<float3, ON_CARD> at, places_at;
    kept_room<struct ahead_of, ON_CARD> of;
    kept_room<struct vec, ON_CARD> flat;
    kept_room<float3, ON_CARD> flat_roughly;
    kept_room<struct box, ON_CARD> boxes;
    kept_room<struct over, ON_CARD> overs, group_overs;
    kept_room<struct ball, ON_CARD> balls, group_balls;
    kept_room<int, ON_CARD> answers, inside, inside_count;
};

/* ---- Each pose: its points as she is seen from the front, and the box round them. One team of threads for each ---- */

__global__ static void lay_flat(struct body_size size, const float3 *at, const struct ahead_of *of, struct vec *flat, struct box *boxes)
{
    __shared__ struct box parts[THREADS];
    const int pose = blockIdx.x, me = threadIdx.x;
    struct box b = { vec_is(INFINITY, INFINITY, INFINITY), vec_is(-INFINITY, -INFINITY, -INFINITY) };
    for (int i = me; i < size.points; i += THREADS) {
        struct vec p = seen_flat(&of[pose], exactly(at[(size_t)pose * size.points + i]));
        flat[(size_t)pose * size.points + i] = p;
        b.low = less_of(b.low, p);
        b.high = more_of(b.high, p);
    }
    parts[me] = b;
    __syncthreads();
    if (me) return;
    for (int i = 1; i < THREADS; i++) { b.low = less_of(b.low, parts[i].low); b.high = more_of(b.high, parts[i].high); }
    boxes[pose] = b;
}

/* ---- Each triangle in each pose: the squares it lies over, and the ball round it; and of each group ---- */

__global__ static void look_over(struct body_size size, const struct grouped *grouped, const float3 *at, const struct vec *flat, const struct box *boxes, struct over *overs, struct ball *balls)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i >= (size_t)size.poses * size.triangles) return;
    const int pose = (int)(i / size.triangles);
    const struct grouped g = grouped[i % size.triangles];
    const struct box box = boxes[pose];
    const struct vec *f = flat + (size_t)pose * size.points;
    struct square from = look_square(less_of(less_of(f[g.corner.x], f[g.corner.y]), f[g.corner.z]), box.low), to = look_square(more_of(more_of(f[g.corner.x], f[g.corner.y]), f[g.corner.z]), box.low);
    overs[i] = { from.x, from.y, to.x, to.y };

    balls[i] = ball_of_triangle(at + (size_t)pose * size.points, g, long_is(minus(box.high, box.low)));
}

__global__ static void look_over_groups(struct body_size size, const struct grouped *grouped, const float3 *at, const struct over *overs, const struct ball *balls, struct over *group_overs, struct ball *group_balls)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i >= (size_t)size.poses * size.groups) return;
    const int pose = (int)(i / size.groups), first = (int)(i % size.groups) * IN_A_GROUP, after = min(first + IN_A_GROUP, size.triangles);
    const size_t of_pose = (size_t)pose * size.triangles;
    struct over all = overs[of_pose + first];
    for (int t = first + 1; t < after; t++) {
        const struct over o = overs[of_pose + t];
        all = { min(all.from_x, o.from_x), min(all.from_y, o.from_y), max(all.to_x, o.to_x), max(all.to_y, o.to_y) };
    }
    group_overs[i] = all;
    group_balls[i] = ball_of_group(at + (size_t)pose * size.points, grouped, balls + of_pose, first, after);
}

/* ---- Each place in each pose: whether it is in her ---- */

/* The points once more in floats, counted from the corner of the box round them: so each is off by half a last digit of how large that is at most. */
__device__ static float3 roughly(struct vec p, struct vec low) { return make_float3((float)(p.x - low.x), (float)(p.y - low.y), (float)(p.z - low.z)); }

__global__ static void lay_roughly(struct body_size size, const struct vec *flat, const struct box *boxes, float3 *flat_roughly)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i < (size_t)size.poses * size.points) flat_roughly[i] = roughly(flat[i], boxes[i / size.points].low);
}

__device__ static bool lies_over(struct over o, struct square is) { return is.x >= o.from_x && is.x <= o.to_x && is.y >= o.from_y && is.y <= o.to_y; }

/* Whether goes_through surely gives 0. In a box that is so large, what is asked is off by less than 2e-7 of that in each number here, and so each product of two by 2e-7 * 2 * large * wide
 * at most, wide being the largest number, and by three half last digits of its own. GOES_BY is three times what two such products add up to. What is that clear in floats
 * has the same sign in doubles. */
#define GOES_BY 4e-6f
#define IS_BEHIND 4e-7f                      /* of how large the box is */
__device__ static bool surely_goes_by(float3 at, float3 a, float3 b, float3 c, float large)
{
    a.x -= at.x, a.y -= at.y, b.x -= at.x, b.y -= at.y, c.x -= at.x, c.y -= at.y;
    if (fmaxf(fmaxf(a.z, b.z), c.z) - at.z < -IS_BEHIND * large) return true;    /* wherever it is hit, that lies behind the place */
    const float wide = fmaxf(fmaxf(fmaxf(fabsf(a.x), fabsf(a.y)), fmaxf(fabsf(b.x), fabsf(b.y))), fmaxf(fabsf(c.x), fabsf(c.y))), clear = GOES_BY * large * wide;
    const float u = b.x * c.y - b.y * c.x, v = c.x * a.y - c.y * a.x, w = a.x * b.y - a.y * b.x;
    return fminf(fminf(u, v), w) < -clear && fmaxf(fmaxf(u, v), w) > clear;
}

__global__ static void ask_inside(struct body_size size, const struct grouped *grouped, const float3 *places_at, const struct ahead_of *of, const struct vec *flat, const float3 *flat_roughly, const struct box *boxes,
                                  const struct over *overs, const struct over *group_overs, int *answers, int *inside, int *inside_count)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i >= (size_t)size.poses * size.places) return;
    const int pose = (int)(i / size.places);
    const struct box box = boxes[pose];
    const struct vec p = seen_flat(&of[pose], exactly(places_at[i]));
    answers[i] = -1;
    if (!is_in_box(p, box.low, box.high)) return;
    const struct square is = look_square(p, box.low);
    const struct over *over = overs + (size_t)pose * size.triangles, *group_over = group_overs + (size_t)pose * size.groups;
    const struct vec *f = flat + (size_t)pose * size.points;
    const float3 *rough = flat_roughly + (size_t)pose * size.points, p_roughly = roughly(p, box.low), all = roughly(box.high, box.low);
    const float large = fmaxf(fmaxf(all.x, all.y), all.z);
    int comes_out = 0;
    for (int g = 0; g < size.groups; g++) {
        if (!lies_over(group_over[g], is)) continue;
        for (int t = g * IN_A_GROUP; t < min((g + 1) * IN_A_GROUP, size.triangles); t++) {
            if (!lies_over(over[t], is)) continue;
            const int3 corner = grouped[t].corner;
            if (surely_goes_by(p_roughly, rough[corner.x], rough[corner.y], rough[corner.z], large)) continue;
            comes_out += goes_through(minus(f[corner.x], p), minus(f[corner.y], p), minus(f[corner.z], p));
        }
    }
    if (comes_out > 0) inside[atomicAdd(inside_count, 1)] = (int)i;
}

/* ---- Each place that is in her: which triangle is nearest ---- */

__global__ static void ask_nearest(struct body_size size, int count, const struct grouped *grouped, const float3 *at, const float3 *places_at, const struct ball *balls, const struct ball *group_balls, const int *inside, int *answers)
{
    const int n = blockIdx.x * THREADS + threadIdx.x;
    if (n >= count) return;
    const int i = inside[n], pose = i / size.places;
    const struct near_by her = { size.triangles, size.outer_groups, grouped, at + (size_t)pose * size.points, balls + (size_t)pose * size.triangles, group_balls + (size_t)pose * size.groups };
    const struct found best = nearest_of(her, exactly(places_at[i]), size.within, -1, [=](int a, int b) { return grouped[a].is < grouped[b].is; });
    answers[i] = best.is < 0 ? -1 : grouped[best.is].is;
}

/* ---- What the program calls ---- */

static struct card_body the_body;                            /* its room is kept until the program ends, and its groups until another body comes */

void body_end(struct card_body *body) { (void)body; }

struct card_body *body_begin(int points, int triangles, const int (*corners)[3], const bool *outer, int places, double within)
{
    struct card_body *b = &the_body;
    if (!b->inside_count.for_so_many(1) || !b->inside_count_to.for_so_many(1) || !b->grouped.for_so_many(triangles)) return NULL;
    if (!groups_are_of(&b->groups, points, triangles, corners, outer)) {
        if (!groups_begin(&b->groups, points, triangles, corners, outer)) return NULL;
        b->is_grouped = false;
    }
    b->size = { points, triangles, b->groups.count, b->groups.outer_count, places, 0, within };
    return b;
}

struct card_poses body_room(struct card_body *b, int poses)
{
    const size_t points = (size_t)poses * b->size.points, places = (size_t)poses * b->size.places, triangles = (size_t)poses * b->size.triangles, groups = (size_t)poses * b->size.groups;
    struct card_poses room = { NULL, NULL, NULL };
    if (!b->at_from.for_so_many(points) || !b->places_from.for_so_many(places) || !b->of_from.for_so_many(poses) || !b->answers_to.for_so_many(places)) return room;
    if (!b->at.for_so_many(points) || !b->places_at.for_so_many(places) || !b->of.for_so_many(poses) || !b->flat.for_so_many(points) || !b->flat_roughly.for_so_many(points) || !b->boxes.for_so_many(poses)) return room;
    if (!b->overs.for_so_many(triangles) || !b->balls.for_so_many(triangles) || !b->group_overs.for_so_many(groups) || !b->group_balls.for_so_many(groups)) return room;
    if (!b->answers.for_so_many(places) || !b->inside.for_so_many(places)) return room;
    room.body = (float (*)[3])b->at_from.at;
    room.places = (float (*)[3])b->places_from.at;
    room.of = b->of_from.at;
    return room;
}

const int *body_ask(struct card_body *b, int poses)
{
    b->size.poses = poses;
    const struct body_size s = b->size;
    const size_t points = (size_t)poses * s.points, places = (size_t)poses * s.places;
    if (!b->is_grouped) {
        groups_sort(&b->groups, b->at_from.at);
        if (!to_card(b->grouped, b->groups.those, s.triangles)) return NULL;
        b->is_grouped = true;
    }
    if (!to_card(b->at, b->at_from, points) || !to_card(b->places_at, b->places_from, places) || !to_card(b->of, b->of_from, poses)) return NULL;
    if (failed(cudaMemsetAsync(b->inside_count.at, 0, sizeof(int), 0))) return NULL;
    lay_flat<<<poses, THREADS>>>(s, b->at.at, b->of.at, b->flat.at, b->boxes.at);
    lay_roughly<<<teams_for(points), THREADS>>>(s, b->flat.at, b->boxes.at, b->flat_roughly.at);
    look_over<<<teams_for((size_t)poses * s.triangles), THREADS>>>(s, b->grouped.at, b->at.at, b->flat.at, b->boxes.at, b->overs.at, b->balls.at);
    look_over_groups<<<teams_for((size_t)poses * s.groups), THREADS>>>(s, b->grouped.at, b->at.at, b->overs.at, b->balls.at, b->group_overs.at, b->group_balls.at);
    ask_inside<<<teams_for(places), THREADS>>>(s, b->grouped.at, b->places_at.at, b->of.at, b->flat.at, b->flat_roughly.at, b->boxes.at, b->overs.at, b->group_overs.at, b->answers.at, b->inside.at, b->inside_count.at);
    if (failed(cudaGetLastError()) || !from_card(b->inside_count_to, b->inside_count, 1) || failed(cudaDeviceSynchronize())) return NULL;
    const int count = b->inside_count_to.at[0];
    if (count) ask_nearest<<<teams_for(count), THREADS>>>(s, count, b->grouped.at, b->at.at, b->places_at.at, b->balls.at, b->group_balls.at, b->inside.at, b->answers.at);
    if (failed(cudaGetLastError()) || !from_card(b->answers_to, b->answers, places) || failed(cudaDeviceSynchronize())) return NULL;
    return b->answers_to.at;
}
