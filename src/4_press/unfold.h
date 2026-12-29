/* unfold.h: opens the cells of the cage that her bones have turned inside out or pressed flat, where the drawn skin itself folds: between and under her breasts, in an armpit; and those that are let down too far.
 * In:     the nodes as she was built, and as her bones carry them in a frame; and how far they go then
 * Out:    the same, with no cell smaller than a share of what it was; and how much of their volume the cells keep
 * Test:   tests/4_press/test_cage.c */
#pragma once
#include "pressed_flesh.h"

struct small_cells;                                          /* the six tetrahedra of each cell, and how large they were */
struct small_cells *small_cells_take(struct cage_size size, const float (*built)[3]);
void small_cells_free(struct small_cells *s);
void unfold(const struct small_cells *s, float (*nodes)[3]);
/* goes: of each node, m, from rest. Afterwards none that is a cell at rest is turned inside out. Nodes with soft 0 stay where they are, and the outermost ones nearly. */
void keep_open(const struct small_cells *s, const float (*rest)[3], const float *soft, float (*goes)[3]);
struct cells_told { float volume, smallest; };               /* of the soft cells in all, and of the one that is pressed together most: against rest, 1 is the same */
struct cells_told cells_are(const struct small_cells *s, const float (*rest)[3], const float *soft, const float (*goes)[3]);
