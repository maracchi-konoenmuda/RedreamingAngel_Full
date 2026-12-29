/* pressed_at.h: all that is known of flesh and arms while it is worked out how the one gives way to the other: what it consists of, and where everything is.
 * In:     nothing
 * Out:    the rows, each told once, so that C and the card make the same room for them; and how many threads add to one number without the order counting
 * Test:   tests/4_press/test_flesh.c */
#pragma once
#include "pressed_near.h"
#include <stdint.h>
#if !defined(__CUDACC__) && defined(_MSC_VER)
#include <intrin.h>
#endif

/* What is counted by many at once. All of these are whole numbers, or the least and the greatest of many: so it makes no difference who comes first, and the same input gives the same bytes. */
enum flesh_bit { BIT_PAIRS, BIT_UNSETTLED, BIT_LEFT, BIT_DEEP, BIT_ASIDE, BIT_TOUCHING, BIT_SMALLEST, BIT_FURTHEST, BIT_STUCK, BIT_MOST, BIT_NO_ROOM, FLESH_BITS };
    /* pairs that are near; whether a cut left something to settle; m, by how much an arm has not arrived, and by how much one that does not press lies in her; how many triangles do not press; outer nodes that are touched;
     * the smallest cell; m, how far a node is from its place at rest at the most, and one that cannot give way from where it has to be; m, how far a node may go in a step at the most, but with her bones */
enum flesh_whole { WHOLE_VOLUME, WHOLE_VOLUME_AT_REST, WHOLE_PUSHES, FLESH_WHOLES };
#define WHOLE_OF_PULL 1e9f                                   /* parts of a newton, and of N/m for how that changes: 1e-9 */
#define WHOLE_OF_STIFF 1e5f
#define WHOLE_OF_VOLUME 1e15f                                /* parts of a m3 */
#define WHOLE_OF_BACK 1e12f                                  /* parts of a m */
#define WHOLE_OF_BACK_SQUARE 1e15f                           /* parts of a m2 */
enum { PULL_SUMS = 9, BACK_SUMS = 4 };                       /* the way it pulls, and the six numbers of how that changes; the way back, and what it is divided by */

struct flesh_at {
    int nodes, columns, wide, deep, cells, colour_nodes, rings, skin_points, skin_triangles, skin_edges, patches, hulls, arm_points, arm_triangles, arm_edges;
    int pair_room, pair_count;                               /* how many pairs there is room for, and how many there are right now */
    float hand;                                              /* 1, or -1 if the cage runs the other way round */
    struct near_pair *pairs;                                 /* has room of its own, as nobody knows how many there will be */
/* Each row: its type, its name, and how many there are. First those that never change. Nodes come with one more layer, behind her ribs, by which one knows what lies there. */
#define FLESH_KNOWN(ROW) \
    ROW(float, soft, f->nodes) \
    ROW(int, cell_nodes, 4 * f->cells) \
    ROW(int, node_from, f->nodes + 1)                        /* the corners of cells at a node: from here on in node_cells, up to where the next node begins */ \
    ROW(int, node_cells, 4 * f->cells)                       /* 4 times the cell, and which corner */ \
    ROW(int, colour_from, FLESH_COLOURS + 1) \
    ROW(int, by_colour, f->colour_nodes)                     /* the nodes that can give way: no two of a colour share a cell */ \
    ROW(int, ring_from, f->nodes + 1)                        /* the same for what lies beside a node on the outermost layer */ \
    ROW(int, ring, f->rings) \
    ROW(int, skin_point, f->skin_points)                     /* the surface: its nodes, triangles and edges, patch by patch */ \
    ROW(int, skin_triangle, 3 * f->skin_triangles) \
    ROW(int, skin_edge, 2 * f->skin_edges) \
    ROW(int, patch_points, f->patches + 1) \
    ROW(int, patch_triangles, f->patches + 1) \
    ROW(int, patch_edges, f->patches + 1) \
    ROW(int, triangle_patch, f->skin_triangles) \
    ROW(int, hull, 3 * f->hulls)                             /* the surface and what lies behind her ribs, closed all round */ \
    ROW(int, arm_triangle, 3 * f->arm_triangles) \
    ROW(int, arm_edge, 2 * f->arm_edges) \
    ROW(int, triangle_edges, 3 * f->arm_triangles)
#define FLESH_CHANGES(ROW) \
    ROW(struct vecf, rest_was, f->nodes)                     /* where the nodes are at rest in the frame before, in this frame, and right now between both */ \
    ROW(struct vecf, rest_to, f->nodes) \
    ROW(struct vecf, rest, f->nodes) \
    ROW(struct vecf, at, f->nodes + f->columns)              /* where they are for sure, nothing being in anything */ \
    ROW(struct vecf, now, f->nodes)                          /* where they would go */ \
    ROW(struct vecf, before, f->nodes)                       /* where they were in the step before, carried along with her bones */ \
    ROW(struct vecf, goes, f->nodes) \
    ROW(struct cell_shape, shape, f->cells) \
    ROW(int64_t, pulls, PULL_SUMS * f->nodes) \
    ROW(uint32_t, node_share, f->nodes)                      /* of its way each may go; and how far away the nearest is that was not looked at. Floats, as bits: those above 0 are in the same order */ \
    ROW(uint32_t, node_far, f->nodes) \
    ROW(struct near_box, patch_box, f->patches) \
    ROW(uint32_t, patch_far, f->patches) \
    ROW(struct vecf, arm_was, f->arm_points)                 /* the same of the arms */ \
    ROW(struct vecf, arm_to, f->arm_points) \
    ROW(struct vecf, arm_aim, f->arm_points) \
    ROW(struct vecf, arm_at, f->arm_points) \
    ROW(struct vecf, arm_now, f->arm_points) \
    ROW(int64_t, arm_back, BACK_SUMS * f->arm_points) \
    ROW(uint32_t, arm_share, f->arm_points) \
    ROW(uint32_t, arm_far, f->arm_points) \
    ROW(uint32_t, presses, f->arm_triangles)                 /* 0: it lay in her when the stretch began, and does not press until it is out */ \
    ROW(uint32_t, point_presses, f->arm_points) \
    ROW(uint32_t, edge_presses, f->arm_edges) \
    ROW(uint32_t, inside, f->arm_points) \
    ROW(uint32_t, bits, FLESH_BITS) \
    ROW(int64_t, wholes, FLESH_WHOLES)
#define FLESH_POINTER(type, name, count) type *name;
    FLESH_KNOWN(FLESH_POINTER)
    FLESH_CHANGES(FLESH_POINTER)
};
#define FLESH_COLOURS 8                                      /* x, y and z odd or even */

/* What is told of it now and then, as asking for it takes a while. */
/* Steps one after another: the first `aims` go on from the frame before to this one, and `again` more only make up for what is left. drag: N s/m by s. until_there: enough once every arm is where it has to be.
 * from: the first one, and looks: it was begun already, but there was no room for its pairs. */
struct flesh_run { int from, aims, again; float drag; bool until_there, looks; };
struct flesh_counted { uint32_t bits[FLESH_BITS]; int64_t wholes[FLESH_WHOLES]; };

/* ---- Floats as bits ---- */

BOTH_WAYS uint32_t bits_of(float f) { union { float f; uint32_t u; } both; both.f = f; return both.u; }
BOTH_WAYS float float_of(uint32_t u) { union { float f; uint32_t u; } both; both.u = u; return both.f; }

/* ---- Many at once ---- */

BOTH_WAYS void add_to(int64_t *to, float is, float parts)
{
    const int64_t more = (int64_t)(is * parts);
#if defined(__CUDA_ARCH__)
    atomicAdd((unsigned long long *)to, (unsigned long long)more);
#elif defined(__CUDACC__)
    *to += more;
#else
    _InterlockedExchangeAdd64(to, more);
#endif
}
BOTH_WAYS uint32_t count_one(uint32_t *to)                   /* how many there were before */
{
#if defined(__CUDA_ARCH__)
    return atomicAdd(to, 1u);
#elif defined(__CUDACC__)
    return (*to)++;
#else
    return (uint32_t)_InterlockedExchangeAdd((volatile long *)to, 1);
#endif
}
BOTH_WAYS void least_to(uint32_t *to, float is)              /* is: 0 or more */
{
    const uint32_t bits = bits_of(is);
    if (*to <= bits) return;
#if defined(__CUDA_ARCH__)
    atomicMin(to, bits);
#elif defined(__CUDACC__)
    *to = bits;
#else
    for (uint32_t was = *to; bits < was; ) { const uint32_t found = (uint32_t)_InterlockedCompareExchange((volatile long *)to, (long)bits, (long)was); if (found == was) return; was = found; }
#endif
}
BOTH_WAYS void most_to(uint32_t *to, float is)
{
    const uint32_t bits = bits_of(is);
    if (*to >= bits) return;
#if defined(__CUDA_ARCH__)
    atomicMax(to, bits);
#elif defined(__CUDACC__)
    *to = bits;
#else
    for (uint32_t was = *to; bits > was; ) { const uint32_t found = (uint32_t)_InterlockedCompareExchange((volatile long *)to, (long)bits, (long)was); if (found == was) return; was = found; }
#endif
}
