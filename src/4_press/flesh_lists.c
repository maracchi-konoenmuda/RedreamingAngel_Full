/* flesh_lists.c: cuts a cage into cells, and lists what lies where in it and on its surface, and the edges of the arms, before any frame is worked out.
 * In:     how large the cage is, how soft, and the arms' triangles
 * Out:    all rows that never change, with room of their own
 * Test:   tests/4_press/test_flesh.c */
#include "flesh_lists.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

enum { PATCH = 4 };                                          /* squares each way: a patch of the surface is some 4 cm wide, so an arm is held against a hundred of them, and only then against what is in those near by */
enum { FACES = 6, OUTER = 4 };                               /* of the cage: its outermost layer, its four sides, and what lies behind her ribs */

/* ---- Cells ---- */

/* Every cell of 8 nodes is cut the same way: from its least corner to its greatest one goes along x, y and z in one of six orders, and each is a tetrahedron. So two cells side by side cut what they share alike. */
static void list_cells(struct flesh_at *f, struct cage_size s)
{
    static const int ORDERS[6][3] = { { 0, 1, 2 }, { 1, 2, 0 }, { 2, 0, 1 }, { 0, 2, 1 }, { 2, 1, 0 }, { 1, 0, 2 } };    /* the last three run the other way round */
    int count = 0;
    f->cells = 6 * (s.wide - 1) * (s.high - 1) * (s.deep - 1);
    f->cell_nodes = room_for(4 * (size_t)f->cells, sizeof(int));
    for (int z = 0; z + 1 < s.deep; z++) for (int y = 0; y + 1 < s.high; y++) for (int x = 0; x + 1 < s.wide; x++) for (int k = 0; k < 6; k++) {
        int on[3] = { 0, 0, 0 }, *c = f->cell_nodes + 4 * count++;
        c[0] = cage_node(s, x, y, z);
        for (int n = 0; n < 3; n++) { on[ORDERS[k][n]] = 1; c[n + 1] = cage_node(s, x + on[0], y + on[1], z + on[2]); }
        if (k >= 3) { const int kept = c[1]; c[1] = c[2]; c[2] = kept; }
    }
    f->node_from = room_for((size_t)f->nodes + 1, sizeof(int));
    f->node_cells = room_for(4 * (size_t)f->cells, sizeof(int));
    for (int k = 0; k < 4 * f->cells; k++) f->node_from[f->cell_nodes[k] + 1]++;
    for (int n = 0; n < f->nodes; n++) f->node_from[n + 1] += f->node_from[n];
    int *next = room_for(f->nodes, sizeof(int));
    for (int k = 0; k < 4 * f->cells; k++) { const int n = f->cell_nodes[k]; f->node_cells[f->node_from[n] + next[n]++] = k; }
    free(next);
}

static void list_colours(struct flesh_at *f, struct cage_size s)
{
    f->colour_from = room_for(FLESH_COLOURS + 1, sizeof(int));
    f->by_colour = room_for(f->nodes, sizeof(int));
    for (int c = 0; c < FLESH_COLOURS; c++) {
        for (int z = c >> 2 & 1; z < s.deep; z += 2) for (int y = c >> 1 & 1; y < s.high; y += 2) for (int x = c & 1; x < s.wide; x += 2)
            if (f->soft[cage_node(s, x, y, z)] > 0) f->by_colour[f->colour_nodes++] = cage_node(s, x, y, z);
        f->colour_from[c + 1] = f->colour_nodes;
    }
}

/* What pulls at a node of the outermost layer as her skin does: its neighbours along the edges of the cells. */
static void list_rings(struct flesh_at *f, struct cage_size s)
{
    static const int BESIDE[6][2] = { { 1, 0 }, { 1, 1 }, { 0, 1 }, { -1, 0 }, { -1, -1 }, { 0, -1 } };
    f->ring_from = room_for((size_t)f->nodes + 1, sizeof(int));
    f->ring = room_for(6 * (size_t)f->columns, sizeof(int));
    for (int n = 0; n < f->nodes; n++) {
        const int x = n % s.wide, y = n % f->columns / s.wide;
        for (int k = 0; k < 6 && n / f->columns == s.deep - 1; k++) {
            const int u = x + BESIDE[k][0], v = y + BESIDE[k][1];
            if (u >= 0 && v >= 0 && u < s.wide && v < s.high) f->ring[f->rings++] = cage_node(s, u, v, s.deep - 1);
        }
        f->ring_from[n + 1] = f->rings;
    }
}

/* ---- The surface ---- */

/* A side of the cage, in squares: its corner (u, v) goes along two of the three ways, and stays at one end of the third. */
struct face { int along, across, still, wide, high, at; bool turned; };
static struct face face_of(struct cage_size s, int face, int first_layer)    /* first_layer: 0, or -1 with what lies behind her ribs */
{
    const int layers = s.deep - 1 - first_layer;
    switch (face) {
    case 0: return (struct face){ 0, 1, 2, s.wide - 1, s.high - 1, s.deep - 1, false };
    case 1: return (struct face){ 1, 2, 0, s.high - 1, layers, s.wide - 1, false };
    case 2: return (struct face){ 1, 2, 0, s.high - 1, layers, 0, true };
    case 3: return (struct face){ 2, 0, 1, layers, s.wide - 1, s.high - 1, false };
    case 4: return (struct face){ 2, 0, 1, layers, s.wide - 1, 0, true };
    default: return (struct face){ 0, 1, 2, s.wide - 1, s.high - 1, first_layer, true };
    }
}
static int face_node(const struct flesh_at *f, struct cage_size s, const struct face *a, int first_layer, int u, int v)
{
    int is[3];
    is[a->along] = u + (a->along == 2 ? first_layer : 0);
    is[a->across] = v + (a->across == 2 ? first_layer : 0);
    is[a->still] = a->at;
    return is[2] < 0 ? f->nodes + is[1] * s.wide + is[0] : cage_node(s, is[0], is[1], is[2]);
}
static void face_triangles(const struct flesh_at *f, struct cage_size s, const struct face *a, int first_layer, int u, int v, int to[6])    /* cut as the cells are; all seen from outside the same way round */
{
    const int p = face_node(f, s, a, first_layer, u, v), q = face_node(f, s, a, first_layer, u + 1, v), r = face_node(f, s, a, first_layer, u + 1, v + 1), t = face_node(f, s, a, first_layer, u, v + 1);
    const int those[6] = { p, a->turned ? r : q, a->turned ? q : r, p, a->turned ? t : r, a->turned ? r : t };
    memcpy(to, those, sizeof those);
}

static int by_ends(const void *a, const void *b) { const int64_t x = *(const int64_t *)a, y = *(const int64_t *)b; return (x > y) - (x < y); }
static int64_t ends_of(int a, int b) { return a < b ? (int64_t)a << 32 | b : (int64_t)b << 32 | a; }
/* The edges of triangles, each once, sorted; of each triangle, if asked, which its three are: edge k from corner k to the next. */
static int edges_of(const int *triangles, int count, int **edges, int *of_triangle)
{
    int64_t *all = room_for(3 * (size_t)count, sizeof *all);
    int found = 0;
    for (int k = 0; k < 3 * count; k++) all[k] = ends_of(triangles[k], triangles[k % 3 == 2 ? k - 2 : k + 1]);
    qsort(all, 3 * (size_t)count, sizeof *all, by_ends);
    for (int k = 0; k < 3 * count; k++) if (!found || all[found - 1] != all[k]) all[found++] = all[k];
    *edges = room_for(2 * (size_t)found, sizeof(int));
    for (int k = 0; k < found; k++) { (*edges)[2 * k] = (int)(all[k] >> 32); (*edges)[2 * k + 1] = (int)(all[k] & 0xffffffff); }
    for (int k = 0; of_triangle && k < 3 * count; k++) {
        const int64_t is = ends_of(triangles[k], triangles[k % 3 == 2 ? k - 2 : k + 1]);
        of_triangle[k] = (int)((int64_t *)bsearch(&is, all, found, sizeof *all, by_ends) - all);
    }
    free(all);
    return found;
}

/* A patch takes the triangles of its squares, and those of their nodes and edges that no patch before it has. */
static void list_surface(struct flesh_at *f, struct cage_size s)
{
    const int squares = (s.wide - 1) * (s.high - 1) + 2 * (s.high - 1) * (s.deep - 1) + 2 * (s.wide - 1) * (s.deep - 1);
    const size_t most = 2 * (size_t)squares;                 /* triangles; there are no more nodes, and no more patches, than that, and 3 edges at the most for 2 triangles and some more */
    bool *taken = room_for(f->nodes, sizeof *taken);
    f->skin_triangle = room_for(3 * most, sizeof(int));
    f->triangle_patch = room_for(most, sizeof(int));
    f->skin_point = room_for(f->nodes, sizeof(int));
    f->patch_points = room_for(most + 1, sizeof(int));
    f->patch_triangles = room_for(most + 1, sizeof(int));
    f->patch_edges = room_for(most + 1, sizeof(int));
    for (int a = 0; a <= OUTER; a++) {
        const struct face face = face_of(s, a, 0);
        for (int v = 0; v < face.high; v += PATCH) for (int u = 0; u < face.wide; u += PATCH) {
            for (int j = v; j < v + PATCH && j < face.high; j++) for (int i = u; i < u + PATCH && i < face.wide; i++) {
                int *to = f->skin_triangle + 3 * f->skin_triangles;
                face_triangles(f, s, &face, 0, i, j, to);
                for (int k = 0; k < 6; k++) if (!taken[to[k]]) { taken[to[k]] = true; f->skin_point[f->skin_points++] = to[k]; }
                f->triangle_patch[f->skin_triangles++] = f->patches;
                f->triangle_patch[f->skin_triangles++] = f->patches;
            }
            f->patches++;
            f->patch_points[f->patches] = f->skin_points;
            f->patch_triangles[f->patches] = f->skin_triangles;
        }
    }
    free(taken);
    int *edges, *of = room_for(3 * (size_t)f->skin_triangles, sizeof(int));
    f->skin_edges = edges_of(f->skin_triangle, f->skin_triangles, &edges, of);
    f->skin_edge = room_for(2 * (size_t)f->skin_edges, sizeof(int));
    bool *listed = room_for(f->skin_edges, sizeof *listed);
    int count = 0;
    for (int q = 0; q < f->patches; q++) {
        for (int k = 3 * f->patch_triangles[q]; k < 3 * f->patch_triangles[q + 1]; k++) if (!listed[of[k]]) { listed[of[k]] = true; memcpy(f->skin_edge + 2 * count++, edges + 2 * of[k], 2 * sizeof(int)); }
        f->patch_edges[q + 1] = count;
    }
    free(listed); free(edges); free(of);
}
static void list_hull(struct flesh_at *f, struct cage_size s)
{
    const int squares = 2 * (s.wide - 1) * (s.high - 1) + 2 * (s.high - 1) * s.deep + 2 * (s.wide - 1) * s.deep;
    f->hull = room_for(6 * (size_t)squares, sizeof(int));
    for (int a = 0; a < FACES; a++) {
        const struct face face = face_of(s, a, -1);
        for (int v = 0; v < face.high; v++) for (int u = 0; u < face.wide; u++) { face_triangles(f, s, &face, -1, u, v, f->hull + 3 * f->hulls); f->hulls += 2; }
    }
}

void flesh_lists(struct flesh_at *f, const struct flesh_of *of)
{
    const struct cage_size s = of->size;
    *f = (struct flesh_at){ .nodes = cage_nodes(s), .columns = s.wide * s.high, .wide = s.wide, .deep = s.deep, .arm_points = of->arm_points, .arm_triangles = of->arm_triangles, .hand = 1 };
    f->soft = room_for(f->nodes, sizeof(float));
    memcpy(f->soft, of->soft, f->nodes * sizeof(float));
    list_cells(f, s);
    list_colours(f, s);
    list_rings(f, s);
    list_surface(f, s);
    list_hull(f, s);
    f->arm_triangle = room_for(3 * (size_t)f->arm_triangles, sizeof(int));
    if (f->arm_triangles) memcpy(f->arm_triangle, of->arm_corners, 3 * (size_t)f->arm_triangles * sizeof(int));
    f->triangle_edges = room_for(3 * (size_t)f->arm_triangles, sizeof(int));
    f->arm_edges = edges_of(f->arm_triangle, f->arm_triangles, &f->arm_edge, f->triangle_edges);
}
