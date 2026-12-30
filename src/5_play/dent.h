/* dent.h: draws a dancer's chest as it gives way to her arms.
 * In:     how her chest gives way in all frames of her dance (soft_chest.h), a moment, and where her bones are then
 * Out:    the points of her skin and clothes, moved so that they come to lie so
 * Test:   tests/5_play/test_dent.c */
#pragma once
#include "character.h"

struct soft_chest;
struct soft_goes;
struct dent;
struct dent *dent_begin(const struct soft_chest *chest, const struct soft_goes *goes);    /* both have to stay as long, and so does she */
void dent_end(struct dent *d);                               /* NULL: nothing to do */

bool dent_take(struct dent *d, double seconds, float share, const struct matrix *places);    /* a new picture. share: of 1, by how much of it she gives way. False if nothing does then */
struct dent_moment { double seconds; float share; };
struct dent_moment dent_moment(const struct dent *d);        /* as dent_take got it last: while it is the same and so are her bones, so is the dent */
bool dent_moves(const struct dent *d, uint32_t part);        /* whether any point of that part may move */
void dent_lay(const struct dent *d, uint32_t part, const struct matrix *places, struct vertex *vertices);    /* vertices: all of that part, as in her file; position, normal and tangent of those that move are written anew, and nothing is read, so it may be the graphics card's memory */
