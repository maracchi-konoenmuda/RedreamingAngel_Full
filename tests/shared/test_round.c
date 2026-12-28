/* test_round.c: the curved patch over a triangle: on a made-up ball of 20 triangles, on a flat one, on a straight and on a curved edge, and where two of them meet.
 * In:     src/shared/round.h
 * Out:    ends with 1 if anything is wrong */
#include "../../src/shared/round.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }
static struct f3 unit_f3(struct f3 a) { return f3_mix(a, 1 / f3_long(a), a, 0); }
static float apart(struct f3 a, struct f3 b) { return f3_long(f3_mix(a, 1, b, -1)); }
enum { CUTS = 4 };

/* A ball of 20 triangles, 1 m from its middle: how far its surface is from the true ball, flat and round. */
static void a_ball(void)
{
    const float g = 1.618034f;
    const struct f3 corner[12] = { { -1, g, 0 }, { 1, g, 0 }, { -1, -g, 0 }, { 1, -g, 0 }, { 0, -1, g }, { 0, 1, g }, { 0, -1, -g }, { 0, 1, -g }, { g, 0, -1 }, { g, 0, 1 }, { -g, 0, -1 }, { -g, 0, 1 } };
    const int of[20][3] = { { 0, 11, 5 }, { 0, 5, 1 }, { 0, 1, 7 }, { 0, 7, 10 }, { 0, 10, 11 }, { 1, 5, 9 }, { 5, 11, 4 }, { 11, 10, 2 }, { 10, 7, 6 }, { 7, 1, 8 },
                            { 3, 9, 4 }, { 3, 4, 2 }, { 3, 2, 6 }, { 3, 6, 8 }, { 3, 8, 9 }, { 4, 9, 5 }, { 2, 4, 11 }, { 6, 2, 10 }, { 8, 6, 7 }, { 9, 8, 1 } };
    const uint32_t kind[6] = { EDGE_ROUND, EDGE_ROUND, EDGE_ROUND, EDGE_ROUND, EDGE_ROUND, EDGE_ROUND };
    float flat_off = 0, round_off = 0;
    for (int t = 0; t < 20; t++) {
        struct f3 at[3], way[6];
        for (int i = 0; i < 3; i++) { at[i] = unit_f3(corner[of[t][i]]); way[2 * i] = way[2 * i + 1] = at[i]; }
        for (int a = 0; a <= CUTS; a++) for (int b = 0; a + b <= CUTS; b++) {
            float u = (float)a / CUTS, v = (float)b / CUTS;
            flat_off = fmaxf(flat_off, fabsf(f3_long(f3_mix(f3_mix(at[0], u, at[1], v), 1, at[2], 1 - u - v)) - 1));
            round_off = fmaxf(round_off, fabsf(f3_long(round_place(at, way, kind, u, v)) - 1));
        }
    }
    printf("    a ball of 20 triangles, 1 m from its middle: %.0f mm off when flat, %.0f mm when round\n", 1000 * flat_off, 1000 * round_off);
    check(flat_off > 0.19f && round_off * 5 < flat_off, "a ball of few triangles comes at least 5 times nearer to a true ball");
}

static void flat_and_sharp(void)
{
    const struct f3 at[3] = { { 0, 0, 0 }, { 0.03f, 0, 0 }, { 0, 0.02f, 0 } }, up = { 0, 0, 1 }, aslant = unit_f3(f3_is(0.5f, 0, 1));
    const struct f3 ups[6] = { up, up, up, up, up, up }, slants[6] = { aslant, aslant, aslant, aslant, aslant, aslant };
    uint32_t round[6], straight[6];
    for (int i = 0; i < 6; i++) { round[i] = EDGE_ROUND; straight[i] = EDGE_STRAIGHT; }
    bool stays_flat = true, stays_sharp = true;
    for (int a = 0; a <= CUTS; a++) for (int b = 0; a + b <= CUTS; b++) {
        float u = (float)a / CUTS, v = (float)b / CUTS;
        struct f3 there = f3_mix(f3_mix(at[0], u, at[1], v), 1, at[2], 1 - u - v);
        stays_flat &= apart(round_place(at, ups, round, u, v), there) < 1e-7f;
        stays_sharp &= apart(round_place(at, slants, straight, u, v), there) < 1e-7f;
    }
    check(stays_flat, "what is flat stays flat");
    check(stays_sharp, "a triangle with straight edges stays where it is");
}

/* Two triangles lean against each other over an edge of each kind; the second has its corners in another order. */
static void two_that_meet(void)
{
    const struct f3 a = { 0, 0, 0 }, b = { 0, 0, 0.03f }, one = { 0.02f, 0.004f, 0.01f }, other = { -0.015f, -0.01f, 0.02f };
    const struct f3 way_a[3] = { unit_f3(f3_is(0.3f, 1, -0.4f)), unit_f3(f3_is(0.2f, 0.1f, 1)), { 0, 0, 0 } }, way_b[3] = { unit_f3(f3_is(-0.1f, 1, 0.5f)), unit_f3(f3_is(0.3f, 0, -1)), { 0, 0, 0 } };
    const struct f3 any = { 0, 1, 0 };
    float gap = 0, bent[3] = { 0 };
    for (uint32_t k = EDGE_ROUND; k <= EDGE_STRAIGHT; k++) {
        const struct f3 at_1[3] = { a, b, one }, at_2[3] = { other, b, a };    /* the edge is 0 to 1 here, and 2 to 1 there */
        const struct f3 way_1[6] = { way_a[k], any, any, way_b[k], any, any }, way_2[6] = { any, any, way_b[k], any, any, way_a[k] };
        const uint32_t kind_1[6] = { k, EDGE_ROUND, EDGE_ROUND, k, EDGE_ROUND, EDGE_ROUND }, kind_2[6] = { EDGE_ROUND, EDGE_ROUND, k, EDGE_ROUND, EDGE_ROUND, k };
        for (int i = 0; i <= CUTS; i++) {
            float s = (float)i / CUTS;
            struct f3 p = round_place(at_1, way_1, kind_1, 1 - s, s), q = round_place(at_2, way_2, kind_2, 0, s);
            gap = fmaxf(gap, apart(p, q));
            bent[k] = fmaxf(bent[k], apart(p, f3_mix(a, 1 - s, b, s)));
        }
    }
    check(gap < 1e-7f, "two triangles that share an edge meet without a gap, whatever its kind");
    check(bent[EDGE_ROUND] > 0.0005f && bent[EDGE_LINE] > 0.0005f && bent[EDGE_STRAIGHT] < 1e-7f, "a round edge and a line bend, a straight one does not");
}

static void nothing_to_go_by(void)
{
    const struct f3 at[3] = { { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 } }, none[6] = { { 0, 0, 0 } };
    uint32_t kind[6] = { EDGE_ROUND, EDGE_LINE, EDGE_ROUND, EDGE_LINE, EDGE_STRAIGHT, EDGE_ROUND };
    struct f3 p = round_place(at, none, kind, 0.25f, 0.5f);
    check(apart(p, at[0]) < 1e-6f, "a triangle without any size, and ways that are none, give its own place");
}

int main(void)
{
    a_ball();
    flat_and_sharp();
    two_that_meet();
    nothing_to_go_by();
    printf("    %d passed, %d failed\n", passed, failed);
    return failed != 0;
}
