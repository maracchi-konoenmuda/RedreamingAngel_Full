/* round.h: where a point of the finer surface is: on a curved patch over one of the triangles of a figure, as her pose has its three corners.
 * In:     where the three corners are in the pose, and at both ends of each edge which way the surface goes there
 * Out:    the place of any point of the patch
 * Test:   tests/shared/test_round.c
 *
 * Read by C and by CUDA, which is C++. So no struct is made up in place, and all is in floats, as it is for looks alone.
 *
 * The patch is a PN triangle (Vlachos, Peters, Boyd and Mitchell, "Curved PN Triangles", 2001): it goes through the three corners, and each edge is a curve that
 * hangs on its own two ends alone. So two triangles meet without a gap as long as both say the same of the edge that they share. But the edges are arcs, see round_pull. */
#pragma once
#include <math.h>
#include <stdint.h>

#ifdef __CUDACC__
#define ROUND_WAYS __host__ __device__ static inline
#else
#define ROUND_WAYS static inline
#endif

/* How an edge leaves a corner.
 * EDGE_ROUND:    the surface goes on evenly on the other side of the edge. way: which way is out at the corner, 1 long
 * EDGE_LINE:     the edge is sharp or open, and part of a line that goes on evenly. way: which way the line leaves the corner, towards the other end, 1 long
 * EDGE_STRAIGHT: neither; the edge leaves the corner straight to the other end */
enum edge_kind { EDGE_ROUND, EDGE_LINE, EDGE_STRAIGHT };

struct f3 { float x, y, z; };
struct edge_end { struct f3 way; uint32_t kind; };

/* One triangle of a part. corner: vertices of that part. end[2 * i]: of the edge from corner i to the next, i + 1, as it leaves corner i; end[2 * i + 1]: of the edge from corner i to the one
 * after that, i + 2, as it leaves corner i. The ways are as she is built; each goes along with the bones that carry its corner. */
struct round_triangle { uint32_t corner[3]; struct edge_end end[6]; };

/* One point of the finer surface. share: of the first two corners; the third has the rest. spot: points at the same place of her surface have the same one, though texture or light may break there. */
struct round_point { uint32_t triangle; float share[2]; uint32_t spot; };

/* No edge is bent out further than this share of its length at a third of it, as one of a ball of 20 triangles is: a surface that folds sharply in a pose would swell there otherwise. */
#define ROUND_MOST 0.2f

ROUND_WAYS struct f3 f3_is(float x, float y, float z) { struct f3 v; v.x = x; v.y = y; v.z = z; return v; }
ROUND_WAYS struct f3 f3_mix(struct f3 a, float by_a, struct f3 b, float by_b) { return f3_is(a.x * by_a + b.x * by_b, a.y * by_a + b.y * by_b, a.z * by_a + b.z * by_b); }
ROUND_WAYS float f3_inner(struct f3 a, struct f3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
ROUND_WAYS float f3_long(struct f3 a) { return sqrtf(f3_inner(a, a)); }

/* The point that pulls the edge near one corner, on its way to the other. way: turned as the pose has it, 1 long or nothing at all.
 * The edge leaves the corner along the surface, or along the line. How far the pull reaches is what an arc of a circle asks for (4/3 of the tangent of a quarter of its angle, by the radius),
 * written with what is known at this end alone: length * 2/3 / (1 + straight), where straight is the cosine between the edge and the way it leaves. So fingers and arms get round, not only rounder. */
ROUND_WAYS struct f3 round_pull(struct f3 from, struct f3 to, struct f3 way, uint32_t kind)
{
    struct f3 along = f3_mix(to, 1, from, -1), leaves = way, out = f3_is(0, 0, 0);
    float length = f3_long(along), leaves_long, straight, off;
    if (kind == EDGE_ROUND) leaves = f3_mix(along, 1, way, -f3_inner(along, way));
    leaves_long = f3_long(leaves);
    if (kind != EDGE_STRAIGHT && length > 1e-9f && leaves_long > 1e-3f * (kind == EDGE_ROUND ? length : 1)) {
        straight = fmaxf(f3_inner(leaves, along) / (leaves_long * length), 0);
        out = f3_mix(leaves, length * (2.0f / 3) / ((1 + straight) * leaves_long), along, -1.0f / 3);
    }
    off = f3_long(out);
    if (off > ROUND_MOST * length) out = f3_mix(out, ROUND_MOST * length / off, out, 0);
    return f3_mix(f3_mix(from, 2.0f / 3, to, 1.0f / 3), 1, out, 1);
}

/* at: the three corners in the pose; way: of the six ends, in the pose; kind: of each; u, v: the shares of the first two corners. */
ROUND_WAYS struct f3 round_place(const struct f3 *at, const struct f3 *way, const uint32_t *kind, float u, float v)
{
    float w = 1 - u - v;
    struct f3 ab = round_pull(at[0], at[1], way[0], kind[0]), ac = round_pull(at[0], at[2], way[1], kind[1]);
    struct f3 bc = round_pull(at[1], at[2], way[2], kind[2]), ba = round_pull(at[1], at[0], way[3], kind[3]);
    struct f3 ca = round_pull(at[2], at[0], way[4], kind[4]), cb = round_pull(at[2], at[1], way[5], kind[5]);
    struct f3 edges = f3_mix(f3_mix(f3_mix(ab, 1, ac, 1), 1, f3_mix(bc, 1, ba, 1), 1), 1.0f / 6, f3_mix(ca, 1, cb, 1), 1.0f / 6);
    struct f3 corners = f3_mix(f3_mix(at[0], 1, at[1], 1), 1.0f / 3, at[2], 1.0f / 3), middle = f3_mix(edges, 1.5f, corners, -0.5f);
    struct f3 p = f3_mix(f3_mix(at[0], u * u * u, at[1], v * v * v), 1, at[2], w * w * w);
    p = f3_mix(p, 1, f3_mix(ab, 3 * u * u * v, ba, 3 * u * v * v), 1);
    p = f3_mix(p, 1, f3_mix(bc, 3 * v * v * w, cb, 3 * v * w * w), 1);
    p = f3_mix(p, 1, f3_mix(ac, 3 * u * u * w, ca, 3 * u * w * w), 1);
    return f3_mix(p, 1, middle, 6 * u * v * w);
}
