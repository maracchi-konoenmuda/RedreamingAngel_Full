/* soft_layout.h: how the cage round a soft chest is laid out: its nodes, the drawn points in it, and what carries both.
 * In:     nothing
 * Out:    these, as C and the graphics card both know them
 * Test:   tests/shared/test_soft_cage.c */
#pragma once
#include "both_ways.h"
#include <stdint.h>

/* A cage lies round her chest in layers, from her ribs out to beyond her clothes. Node (x, y, z): x round her from her right to her left, y up her, z outwards. */
struct cage_size { int wide, high, deep; };                  /* nodes each way */
BOTH_WAYS int cage_node(struct cage_size s, int x, int y, int z) { return (z * s.high + y) * s.wide + x; }
BOTH_WAYS int cage_nodes(struct cage_size s) { return s.wide * s.high * s.deep; }

/* A drawn point that goes with the cage: in the cell whose least node is cell, and so far on in it each way, from 0 to 1. share: how much it goes along. */
struct pressed_point { uint32_t part, vertex, cell; float on[3], share; };

/* Of a point that goes with several bones: how much with one of them, and where that bone sees the point, times that much. So no more than sums are left for each frame. */
struct pull { int bone; float at[3], share; };

#define FLESH_WAY 0.075f                                     /* m; so far a node with soft 1 may go at the most, and one with soft 0.3 only 0.3 of that: so it fades to nothing at the edge without a step */
#define FLESH_LEAVES 0.07f                                   /* of its thickness: so much of a column of nodes stays, or its cells would be flat */
