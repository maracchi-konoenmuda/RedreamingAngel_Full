/* groups.cu: triangles put into groups of such that lie side by side, by a line that goes through all of the room and stays near by as long as it can (Morton's).
 * In:     the triangles, and where their corners are in one pose
 * Out:    the triangles in another order: first those that are seen from outside
 * Test:   tests/shared/test_in_body.c */
#include "groups.h"
#include <algorithm>
#include <string.h>

bool groups_are_of(const struct groups *g, int points, int triangles, const int (*corners)[3], const bool *outer)
{
    return g->triangles == triangles && g->points == points && triangles && !memcmp(g->corners.at, corners, triangles * sizeof *corners) && !memcmp(g->outer.at, outer, triangles * sizeof *outer);
}

bool groups_begin(struct groups *g, int points, int triangles, const int (*corners)[3], const bool *outer)
{
    int outers = 0;
    g->triangles = 0;                                        /* so that it is not taken for whole if there is no room */
    if (!g->those.for_so_many(triangles) || !g->corners.for_so_many(triangles) || !g->outer.for_so_many(triangles)) return false;
    memcpy(g->corners.at, corners, triangles * sizeof *corners);
    memcpy(g->outer.at, outer, triangles * sizeof *outer);
    for (int t = 0; t < triangles; t++) { g->those.at[t] = { make_int3(corners[t][0], corners[t][1], corners[t][2]), t, outer[t] }; outers += outer[t]; }
    g->points = points;
    g->triangles = triangles;
    g->count = (triangles + IN_A_GROUP - 1) / IN_A_GROUP;
    g->outer_count = (outers + IN_A_GROUP - 1) / IN_A_GROUP;
    return true;
}

void groups_end(struct groups *g) { g->those.leave(), g->corners.leave(), g->outer.leave(); }

/* How far along that line a cube of the room is: the bits of x, y and z by turns. */
static const int BITS = 10;                                  /* of each: a room of 1024 cubes each way */
static unsigned along(const int cube[3])
{
    unsigned at = 0;
    for (int bit = BITS - 1; bit >= 0; bit--) for (int k = 0; k < 3; k++) at = at << 1 | (cube[k] >> bit & 1);
    return at;
}

struct in_order { bool inner; unsigned at; struct grouped is; };
static bool comes_before(const struct in_order &a, const struct in_order &b) { return a.inner != b.inner ? b.inner : a.at != b.at ? a.at < b.at : a.is.is < b.is.is; }

void groups_sort(struct groups *g, const float3 *at)
{
    float low[3] = { INFINITY, INFINITY, INFINITY }, high[3] = { -INFINITY, -INFINITY, -INFINITY };
    for (int i = 0; i < g->points; i++) for (int k = 0; k < 3; k++) { low[k] = fminf(low[k], (&at[i].x)[k]); high[k] = fmaxf(high[k], (&at[i].x)[k]); }
    float cube = fmaxf(fmaxf(high[0] - low[0], high[1] - low[1]), high[2] - low[2]) / ((1 << BITS) - 1);
    struct in_order *all = new struct in_order[g->triangles];
    for (int t = 0; t < g->triangles; t++) {
        const struct grouped is = g->those.at[t];
        int in[3];
        for (int k = 0; k < 3; k++) in[k] = cube > 0 ? (int)(((&at[is.corner.x].x)[k] + (&at[is.corner.y].x)[k] + (&at[is.corner.z].x)[k] - 3 * low[k]) / (3 * cube)) : 0;
        all[t] = { !is.outer, along(in), is };
    }
    std::sort(all, all + g->triangles, comes_before);
    for (int t = 0; t < g->triangles; t++) g->those.at[t] = all[t].is;
    delete[] all;
}
