/* put_on.h: puts the numbers that were worked out for a dancer into her dance, in one outfit.
 * In:     her numbers, her figure, and her dance in that outfit
 * Out:    the dance with them; the small bones round her joints go along. What did not change stays to the last bit
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "known.h"
#include "tracks.h"

/* first: which frame of the dance the first of the known ones is. borrows: whether this outfit takes from the default one what it does not move itself. */
bool put_on(const struct body *b, const struct known *k, int her, const double *is, int first, struct tracks *tracks, bool borrows, char why[REASON_ROOM]);
