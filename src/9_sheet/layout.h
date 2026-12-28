/* layout.h: where on the sheet everything lies, in pixels: all layers are as large as the sheet, so nothing in them ever moves.
 * In:     the measures of a row in metres
 * Out:    the canvas, its bands with the figures, and what is written below them
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once
#include "sheet_measures.h"

enum { LARGE = 960, SMALL = LARGE / 2 };     /* pixels a metre: from the front, and from the side and behind */
enum { MARGIN = 96, TITLE = 300, FOOT = 510 };    /* round the bands; above them, and below them */
#define BAND_WIDE(scale) ((int)(SHEET_WIDE * (scale) + 0.5f))
#define BAND_HIGH(scale) ((int)(SHEET_HIGH * (scale) + 0.5f))
enum { CANVAS_WIDE = 3 * MARGIN + BAND_WIDE(LARGE) + BAND_WIDE(SMALL), CANVAS_HIGH = TITLE + BAND_HIGH(LARGE) + FOOT };

/* The figures in one row, all seen from the same side. */
struct band { const char *side; int scale, left, top; };    /* side: as the review room's word "sheet" has it, and as it is written on the sheet */
enum { BANDS = 3 };
static const struct band SHEET_BANDS[BANDS] = {
    { "front", LARGE, MARGIN, TITLE },
    { "side", SMALL, 2 * MARGIN + BAND_WIDE(LARGE), TITLE },
    { "behind", SMALL, 2 * MARGIN + BAND_WIDE(LARGE), TITLE + BAND_HIGH(SMALL) },
};

static inline int floor_of(const struct band *b) { return b->top + (int)((SHEET_HIGH - SHEET_FLOOR) * (float)b->scale + 0.5f); }    /* the row where it is */
static inline int middle_of(const struct band *b, int place) { return b->left + (int)(((float)place + 0.5f) * SHEET_SPACING * (float)b->scale + 0.5f); }    /* the column of the one who stands there */
