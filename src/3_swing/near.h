/* near.h: the triangle of a surface that is nearest to a place, found by a tree of boxes, while the surface goes from one frame to the next.
 * In:     a surface, and where it is in two frames
 * Out:    the nearest triangle, and where on it
 * Test:   tests/3_swing/test_near.c */
#pragma once
#include "held_off.h"
#include "surface.h"

struct near_tree;
struct near_tree *near_begin(const struct surface *s);
void near_from(struct near_tree *n, const struct surface_at *from, const struct surface_at *to);    /* may be the same */
struct near_place { int triangle; double share[3], far; struct vec at; };    /* share: of its corners; far: m */
/* part: so far on the way from the one to the other. False if there is none within so many metres. hint: a triangle that may well be it, as the one that was nearest a moment before; or -1.
 * With it little is left to look at; and of two that are equally near it is the one that counts, and else that by is_met_first. */
bool near_find(const struct near_tree *n, double part, struct vec place, double within, int hint, struct near_place *nearest);
void near_end(struct near_tree *n);
