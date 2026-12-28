/* exact.h: places and turns in doubles. What is carried over goes through many steps, and floats would add up to more than can be told from a fault.
 * In:     metres and radians; y is up and the axes are left-handed, as in the game
 * Out:    the same
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "space.h"
#include <math.h>
#include <stdbool.h>

struct vec { double x, y, z; };
struct quat { double x, y, z, w; };             /* a turn, 1 long */

static const double HALF_ROUND = 3.14159265358979323846, DEGREES = 57.29577951308232;    /* radians; degrees in one of them */
static const struct quat NO_TURN = { 0, 0, 0, 1 };
static const struct vec UPWARDS = { 0, 1, 0 };

static inline struct vec vec_of(const double *k) { return (struct vec){ k[0], k[1], k[2] }; }
static inline struct vec plus(struct vec a, struct vec b) { return (struct vec){ a.x + b.x, a.y + b.y, a.z + b.z }; }
static inline struct vec minus(struct vec a, struct vec b) { return (struct vec){ a.x - b.x, a.y - b.y, a.z - b.z }; }
static inline struct vec times(struct vec a, double by) { return (struct vec){ a.x * by, a.y * by, a.z * by }; }
static inline struct vec plus_times(struct vec a, struct vec b, double by) { return plus(a, times(b, by)); }
static inline struct vec mix_vecs(struct vec a, struct vec b, double share) { return plus(times(a, 1 - share), times(b, share)); }
static inline double inner(struct vec a, struct vec b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline struct vec across(struct vec a, struct vec b) { return (struct vec){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static inline double long_is(struct vec v) { return sqrt(inner(v, v)); }
static inline struct vec unit_vec(struct vec v) { return times(v, 1 / fmax(long_is(v), 1e-12)); }
static inline double limit(double v, double least, double most) { return v < least ? least : v > most ? most : v; }
static inline struct vec without(struct vec v, struct vec way) { return minus(v, times(way, inner(v, way))); }    /* what of it is square to a way that is 1 long */

static inline struct quat unit_quat(struct quat q)
{
    double by = 1 / fmax(sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w), 1e-12);
    return (struct quat){ q.x * by, q.y * by, q.z * by, q.w * by };
}
static inline struct vec exactly(struct vector v) { return (struct vec){ v.x, v.y, v.z }; }
static inline struct quat turn_exactly(struct turn t) { return unit_quat((struct quat){ t.x, t.y, t.z, t.w }); }
static inline double alike(struct quat a, struct quat b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }
static inline struct quat other_way(struct quat q) { return (struct quat){ -q.x, -q.y, -q.z, -q.w }; }    /* the same turn, written down the other way */
static inline struct quat near_to(struct quat q, struct quat to) { return alike(q, to) < 0 ? other_way(q) : q; }
static inline struct quat back(struct quat q) { return (struct quat){ -q.x, -q.y, -q.z, q.w }; }
static inline struct quat both(struct quat a, struct quat b)    /* first b, then a */
{
    return (struct quat){ a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
                          a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z };
}
static inline struct vec turn_vec(struct quat q, struct vec v)
{
    struct vec u = { q.x, q.y, q.z }, t = times(across(u, v), 2);
    return plus(plus_times(v, t, q.w), across(u, t));
}

/* From one turn to another by that share, the short way and evenly. */
static inline struct quat mix_quats(struct quat a, struct quat b, double share)
{
    b = near_to(b, a);
    double is = limit(alike(a, b), 0, 1), apart = acos(is), of_a = 1 - share, of_b = share;
    if (apart >= 1e-5) { of_a = sin((1 - share) * apart) / sin(apart); of_b = sin(share * apart) / sin(apart); }
    return unit_quat((struct quat){ a.x * of_a + b.x * of_b, a.y * of_a + b.y * of_b, a.z * of_a + b.z * of_b, a.w * of_a + b.w * of_b });
}
static inline struct quat shortest(struct vec from, struct vec to)    /* the least turn that takes the one way into the other */
{
    struct vec a = unit_vec(from), b = unit_vec(to), c = across(a, b);
    return unit_quat((struct quat){ c.x, c.y, c.z, 1 + inner(a, b) });
}

/* A turn as a line: it goes about the line by as many radians as that is long. */
static inline struct quat turn_of(struct vec line)
{
    double far = long_is(line), by = far < 1e-7 ? 0.5 : sin(far / 2) / far;
    return (struct quat){ line.x * by, line.y * by, line.z * by, cos(far / 2) };
}
static inline struct vec line_of(struct quat q)
{
    if (q.w < 0) q = other_way(q);
    struct vec v = { q.x, q.y, q.z };
    double sine = long_is(v);
    return times(v, sine < 1e-7 ? 2 : 2 * atan2(sine, q.w) / sine);
}
static inline struct quat turn_by_share(struct quat from, struct quat to, double share) { return both(turn_of(times(line_of(both(to, back(from))), share)), from); }
static inline struct quat turn_up(double angle) { return (struct quat){ 0, sin(angle / 2), 0, cos(angle / 2) }; }    /* about the upright line */

/* The turn whose x, y and z are these three ways, each 1 long and square to the others. */
static inline struct quat turn_of_axes(struct vec x, struct vec y, struct vec z)
{
    double of[4] = { x.x + y.y + z.z, x.x - y.y - z.z, y.y - x.x - z.z, z.z - x.x - y.y };
    int most = 0;
    for (int i = 1; i < 4; i++) if (of[i] > of[most]) most = i;
    double big = sqrt(1 + of[most]) / 2, by = 0.25 / big;
    struct quat q = most == 0 ? (struct quat){ (y.z - z.y) * by, (z.x - x.z) * by, (x.y - y.x) * by, big }
                  : most == 1 ? (struct quat){ big, (x.y + y.x) * by, (z.x + x.z) * by, (y.z - z.y) * by }
                  : most == 2 ? (struct quat){ (x.y + y.x) * by, big, (y.z + z.y) * by, (z.x - x.z) * by }
                              : (struct quat){ (z.x + x.z) * by, (y.z + z.y) * by, big, (x.y - y.x) * by };
    return unit_quat(q);
}
static inline struct quat turn_of_two(struct vec first, struct vec second) { return turn_of_axes(first, second, across(first, second)); }    /* its x and its y */

static inline double eased(double x)    /* from 0 to 1, and as slow at both ends */
{
    x = limit(x, 0, 1);
    return x * x * (3 - 2 * x);
}
static inline double fades(double x, double from, double to) { return 1 - eased((x - from) / (to - from)); }    /* 1 up to the first, 0 from the second on */
static inline double same_round(double angle) { return angle - 2 * HALF_ROUND * floor(angle / (2 * HALF_ROUND) + 0.5); }    /* radians, from -half a round to half a round */
static inline double thousandth(double value) { return floor(value * 1000 + 0.5) / 1000; }    /* so exactly the earlier movement had sizes; a finer one would only move it */
