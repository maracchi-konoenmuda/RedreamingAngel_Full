/* layout.h: where on the sheet everything lies, in pixels: all layers are as large as the sheet, so nothing in them ever moves.
 * In:     the measures of a row in metres
 * Out:    the canvas, its rows with the figures, and what is written below them
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once
#include "sheet_measures.h"

enum { LARGE = 960, SMALL = LARGE / 2 };     /* pixels a metre: from the front, and from the side and behind */
enum { MARGIN = 96, TITLE = 300, FOOT = 510 };    /* round the rows; above them, for two lines of words; and below them, for names, heights and color samples (callouts.c) */
#define LINES_EVERY 0.5f                     /* m, up and aside from the middle of each row: close enough to read a height by */
#define ROW_WIDE(scale) ((int)(SHEET_WIDE * (scale) + 0.5f))
#define ROW_HIGH(scale) ((int)(SHEET_HIGH * (scale) + 0.5f))
enum { CANVAS_WIDE = 3 * MARGIN + ROW_WIDE(LARGE) + ROW_WIDE(SMALL), CANVAS_HIGH = TITLE + ROW_HIGH(LARGE) + FOOT };

/* The figures in one row, all seen from the same side. */
struct row { const char *side; int scale, left, top; };    /* side: as the review room's word "sheet" has it, and as it is written on the sheet */
enum { ROWS = 3 };
static const struct row SHEET_ROWS[ROWS] = {
    { "front", LARGE, MARGIN, TITLE },
    { "side", SMALL, 2 * MARGIN + ROW_WIDE(LARGE), TITLE },
    { "behind", SMALL, 2 * MARGIN + ROW_WIDE(LARGE), TITLE + ROW_HIGH(SMALL) },
};

static inline int floor_of(const struct row *r) { return r->top + (int)((SHEET_HIGH - SHEET_FLOOR) * (float)r->scale + 0.5f); }    /* the line of pixels where it is */
static inline int line_over(const struct row *r, int number) { return floor_of(r) - number * (int)(LINES_EVERY * (float)r->scale + 0.5f); }    /* of the lines above the floor, counted from 1 */
static inline int middle_of(const struct row *r, int place) { return r->left + (int)(((float)place + 0.5f) * SHEET_SPACING * (float)r->scale + 0.5f); }    /* the column of the one who stands there */
