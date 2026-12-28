/* weighing.h: dancers who are given their weight, worked on by the graphics card.
 * In:     what is known of them (src/shared/weighed.h)
 * Out:    their numbers
 * Test:   tests/2_weigh/test_weigh.c
 *
 * What the functions do and give back: src/shared/card_asks.h. */
#pragma once
#include "card_asks.h"

struct card_weighed *weighed_begin(const struct weighed *w);
bool weighed_do(struct card_weighed *there, int stage, double by);
bool weighed_scalars(struct card_weighed *there, double *scalars);
bool weighed_numbers(struct card_weighed *there, double *is);
void weighed_end(struct card_weighed *there);
