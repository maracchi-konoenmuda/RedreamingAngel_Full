/* both_ways.h: places and turns in the room, a triangle and a line through it, worked out by the same words in C and on the graphics card.
 * In:     metres, in doubles
 * Out:    the same, to the last digit, from either: all here is sums, products, quotients and roots, each of which both round to the nearest double,
 *         and in the order in which it is written. That holds only as long as nobody puts a product and a sum into one step (nvcc: -fmad=false)
 * Test:   tests/shared/test_in_body.c
 *
 * Read by C and by CUDA, which is C++: so no struct is made up in place, (struct vec){ ... }, and what is a number has its name by #define. */
#pragma once
#include <math.h>
#include <stdbool.h>

#ifdef __CUDACC__
#define BOTH_WAYS __host__ __device__ static inline
#else
#define BOTH_WAYS static inline
#endif

struct vec { double x, y, z; };

BOTH_WAYS struct vec vec_is(double x, double y, double z) { struct vec v; v.x = x; v.y = y; v.z = z; return v; }
BOTH_WAYS struct vec vec_of_floats(const float *k) { return vec_is(k[0], k[1], k[2]); }
BOTH_WAYS struct vec plus(struct vec a, struct vec b) { return vec_is(a.x + b.x, a.y + b.y, a.z + b.z); }
BOTH_WAYS struct vec minus(struct vec a, struct vec b) { return vec_is(a.x - b.x, a.y - b.y, a.z - b.z); }
BOTH_WAYS struct vec times(struct vec a, double by) { return vec_is(a.x * by, a.y * by, a.z * by); }
BOTH_WAYS double inner(struct vec a, struct vec b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
BOTH_WAYS struct vec across(struct vec a, struct vec b) { return vec_is(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
BOTH_WAYS double long_is(struct vec v) { return sqrt(inner(v, v)); }
BOTH_WAYS struct vec plus_times(struct vec a, struct vec b, double by) { return plus(a, times(b, by)); }
BOTH_WAYS struct vec unit_vec(struct vec v) { return times(v, 1 / fmax(long_is(v), 1e-12)); }
BOTH_WAYS struct vec less_of(struct vec a, struct vec b) { return vec_is(fmin(a.x, b.x), fmin(a.y, b.y), fmin(a.z, b.z)); }
BOTH_WAYS struct vec more_of(struct vec a, struct vec b) { return vec_is(fmax(a.x, b.x), fmax(a.y, b.y), fmax(a.z, b.z)); }

struct quat { double x, y, z, w; };                          /* a turn, 1 long */
BOTH_WAYS struct vec turn_vec(struct quat q, struct vec v)
{
    struct vec u = vec_is(q.x, q.y, q.z), t = times(across(u, v), 2);
    return plus(plus_times(v, t, q.w), across(u, t));
}

BOTH_WAYS struct quat quat_is(double x, double y, double z, double w) { struct quat q; q.x = x; q.y = y; q.z = z; q.w = w; return q; }
BOTH_WAYS struct quat unit_quat(struct quat q)
{
    double by = 1 / fmax(sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w), 1e-12);
    return quat_is(q.x * by, q.y * by, q.z * by, q.w * by);
}
BOTH_WAYS struct quat back(struct quat q) { return quat_is(-q.x, -q.y, -q.z, q.w); }
BOTH_WAYS struct quat both(struct quat a, struct quat b)     /* first b, then a */
{
    return quat_is(a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
                   a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}
/* The turn whose x, y and z are these three ways, each 1 long and square to the others. */
BOTH_WAYS struct quat turn_of_axes(struct vec x, struct vec y, struct vec z)
{
    const double of[4] = { x.x + y.y + z.z, x.x - y.y - z.z, y.y - x.x - z.z, z.z - x.x - y.y };
    int most = 0;
    for (int i = 1; i < 4; i++) if (of[i] > of[most]) most = i;
    const double big = sqrt(1 + of[most]) / 2, by = 0.25 / big;
    if (most == 0) return unit_quat(quat_is((y.z - z.y) * by, (z.x - x.z) * by, (x.y - y.x) * by, big));
    if (most == 1) return unit_quat(quat_is(big, (x.y + y.x) * by, (z.x + x.z) * by, (y.z - z.y) * by));
    if (most == 2) return unit_quat(quat_is((x.y + y.x) * by, big, (y.z + z.y) * by, (z.x - x.z) * by));
    return unit_quat(quat_is((z.x + x.z) * by, (y.z + z.y) * by, big, (x.y - y.x) * by));
}

/* ---- The spot of a triangle that is nearest to a place ---- */

BOTH_WAYS void shares_are(double *share, double a, double b, double c) { share[0] = a; share[1] = b; share[2] = c; }

/* A corner, on an edge, or within it. share: of each corner */
BOTH_WAYS void on_triangle(struct vec place, struct vec a, struct vec b, struct vec c, double *share)
{
    struct vec ab = minus(b, a), ac = minus(c, a), from_a = minus(place, a), from_b = minus(place, b), from_c = minus(place, c);
    double b_a = inner(ab, from_a), c_a = inner(ac, from_a), b_b = inner(ab, from_b), c_b = inner(ac, from_b), b_c = inner(ab, from_c), c_c = inner(ac, from_c);
    if (b_a <= 0 && c_a <= 0) { shares_are(share, 1, 0, 0); return; }
    if (b_b >= 0 && c_b <= b_b) { shares_are(share, 0, 1, 0); return; }
    if (c_c >= 0 && b_c <= c_c) { shares_are(share, 0, 0, 1); return; }
    double of_a = b_b * c_c - b_c * c_b, of_b = b_c * c_a - b_a * c_c, of_c = b_a * c_b - b_b * c_a;
    if (of_c <= 0 && b_a >= 0 && b_b <= 0) { double w = b_a / (b_a - b_b); shares_are(share, 1 - w, w, 0); return; }
    if (of_b <= 0 && c_a >= 0 && c_c <= 0) { double w = c_a / (c_a - c_c); shares_are(share, 1 - w, 0, w); return; }
    if (of_a <= 0 && c_b >= b_b && b_c >= c_c) { double w = (c_b - b_b) / (c_b - b_b + b_c - c_c); shares_are(share, 0, 1 - w, w); return; }
    double all = of_a + of_b + of_c;
    shares_are(share, of_a / all, of_b / all, of_c / all);
}

BOTH_WAYS struct vec spot_of_triangle(struct vec a, struct vec b, struct vec c, const double *share) { return plus(plus(times(a, share[0]), times(b, share[1])), times(c, share[2])); }
BOTH_WAYS struct vec way_to_triangle(struct vec place, struct vec a, struct vec b, struct vec c, double *share)    /* from the place to that spot */
{
    on_triangle(place, a, b, c, share);
    return minus(spot_of_triangle(a, b, c, share), place);
}

/* ---- What may be passed over ---- */

/* Whoever passes a triangle over, as all of it is further away than the best so far, has to know how far on_triangle may be off by its rounding. Where a place lies
 * right between two of its cases, the last one may give a corner a share below 0, by some errors of the products before it: each is off by 24 half last digits
 * of (edge * away)^2 at most, and a share by that divided by (twice the area)^2. The spot is off by that share of an edge. It is counted with 400 for 24, for all three
 * corners and then some. So a triangle that is no needle is off by less than MAY_BE_OFF, and a needle is never passed over. That is to be on the
 * safe side: among 30 million needles made up by chance none was off by that much. */
#define MAY_BE_OFF 1e-6                      /* m */
#define ROUNDING_IN_ALL (400 * 1.1102230246251565e-16)

BOTH_WAYS bool is_needle(struct vec a, struct vec b, struct vec c, double furthest)    /* furthest: m; no place that is asked for is further from it */
{
    struct vec ab = minus(b, a), ac = minus(c, a), bc = minus(c, b), out = across(ab, ac);
    double edge = fmax(fmax(long_is(ab), long_is(ac)), long_is(bc));
    return !(ROUNDING_IN_ALL * edge * edge * edge * furthest * furthest <= MAY_BE_OFF * inner(out, out));
}

/* ---- Straight ahead ---- */

struct ahead_of { struct vec middle, aside, up, ahead; };    /* where somebody is and which way she looks: three ways, each 1 long and square to the others */
struct square { int x, y; };                                 /* she is seen from the front, in squares */
#define SQUARE 0.02                                          /* m */

BOTH_WAYS struct vec seen_flat(const struct ahead_of *of, struct vec place)    /* x aside, y up and z ahead */
{
    struct vec way = minus(place, of->middle);
    return vec_is(inner(way, of->aside), inner(way, of->up), inner(way, of->ahead));
}
BOTH_WAYS bool is_in_box(struct vec p, struct vec low, struct vec high) { return p.x > low.x && p.y > low.y && p.z > low.z && p.x < high.x && p.y < high.y && p.z < high.z; }
BOTH_WAYS struct square look_square(struct vec p, struct vec low) { struct square s; s.x = (int)((p.x - low.x) / SQUARE); s.y = (int)((p.y - low.y) / SQUARE); return s; }

/* Whether a line straight ahead from a place goes through a triangle: 1 if it comes out of her there, -1 if it goes in. a, b, c: its corners as seen from the place. */
BOTH_WAYS int goes_through(struct vec a, struct vec b, struct vec c)
{
    double u = b.x * c.y - b.y * c.x, v = c.x * a.y - c.y * a.x, w = a.x * b.y - a.y * b.x, all = u + v + w;
    bool hits = (u >= 0 && v >= 0 && w >= 0) || (u <= 0 && v <= 0 && w <= 0);
    if (!hits || all == 0 || !((u * a.z + v * b.z + w * c.z) / all > 0)) return 0;
    return all > 0 ? 1 : -1;
}
