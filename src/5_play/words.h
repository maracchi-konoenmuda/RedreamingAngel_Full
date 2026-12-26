/* words.h: words over the picture, on a dark panel in its upper left corner.
 * In:     text, and how large the screen draws letters
 * Out:    the panel, drawn into the picture
 * Test:   tests/5_play/test_start.c */
#pragma once
#include "gpu.h"

void words_start(const wchar_t *text, UINT dots_per_inch);    /* empty text draws nothing */
void words_draw(ID3D12GraphicsCommandList *list, int width, int height);
void words_stop(void);
