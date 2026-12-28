/* in_body.cu: which of many places are in somebody's body as it is drawn, and which triangle of her surface each is nearest to, in many poses at once.
 * In:     the triangles of her body; for each pose where their corners are, which way she looks, and the places
 * Out:    of each place the nearest triangle, or -1 if it is not in her or none is near enough
 * Test:   tests/shared/test_in_body.c
 *
 * src/shared/in_body.c does the same on the processor's cores, and both have to give the same. So what decides is worked out in doubles by both_ways.h, which both read.
 * Here each place first looks at groups of triangles that lie side by side, then roughly at each triangle of the groups that are left, and exactly at the few left of these:
 *     whether it is in her: at the squares that a triangle lies over, the same whole numbers as in C, and that a group does; then whether a line straight ahead clearly
 *     goes by, in floats, as the card is 64 times as quick in these as in doubles;
 *     which is nearest: at a ball round each, and then at the way to the triangle, in floats. One is passed over only if it surely is further away than a triangle that
 *     was looked at exactly, with more to spare than all floats here can be off. */
#include "in_body.h"
#include "groups.h"
#include "kept_room.h"

struct over { int from_x, from_y, to_x, to_y; };             /* the squares that something lies over, the last ones too */
struct box { struct vec low, high; };
struct ball { float x, y, z, wide; };                        /* wide: INFINITY for a needle, which is never passed over; -INFINITY for what is not seen from outside, which always is */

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

__device__ static struct vec exactly(float3 v) { return vec_is(v.x, v.y, v.z); }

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

/* Floats are off by at most half a last digit in each step, and asking of a ball takes six steps. */
#define FLOATS_OFF 1e-6                      /* of 1; more than ten times what those steps add up to */

__device__ static double far_from(float3 v, struct vec middle) { return long_is(minus(exactly(v), middle)); }
__device__ static double furthest_of(const float3 *v, int3 corner, struct vec middle) { return fmax(fmax(far_from(v[corner.x], middle), far_from(v[corner.y], middle)), far_from(v[corner.z], middle)); }
__device__ static struct ball ball_round(struct vec low, struct vec high)    /* not wide yet */
{
    struct ball b = { (float)((low.x + high.x) * 0.5), (float)((low.y + high.y) * 0.5), (float)((low.z + high.z) * 0.5), -INFINITY };
    return b;
}
__device__ static struct vec middle_of(struct ball b) { return vec_is(b.x, b.y, b.z); }    /* as it is in floats, so that the ball is right round that */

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

    const float3 *v = at + (size_t)pose * size.points;
    struct vec a = exactly(v[g.corner.x]), b = exactly(v[g.corner.y]), c = exactly(v[g.corner.z]);
    struct ball ball = ball_round(less_of(less_of(a, b), c), more_of(more_of(a, b), c));
    if (g.outer) ball.wide = is_needle(a, b, c, long_is(minus(box.high, box.low))) ? INFINITY : (float)(furthest_of(v, g.corner, middle_of(ball)) * (1 + FLOATS_OFF));
    balls[i] = ball;
}

__global__ static void look_over_groups(struct body_size size, const struct grouped *grouped, const float3 *at, const struct over *overs, const struct ball *balls, struct over *group_overs, struct ball *group_balls)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i >= (size_t)size.poses * size.groups) return;
    const int pose = (int)(i / size.groups), first = (int)(i % size.groups) * IN_A_GROUP, after = min(first + IN_A_GROUP, size.triangles);
    const size_t of_pose = (size_t)pose * size.triangles;
    const float3 *v = at + (size_t)pose * size.points;
    struct over all = overs[of_pose + first];
    struct vec low = vec_is(INFINITY, INFINITY, INFINITY), high = vec_is(-INFINITY, -INFINITY, -INFINITY);
    bool any = false, needle = false;
    for (int t = first; t < after; t++) {
        const struct over o = overs[of_pose + t];
        all = { min(all.from_x, o.from_x), min(all.from_y, o.from_y), max(all.to_x, o.to_x), max(all.to_y, o.to_y) };
        const struct grouped g = grouped[t];
        if (!g.outer) continue;
        any = true;
        needle = needle || balls[of_pose + t].wide == INFINITY;
        low = less_of(low, less_of(less_of(exactly(v[g.corner.x]), exactly(v[g.corner.y])), exactly(v[g.corner.z])));
        high = more_of(high, more_of(more_of(exactly(v[g.corner.x]), exactly(v[g.corner.y])), exactly(v[g.corner.z])));
    }
    group_overs[i] = all;
    struct ball ball = { 0, 0, 0, -INFINITY };
    if (any) {
        ball = ball_round(low, high);
        double wide = 0;
        for (int t = first; t < after; t++) if (grouped[t].outer) wide = fmax(wide, furthest_of(v, grouped[t].corner, middle_of(ball)));
        ball.wide = needle ? INFINITY : (float)(wide * (1 + FLOATS_OFF));
    }
    group_balls[i] = ball;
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

__device__ static double far_to(struct vec place, const float3 *v, int3 corner)
{
    double share[3];
    return long_is(way_to_triangle(place, exactly(v[corner.x]), exactly(v[corner.y]), exactly(v[corner.z]), share));
}
__device__ static float far_to_middle(float3 place, struct ball b)
{
    float x = place.x - b.x, y = place.y - b.y, z = place.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}
__device__ static float3 less(float3 a, float3 b) { return make_float3(a.x - b.x, a.y - b.y, a.z - b.z); }
__device__ static float along(float3 a, float3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
/* About the way from a place to the nearest spot of a triangle, whose corners are seen from the place: as on_triangle has it, in floats, so for a needle it may be any way. */
__device__ static float3 about_way(float3 a, float3 b, float3 c)
{
    const float3 ab = less(b, a), ac = less(c, a);
    const float b_a = -along(ab, a), c_a = -along(ac, a), b_b = -along(ab, b), c_b = -along(ac, b), b_c = -along(ab, c), c_c = -along(ac, c);
    if (b_a <= 0 && c_a <= 0) return a;
    if (b_b >= 0 && c_b <= b_b) return b;
    if (c_c >= 0 && b_c <= c_c) return c;
    const float of_a = b_b * c_c - b_c * c_b, of_b = b_c * c_a - b_a * c_c, of_c = b_a * c_b - b_b * c_a;
    float to_b, to_c;
    if (of_c <= 0 && b_a >= 0 && b_b <= 0) to_b = b_a / (b_a - b_b), to_c = 0;
    else if (of_b <= 0 && c_a >= 0 && c_c <= 0) to_b = 0, to_c = c_a / (c_a - c_c);
    else if (of_a <= 0 && c_b >= b_b && b_c >= c_c) to_c = (c_b - b_b) / (c_b - b_b + b_c - c_c), to_b = 1 - to_c;
    else { const float all = of_a + of_b + of_c; to_b = of_b / all, to_c = of_c / all; }
    return make_float3(a.x + ab.x * to_b + ac.x * to_c, a.y + ab.y * to_b + ac.y * to_c, a.z + ab.z * to_b + ac.z * to_c);
}
/* So far away a triangle is at least: whichever way one looks, no spot of it is nearer than its first corner that way. If that is the way to its nearest spot, it is as far as that, and
 * for any other way it is only less, so an error in the way does no harm. That of the products along it is taken off: it is less than five half last digits of how far the corners are. */
__device__ static float at_least(float3 place, float3 a, float3 b, float3 c)
{
    a = less(a, place), b = less(b, place), c = less(c, place);
    const float3 way = about_way(a, b, c);
    const float furthest = sqrtf(fmaxf(fmaxf(along(a, a), along(b, b)), along(c, c)));
    return fminf(fminf(along(way, a), along(way, b)), along(way, c)) / sqrtf(along(way, way)) - (float)FLOATS_OFF * furthest;    /* no number if there is no way; then it is not passed over */
}
__device__ static float limit_for(double best) { return (float)((best + 2 * MAY_BE_OFF) * (1 + FLOATS_OFF)); }    /* a ball that is further cannot have a nearer one: once for on_triangle, once to spare */

__global__ static void ask_nearest(struct body_size size, int count, const struct grouped *grouped, const float3 *at, const float3 *places_at, const struct ball *balls, const struct ball *group_balls, const int *inside, int *answers)
{
    const int n = blockIdx.x * THREADS + threadIdx.x;
    if (n >= count) return;
    const int i = inside[n], pose = i / size.places;
    const float3 p = places_at[i], *v = at + (size_t)pose * size.points;
    const struct ball *ball = balls + (size_t)pose * size.triangles, *group_ball = group_balls + (size_t)pose * size.groups;
    const struct vec place = exactly(p);

    /* One to begin with that is near, whichever it is: the triangle whose middle is nearest, in the group whose middle is. */
    int first = 0, begins = -1;
    float nearest = INFINITY;
    for (int g = 0; g < size.outer_groups; g++) { const float far = far_to_middle(p, group_ball[g]); if (far < nearest) { nearest = far; first = g; } }
    nearest = INFINITY;
    for (int t = first * IN_A_GROUP; t < min((first + 1) * IN_A_GROUP, size.triangles); t++) { const float far = far_to_middle(p, ball[t]); if (far < nearest && grouped[t].outer) { nearest = far; begins = t; } }
    double best = size.within;
    int is = -1;
    if (begins >= 0) { const double far = far_to(place, v, grouped[begins].corner); if (far < best) { best = far; is = grouped[begins].is; } }

    float limit = limit_for(best);
    for (int g = 0; g < size.outer_groups; g++) {
        if (far_to_middle(p, group_ball[g]) - group_ball[g].wide > limit) continue;
        for (int t = g * IN_A_GROUP; t < min((g + 1) * IN_A_GROUP, size.triangles); t++) {
            if (t == begins || far_to_middle(p, ball[t]) - ball[t].wide > limit) continue;
            const int3 corner = grouped[t].corner;
            if (ball[t].wide != INFINITY && at_least(p, v[corner.x], v[corner.y], v[corner.z]) > limit) continue;
            const double far = far_to(place, v, corner);
            if (!(far < best || (far == best && grouped[t].is < is))) continue;
            best = far;
            is = grouped[t].is;
            limit = limit_for(best);
        }
    }
    answers[i] = is;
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
