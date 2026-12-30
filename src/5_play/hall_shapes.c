/* hall_shapes.c: simple shapes of our own for what the game has no part for.
 * In:     where a shape stands, and how large it is each way
 * Out:    its triangles in the hall's lists
 * Test:   tests/5_play/test_crowd.c */
#include "hall_shapes.h"

enum { SIDES = 8 };                        /* of a pillar: nobody stands so near that more are seen */

static void triangle(struct hall_set *s, const struct matrix *at, float3 a, float3 b, float3 c, uint material)
{
    a = place_from(at, a); b = place_from(at, b); c = place_from(at, c);
    const float3 faces = unit_vector(cross(way_between(a, b), way_between(a, c)));
    const struct hall_vertex v[3] = { { a, faces }, { b, faces }, { c, faces } };
    const uint first = (uint)s->vertices.count, corners[3] = { first, first + 1, first + 2 };
    hall_add(&s->vertices, v, 3, sizeof *v);
    hall_add(&s->corners, corners, 3, sizeof *corners);
    hall_add(&s->materials_of, &material, 1, sizeof material);
}

void hall_pillar(struct hall_set *s, struct matrix at, uint material)
{
    static const float HALF = 0.5f;
    for (int i = 0; i < SIDES; i++) {
        const float a = WHOLE_TURN * i / SIDES, b = WHOLE_TURN * (i + 1) / SIDES;
        const float3 low = { sinf(a), -HALF, cosf(a) }, high = { sinf(a), HALF, cosf(a) }, next_low = { sinf(b), -HALF, cosf(b) }, next_high = { sinf(b), HALF, cosf(b) };
        triangle(s, &at, low, next_low, next_high, material);
        triangle(s, &at, low, next_high, high, material);
        triangle(s, &at, low, (float3){ 0, -HALF, 0 }, next_low, material);
        triangle(s, &at, high, next_high, (float3){ 0, HALF, 0 }, material);
    }
}

static float3 half_way(float3 a, float3 b) { return unit_vector((float3){ a.x + b.x, a.y + b.y, a.z + b.z }); }    /* on the ball */

/* An icosahedron's 20 triangles, each cut in four. */
void hall_ball(struct hall_set *s, struct matrix at, uint material)
{
    enum { TRIANGLES = 20 };
    static const float LONG = 1.618034f;    /* the golden ratio: so its corners lie */
    const float3 corner[12] = { { 1, 0, -LONG }, { -1, 0, -LONG }, { 1, 0, LONG }, { -1, 0, LONG }, { 0, LONG, 1 }, { 0, LONG, -1 },
                                { 0, -LONG, 1 }, { 0, -LONG, -1 }, { -LONG, -1, 0 }, { -LONG, 1, 0 }, { LONG, -1, 0 }, { LONG, 1, 0 } };
    static const unsigned char OF[TRIANGLES][3] = { { 0, 11, 5 }, { 0, 5, 1 }, { 0, 1, 7 }, { 0, 7, 10 }, { 0, 10, 11 }, { 1, 5, 9 }, { 5, 11, 4 }, { 11, 10, 2 }, { 10, 7, 6 }, { 7, 1, 8 },
                                                    { 3, 9, 4 }, { 3, 4, 2 }, { 3, 2, 6 }, { 3, 6, 8 }, { 3, 8, 9 }, { 4, 9, 5 }, { 2, 4, 11 }, { 6, 2, 10 }, { 8, 6, 7 }, { 9, 8, 1 } };
    for (int i = 0; i < TRIANGLES; i++) {
        const float3 a = unit_vector(corner[OF[i][0]]), b = unit_vector(corner[OF[i][1]]), c = unit_vector(corner[OF[i][2]]);
        const float3 ab = half_way(a, b), bc = half_way(b, c), ca = half_way(c, a);
        triangle(s, &at, a, ab, ca, material);
        triangle(s, &at, ab, b, bc, material);
        triangle(s, &at, ca, bc, c, material);
        triangle(s, &at, ab, bc, ca, material);
    }
}
