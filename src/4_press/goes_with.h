/* goes_with.h: which of her bones each node of the cage goes with, and how much: so that it is carried as the drawn points near it are, and smoothly from node to node.
 * In:     the nodes as she was built; the drawn points in the cage
 * Out:    of each node its bones
 * Test:   tests/4_press/test_cage.c */
#pragma once
#include "goes_in.h"

void nodes_go_with(struct carried *nodes_go, const struct sorted *s, struct cage_size size, const struct vector *nodes, const struct matrix *built, const struct pressed_point *points, int count);
