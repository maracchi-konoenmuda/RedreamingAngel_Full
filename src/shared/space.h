/* space.h: places, turns and what takes a point from one space to another.
 * In:     metres and radians; y is up and the axes are left-handed, as in the game
 * Out:    the same
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include <math.h>

struct vector { float x, y, z; };
struct turn { float x, y, z, w; };              /* a quaternion, 1 long */
struct matrix { float row[3][4]; };             /* each row times (x, y, z, 1) gives one of the new x, y and z */
static const struct matrix WHERE_IT_IS = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } };    /* leaves everything there */
struct placement { struct vector position; struct turn turn; struct vector scale; };    /* as seen from the parent */
struct spot { float x, z, turn; };              /* on the floor, and which way she faces there: 0 is towards the audience, +z, and a quarter turn on is +x */

static inline float mix(float a, float b, float share) { return a + (b - a) * share; }

static inline struct vector cross(struct vector a, struct vector b)
{
    return (struct vector){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
}

static inline float dot(struct vector a, struct vector b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline float vector_length(struct vector v) { return sqrtf(dot(v, v)); }
static inline struct vector way_between(struct vector from, struct vector to) { return (struct vector){ to.x - from.x, to.y - from.y, to.z - from.z }; }

static inline struct vector unit_vector(struct vector v)
{
    float length = vector_length(v);
    return length > 0 ? (struct vector){ v.x / length, v.y / length, v.z / length } : v;
}

static inline struct vector mix_vectors(struct vector a, struct vector b, float share)
{
    return (struct vector){ mix(a.x, b.x, share), mix(a.y, b.y, share), mix(a.z, b.z, share) };
}

/* A turn can be written down in two ways, each the other times -1; between two it goes the short way round. */
static inline struct turn mix_turns(struct turn a, struct turn b, float share)
{
    float sign = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w < 0 ? -1.0f : 1.0f;
    struct turn t = { mix(a.x, sign * b.x, share), mix(a.y, sign * b.y, share), mix(a.z, sign * b.z, share), mix(a.w, sign * b.w, share) };
    float length = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z + t.w * t.w);
    if (!(length > 0)) return (struct turn){ .w = 1 };
    return (struct turn){ t.x / length, t.y / length, t.z / length, t.w / length };
}

static inline struct turn unit_turn(struct turn t) { return mix_turns(t, t, 0); }    /* 1 long again, after what computing left out */

static inline struct matrix matrix_of(const struct placement *p)
{
    struct turn q = p->turn;
    struct vector s = p->scale;
    return (struct matrix){ {
        { (1 - 2 * (q.y * q.y + q.z * q.z)) * s.x, 2 * (q.x * q.y - q.z * q.w) * s.y, 2 * (q.x * q.z + q.y * q.w) * s.z, p->position.x },
        { 2 * (q.x * q.y + q.z * q.w) * s.x, (1 - 2 * (q.x * q.x + q.z * q.z)) * s.y, 2 * (q.y * q.z - q.x * q.w) * s.z, p->position.y },
        { 2 * (q.x * q.z - q.y * q.w) * s.x, 2 * (q.y * q.z + q.x * q.w) * s.y, (1 - 2 * (q.x * q.x + q.y * q.y)) * s.z, p->position.z },
    } };
}

static inline struct vector place_from(const struct matrix *m, struct vector v)    /* of a place seen from there */
{
    return (struct vector){ m->row[0][0] * v.x + m->row[0][1] * v.y + m->row[0][2] * v.z + m->row[0][3], m->row[1][0] * v.x + m->row[1][1] * v.y + m->row[1][2] * v.z + m->row[1][3],
                            m->row[2][0] * v.x + m->row[2][1] * v.y + m->row[2][2] * v.z + m->row[2][3] };
}
static inline struct vector bone_place(const struct matrix *m) { return (struct vector){ m->row[0][3], m->row[1][3], m->row[2][3] }; }

static inline struct turn turn_about(struct vector axis, float angle)    /* axis: 1 long */
{
    float s = sinf(angle / 2);
    return (struct turn){ axis.x * s, axis.y * s, axis.z * s, cosf(angle / 2) };
}
static inline struct turn turn_round_up(float angle) { return (struct turn){ .y = sinf(angle / 2), .w = cosf(angle / 2) }; }
/* The least turn that takes one way into another; there is none if they are opposite. */
static inline struct turn turn_between(struct vector from, struct vector to)
{
    struct vector c = cross(from, to);
    float w = vector_length(from) * vector_length(to) + dot(from, to), length = sqrtf(dot(c, c) + w * w);
    return length > 0 ? (struct turn){ c.x / length, c.y / length, c.z / length, w / length } : (struct turn){ .w = 1 };
}
static inline float turned_by(struct turn t) { return 2 * atan2f(t.y, t.w); }    /* the other way round, of a turn round y */

/* Of turns, spots and matrices: what first the inner one does and then the outer one. */
static inline struct turn combine_turns(struct turn outer, struct turn inner)
{
    return (struct turn){ outer.w * inner.x + outer.x * inner.w + outer.y * inner.z - outer.z * inner.y,
                          outer.w * inner.y - outer.x * inner.z + outer.y * inner.w + outer.z * inner.x,
                          outer.w * inner.z + outer.x * inner.y - outer.y * inner.x + outer.z * inner.w,
                          outer.w * inner.w - outer.x * inner.x - outer.y * inner.y - outer.z * inner.z };
}
static inline struct turn turn_back(struct turn t) { return (struct turn){ -t.x, -t.y, -t.z, t.w }; }
static inline struct vector turned(struct turn t, struct vector v)
{
    struct turn q = combine_turns(combine_turns(t, (struct turn){ v.x, v.y, v.z, 0 }), turn_back(t));
    return (struct vector){ q.x, q.y, q.z };
}

static const float WHOLE_TURN = 6.28318531f, HALF_TURN = 3.14159265f;    /* radians */
static inline float short_way(float angle) { return remainderf(angle, WHOLE_TURN); }    /* between half of one to the one side and to the other */

static inline struct spot combine_spots(struct spot outer, struct spot inner)
{
    float sine = sinf(outer.turn), cosine = cosf(outer.turn);
    return (struct spot){ outer.x + cosine * inner.x + sine * inner.z, outer.z - sine * inner.x + cosine * inner.z, outer.turn + inner.turn };
}
/* What combine_spots makes into the spot again, with the one it is seen from as the outer one. */
static inline struct spot spot_seen_from(struct spot from, struct spot spot)
{
    float sine = sinf(from.turn), cosine = cosf(from.turn), x = spot.x - from.x, z = spot.z - from.z;
    return (struct spot){ cosine * x - sine * z, sine * x + cosine * z, short_way(spot.turn - from.turn) };
}

static inline struct matrix combine(const struct matrix *outer, const struct matrix *inner)
{
    struct matrix m;
    for (int i = 0; i < 3; i++)
        for (int k = 0; k < 4; k++) {
            m.row[i][k] = k == 3 ? outer->row[i][3] : 0;
            for (int j = 0; j < 3; j++) m.row[i][k] += outer->row[i][j] * inner->row[j][k];
        }
    return m;
}
