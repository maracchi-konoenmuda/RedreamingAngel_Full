/* drawn.h: lets the flesh down a little further where what is drawn of her would still go through an arm, as her drawn triangles are too large to follow a dent.
 * In:     the cage, where nodes and arms are in a frame, and how far the nodes go by flesh.h
 * Out:    how far each column of nodes has to go down for that, and how far the nodes go then; and how deep the arms still are in what is drawn, and where
 * Test:   tests/4_press/test_drawn.c */
#pragma once
#include "cage.h"
#include "soft_behind.h"

#define DRAWN_SEES SOFT_SEES                                   /* m; what lies further behind what is drawn is somewhere else and does not go through it: that is for flesh.h to tell */

struct drawn;
struct drawn *drawn_begin(const struct cage *c);             /* c has to stay as long */
void drawn_end(struct drawn *d);                             /* NULL: nothing to do */
int drawn_columns(const struct drawn *d);                    /* of nodes, from her ribs outwards: so many numbers down has */
struct drawn_told { float deep, let_down, volume, smallest; int point; struct vector at; };    /* m; so deep the deepest spot of an arm would still be in what is drawn; the most that a column has to go down; of its cells, as cells_told in unfold.h: only drawn_is knows it; that arm point, or -1; and where, as the trunk bone sees it */
/* How far each column has to go down so that no arm is in what is drawn: down, m at the outermost node. places, rest, arms: as for cage_place. goes: of each node, m. */
struct drawn_told drawn_look(struct drawn *d, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], const float (*goes)[3], double *down);
void drawn_let_down(struct drawn *d, const float (*rest)[3], const double *down, float (*goes)[3]);    /* and that is done, but no further than flesh gives way there, and no cell is turned inside out by it */
struct drawn_told drawn_is(struct drawn *d, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], const float (*goes)[3]);    /* what is right and wrong with a frame as it is written at last */
