/* mesh.h: the shape of the clothes, as the mods of this game bring it, turned into corners and triangles of ours.
 * In:     the files of places, weights, uvs and triangles, and which pieces of the triangles are taken
 * Out:    the corners that these have, and the triangles; or in plain words what cannot be right
 * Test:   tests/0_dress/test_dress.c */
#pragma once
#include "clothes_text.h"

struct mesh { struct vertex *vertices; uint32_t *indices; uint32_t vertex_count, index_count, in_file; };    /* in_file: corners there, with those that no taken triangle has */

/* folder: where the files lie. joints: how many the part has whose place it takes; its corners name theirs by the same numbers. Free it in any case. */
bool mesh_read(const struct clothes_text *text, const wchar_t *folder, uint32_t joints, struct mesh *mesh, char why[REASON_ROOM]);
void mesh_free(struct mesh *mesh);
