/* put_on.h: puts the numbers that were worked out for a dancer into her dance, in one outfit.
 * In:     her numbers, her figure, and her dance in that outfit
 * Out:    the dance with them; the small bones round her joints go along. What did not change stays to the last bit
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "known.h"
#include "small_bones.h"
#include "tracks.h"

/* The same for how she goes in some frames, without her dance. is: her numbers in the first of them; small_ones: small_learn of her. */
void put_on_moves(const struct body *b, const struct w_figure *figure, const struct small_bones *small_ones, const double *is, const struct danced *was, struct danced *goes);    /* goes: a copy of was at first */

/* first: which frame of the dance the first of the known ones is. borrows: whether this outfit takes from the default one what it does not move itself. */
bool put_on(const struct body *b, const struct known *k, int her, const double *is, int first, struct tracks *tracks, bool borrows, char why[REASON_ROOM]);
