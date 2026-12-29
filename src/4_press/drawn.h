/* drawn.h: lets the flesh down a little further where what is drawn of her would still go through an arm, as her drawn triangles are too large to follow a dent.
 * In:     the cage, where nodes and arms are in a frame, and how far the nodes go by flesh.h
 * Out:    how far they go then; and how deep the arms still are in what is drawn, and where
 * Test:   tests/4_press/test_drawn.c */
#pragma once
#include "cage.h"

#define DRAWN_SEES 0.015f                                    /* m; what lies further behind what is drawn is somewhere else and does not go through it: that is for flesh.h to tell */

struct drawn;
struct drawn *drawn_begin(const struct cage *c);             /* c has to stay as long */
void drawn_end(struct drawn *d);                             /* NULL: nothing to do */
struct drawn_told { float deep, let_down; int point; struct vector at; };    /* m; so deep the deepest spot of an arm still is in what is drawn; the most that a node was let down; that arm point, or -1; and where, as the trunk bone sees it */
/* One frame after another, from the first of a stretch on. places, rest, arms: as for cage_place. goes: of each node, m; is changed. */
struct drawn_told drawn_let_down(struct drawn *d, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], float (*goes)[3]);
