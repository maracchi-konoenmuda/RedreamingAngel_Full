/* words.h: words over the picture, on a dark panel in its upper left corner.
 * In:     text, and how large the screen draws letters
 * Out:    the panel, drawn into the picture; and the paper that letters are drawn on, for the timeline too
 * Test:   tests/5_play/test_start.c */
#pragma once
#include "gpu.h"

void words_start(const wchar_t *text, UINT dots_per_inch);    /* empty text draws nothing */
void words_draw(ID3D12GraphicsCommandList *list, int width, int height);
void words_stop(void);

/* What Windows draws letters on, for the timeline too: white on black, so that any color of a pixel tells how much of it they cover. */
struct paper { HDC dc; HBITMAP bitmap; HGDIOBJ old_bitmap, old_font; DWORD *pixels; int width, height; };
HFONT paper_font(int height);    /* pixels */
struct paper paper_open(HFONT font, int width, int height);
void paper_close(struct paper *paper);
