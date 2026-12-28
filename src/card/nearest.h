/* nearest.h: which triangle of a surface is nearest to a place, for one thread of the card. Whoever asks for very many places calls it from a kernel of its own.
 * In:     the triangles in groups (groups.h), where their corners are in a pose, and a ball round each and round each group, which are made here too
 * Out:    the nearest triangle, and how far that is
 * Test:   tests/shared/test_in_body.c
 *
 * A place looks at the ball round each group, then at that round each triangle of the groups that are left, then in floats at the way to the triangle, and exactly, in doubles, at the
 * few left of these. One is passed over only if it surely is further away than a triangle that was looked at exactly, with more to spare than all floats here can be off. */
#pragma once
#include "groups.h"
#include "both_ways.h"

struct ball { float x, y, z, wide; };        /* wide: INFINITY for a needle, which is never passed over; -INFINITY for what is not seen from outside, which always is */

__device__ static struct vec exactly(float3 v) { return vec_is(v.x, v.y, v.z); }

/* ---- The balls ---- */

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

__device__ static struct vec least_of(const float3 *v, int3 corner) { return less_of(less_of(exactly(v[corner.x]), exactly(v[corner.y])), exactly(v[corner.z])); }
__device__ static struct vec most_of(const float3 *v, int3 corner) { return more_of(more_of(exactly(v[corner.x]), exactly(v[corner.y])), exactly(v[corner.z])); }

__device__ static struct ball ball_of_triangle(const float3 *v, struct grouped g, double furthest)    /* v: the corners in that pose. furthest: m, as is_needle has it */
{
    struct ball ball = ball_round(least_of(v, g.corner), most_of(v, g.corner));
    if (g.outer) ball.wide = is_needle(exactly(v[g.corner.x]), exactly(v[g.corner.y]), exactly(v[g.corner.z]), furthest) ? INFINITY : (float)(furthest_of(v, g.corner, middle_of(ball)) * (1 + FLOATS_OFF));
    return ball;
}
__device__ static struct ball ball_of_group(const float3 *v, const struct grouped *grouped, const struct ball *balls, int first, int after)    /* balls: of its triangles, in that pose */
{
    struct vec low = vec_is(INFINITY, INFINITY, INFINITY), high = vec_is(-INFINITY, -INFINITY, -INFINITY);
    bool any = false, needle = false;
    for (int t = first; t < after; t++) {
        if (!grouped[t].outer) continue;
        any = true;
        needle = needle || balls[t].wide == INFINITY;
        low = less_of(low, least_of(v, grouped[t].corner));
        high = more_of(high, most_of(v, grouped[t].corner));
    }
    struct ball ball = { 0, 0, 0, -INFINITY };
    if (!any) return ball;
    ball = ball_round(low, high);
    double wide = 0;
    for (int t = first; t < after; t++) if (grouped[t].outer) wide = fmax(wide, furthest_of(v, grouped[t].corner, middle_of(ball)));
    ball.wide = needle ? INFINITY : (float)(wide * (1 + FLOATS_OFF));
    return ball;
}

/* ---- How far it is, in floats ---- */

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
/* A ball that is further cannot have a nearer one: once for on_triangle, once to spare, and as far as the place itself may be off in floats. */
__device__ static float limit_for(double best, double place_off) { return (float)((best + 2 * MAY_BE_OFF + place_off) * (1 + FLOATS_OFF)); }
#define HALF_DIGIT 6e-8                      /* of 1; the half last digit of a float, 2^-24 */

/* ---- The nearest ---- */

struct near_by {                             /* a surface in one pose */
    int triangles, groups;                   /* groups: those with any that are seen from outside */
    const struct grouped *grouped;
    const float3 *at;
    const struct ball *balls, *group_balls;
};
struct found { int is; double far; };        /* is: the triangle's number in the groups' order, or -1 */

__device__ static double far_to(const struct near_by &s, struct vec place, int t)
{
    double share[3];
    const int3 corner = s.grouped[t].corner;
    return long_is(way_to_triangle(place, exactly(s.at[corner.x]), exactly(s.at[corner.y]), exactly(s.at[corner.z]), share));
}
/* One to begin with that is near, whichever it is: the triangle whose middle is nearest, in the group whose middle is. */
__device__ static int any_near(const struct near_by &s, float3 p)
{
    int first = 0, begins = -1;
    float nearest = INFINITY;
    for (int g = 0; g < s.groups; g++) { const float far = far_to_middle(p, s.group_balls[g]); if (far < nearest) { nearest = far; first = g; } }
    nearest = INFINITY;
    for (int t = first * IN_A_GROUP; t < min((first + 1) * IN_A_GROUP, s.triangles); t++) { const float far = far_to_middle(p, s.balls[t]); if (far < nearest && s.grouped[t].outer) { nearest = far; begins = t; } }
    return begins;
}

/* Within so many metres. begins: one that may well be it, or -1. counts_before(a, b): of two that are equally near, whether a counts and not b; b may be the one that it begins with. */
template <typename COUNTS> __device__ static struct found nearest_of(const struct near_by &s, struct vec place, double within, int begins, const COUNTS &counts_before)
{
    const float3 p = make_float3((float)place.x, (float)place.y, (float)place.z);
    const double place_off = HALF_DIGIT * (fabs(place.x) + fabs(place.y) + fabs(place.z));
    struct found best = { -1, within };
    if (begins < 0) begins = any_near(s, p);
    if (begins >= 0) { const double far = far_to(s, place, begins); if (far < best.far) best = { begins, far }; }
    float limit = limit_for(best.far, place_off);
    for (int g = 0; g < s.groups; g++) {
        if (far_to_middle(p, s.group_balls[g]) - s.group_balls[g].wide > limit) continue;
        for (int t = g * IN_A_GROUP; t < min((g + 1) * IN_A_GROUP, s.triangles); t++) {
            if (t == begins || far_to_middle(p, s.balls[t]) - s.balls[t].wide > limit) continue;
            const int3 corner = s.grouped[t].corner;
            if (s.balls[t].wide != INFINITY && at_least(p, s.at[corner.x], s.at[corner.y], s.at[corner.z]) > limit) continue;
            const double far = far_to(s, place, t);
            if (!(far < best.far || (far == best.far && best.is >= 0 && counts_before(t, best.is)))) continue;
            best = { t, far };
            limit = limit_for(best.far, place_off);
        }
    }
    return best;
}
