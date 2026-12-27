/* words.h: words over the picture, on a dark panel in its upper left corner: what is wrong with the private files, and the list of keys.
 * In:     text, and how large its letters are to be
 * Out:    the panel, drawn into the picture; and the paper that letters are drawn on, for the timeline too
 * Test:   tests/5_play/test_start.c */
#pragma once
#include "gpu.h"

void words_start(void);
void words_stop(void);

/* Columns side by side, each of several lines. All sizes are in pixels. */
struct words { ID3D12Resource *letters; int width, height, edge; };
struct words words_create(const wchar_t *const columns[], int count, int letter_height, int edge);
/* The same with letters as large as they may be, but smaller if else they would not fit; never smaller than smallest. All but width and height,
 * into which they have to fit with the edge, count in units: a pixel of an ordinary screen, and more on a higher window. */
double words_unit(int picture_height, UINT dots_per_inch);
struct words words_that_fit(const wchar_t *const columns[], int count, int letters, int smallest, int edge, double unit, int width, int height);
void words_draw(const struct words *words, ID3D12GraphicsCommandList *list, int width, int height);    /* of the picture */
void words_free(struct words *words);    /* also of nothing; no picture may still be using them */

/* What Windows draws letters on, for the timeline too: white on black, so that any color of a pixel tells how much of it they cover. */
struct paper { HDC dc; HBITMAP bitmap; HGDIOBJ old_bitmap, old_font; DWORD *pixels; int width, height; };
HFONT paper_font(int height);    /* pixels */
struct paper paper_open(HFONT font, int width, int height);
void paper_close(struct paper *paper);
