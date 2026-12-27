/* glow.h: the light around what glows.
 * In:     the stage, drawn
 * Out:    the light around it
 * Test:   tests/5_play/test_glow.c */
#pragma once
#include "gpu.h"

void glow_start(void);
enum glow_way { GLOW_TAKEN, GLOW_SMALLER, GLOW_LARGER, GLOW_LAID };    /* from the stage to GPU_GLOW; to half the size; back to twice the size; into the window */
struct glow_step { enum glow_way way; int reads; };                     /* reads: which size, from 0, the largest; of no matter for the first */
void glow_draw(ID3D12GraphicsCommandList *list, struct glow_step step, int width, int height);    /* of the stage's picture */
void glow_stop(void);
