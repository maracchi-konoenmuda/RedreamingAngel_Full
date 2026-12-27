/* glow.h: the light around what glows.
 * In:     the stage, drawn
 * Out:    the light around it
 * Test:   tests/5_play/test_glow.c */
#ifndef GLOW_H
#define GLOW_H

#include "gpu.h"

void glow_start(void);
/* One step of it, which what it reads and writes tell: from the stage to GPU_GLOW, from one size to the next, and into the window. */
void glow_draw(ID3D12GraphicsCommandList *list, unsigned reads, unsigned writes, int width, int height);
void glow_stop(void);

#endif
