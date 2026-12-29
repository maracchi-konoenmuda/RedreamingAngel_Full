/* unfold.h: opens the cells of the cage that her bones have turned inside out or pressed flat, where the drawn skin itself folds: between and under her breasts, in an armpit.
 * In:     the nodes as she was built, and as her bones carry them in a frame
 * Out:    the same, with no cell smaller than a share of what it was
 * Test:   tests/4_press/test_cage.c */
#pragma once
#include "pressed_flesh.h"

struct small_cells;                                          /* the six tetrahedra of each cell, and how large they were */
struct small_cells *small_cells_take(struct cage_size size, const float (*built)[3]);
void small_cells_free(struct small_cells *s);
void unfold(const struct small_cells *s, float (*nodes)[3]);
