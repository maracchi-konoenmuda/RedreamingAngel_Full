/* groups.h: triangles put into groups of such that lie side by side, so that whoever asks can pass over a whole group at once.
 * In:     the triangles, and where their corners are in one pose. In another pose they lie side by side too, as skin and clothes hold together
 * Out:    the triangles in another order: first those that are seen from outside. Which groups they are in changes how long it takes, and nothing else
 * Test:   tests/shared/test_in_body.c */
#pragma once
#include "kept_room.h"

enum { IN_A_GROUP = 32 };                    /* triangles; some 200 groups for a body of 6000, so that looking at all groups takes about as long as looking into those near by */

struct grouped { int3 corner; int is, outer; };    /* is: which triangle it was before */
struct groups {
    int points, triangles, count, outer_count;     /* count: of groups; outer_count: so many of them, the first ones, hold any that are seen from outside */
    kept_room<struct grouped, FETCHED> those;
    kept_room<int3, FETCHED> corners;              /* as they were given, to know them again */
    kept_room<bool, FETCHED> outer;
};

bool groups_are_of(const struct groups *groups, int points, int triangles, const int (*corners)[3], const bool *outer);
bool groups_begin(struct groups *groups, int points, int triangles, const int (*corners)[3], const bool *outer);    /* not in order yet. False if there is no room */
void groups_end(struct groups *groups);
void groups_sort(struct groups *groups, const float3 *at);    /* at: where the points are in some pose */
