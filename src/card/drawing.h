/* drawing.h: what drawing.cu gives to the table of all questions.
 * In:     a dancer once, and then which of her poses are to be seen from where
 * Out:    one tile after another, red, green, blue and one more byte for each pixel
 * Test:   tests/2_wish/test_pictures.c */
#pragma once
#include "card_asks.h"

struct card_figure *figure_begin(const struct sheet_figure *of);
const uint8_t *figures_draw(struct card_figure *const *figures, const struct sheet_asked *asked);
void figure_end(struct card_figure *figure);
