/* goes_in.h: which drawn points of a dancer go along with the cage round her chest, and where in it each lies.
 * In:     her file, with one outfit; the nodes of the cage, as she was built
 * Out:    of each such point its cell, where in that, and by how much it goes along
 * Test:   tests/4_press/test_cage.c */
#pragma once
#include "pressed_file.h"
#include "whose.h"
#include "wrap.h"

/* on: how far on in a cell each way. The corners are blended, so what lies in the cell is found again exactly. */
void corner_shares(const float on[3], float shares[8]);      /* of corner x + 2 y + 4 z */
int corner_node(struct cage_size size, uint32_t cell, int corner);

/* nodes: as the room sees them. Sorted by part and vertex. */
struct pressed_point *points_take(const struct sorted *s, const struct wrap *w, struct cage_size size, const struct vector *nodes, const struct matrix *built, int *count);
