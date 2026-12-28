/* painting.h: what the graphics card does with painted pictures: what library.cu gives out of painting.cu.
 * In:     pictures, triangles on them, and which pixels are asked for
 * Out:    of each pixel or tile what painted.h makes of it (card_asks.h)
 * Test:   tests/9_clean/test_pixels.c */
#pragma once
#include "card_asks.h"

extern const struct card_paints PAINTS;
