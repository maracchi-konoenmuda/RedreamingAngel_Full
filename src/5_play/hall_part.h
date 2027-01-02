/* hall_part.h: one part of the set, as the game has it: a floor, a backdrop, a stand.
 * In:     an .obj file: places, normals and places in the textures, a group for each material, and triangles
 * Out:    its vertices and triangles in the dance's axes, or in plain words what is wrong in it
 * Test:   tests/5_play/test_hall_files.c */
#pragma once
#include "hall_layout.h"
#include "reason.h"

enum { MOST_GROUPS = 8 };                  /* the game's parts have up to 4 materials */
struct hall_group { uint first, count; };    /* of corners */
struct hall_part {
    struct hall_vertex *vertices;
    uint *corners;                         /* three for each triangle */
    uint vertex_count, corner_count;
    int groups;
    struct hall_group group[MOST_GROUPS];
};

bool hall_part_read(const wchar_t *folder, const char *name, int groups, struct hall_part *part, char why[REASON_ROOM]);    /* groups: so many it has to have */
void hall_part_free(struct hall_part *part);
