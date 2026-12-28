/* unpack.h: turns packed textures into plain pixels, exactly as every graphics card does.
 * In:     blocks of 16 bytes, each for 4 by 4 pixels: BC7 for colors, BC6H for what a cloth is made of
 * Out:    red, green, blue and alpha of each pixel, a byte each; of BC6H the red alone, which says the stuff
 * Test:   tests/9_clean/test_clean.c */
#pragma once
#include "painted.h"

void unpack_colors(const uint8_t *blocks, int wide, int high, rgba *to);        /* BC7 */
void unpack_brightness(const uint8_t *blocks, int wide, int high, float *red);  /* BC6H without a sign; 1 is full */
