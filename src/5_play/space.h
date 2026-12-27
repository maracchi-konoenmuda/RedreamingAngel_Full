/* space.h: places, turns and what takes a point from one space to another.
 * In:     metres and radians; y is up and the axes are left-handed, as in the game
 * Out:    the same
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include <math.h>

struct vector { float x, y, z; };
struct turn { float x, y, z, w; };              /* a quaternion, 1 long */
struct matrix { float row[3][4]; };             /* each row times (x, y, z, 1) gives one of the new x, y and z */
struct placement { struct vector position; struct turn turn; struct vector scale; };    /* as seen from the parent */

static inline float mix(float a, float b, float share) { return a + (b - a) * share; }

static inline struct vector cross(struct vector a, struct vector b)
{
    return (struct vector){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
}

static inline struct vector unit_vector(struct vector v)
{
    float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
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

/* What first the inner one does and then the outer one. */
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
