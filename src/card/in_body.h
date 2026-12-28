/* in_body.h: the question which of many places are in somebody's body, and which triangle of her surface each is nearest to, as the graphics card answers it.
 * In:     as card_asks.h says
 * Out:    the same
 * Test:   tests/shared/test_in_body.c */
#pragma once
#include "card_asks.h"

struct card_body *body_begin(int points, int triangles, const int (*corners)[3], const bool *outer, int places, double within);
struct card_poses body_room(struct card_body *body, int poses);
const int *body_ask(struct card_body *body, int poses);
void body_end(struct card_body *body);
