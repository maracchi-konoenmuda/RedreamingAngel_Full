/* rows.h: has the review room draw the figures of the sheet, hidden: each alone on black and on white, and all together on grey.
 * In:     who stands where, in which outfit; the dance's text and the private files
 * Out:    the pictures, all by one camera
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once
#include "layout.h"
#include "painted.h"
#include "sheet_text.h"

enum { ON_BLACK, ON_WHITE, GROUNDS, GREY = 225 };    /* GREY: how bright the ground is on which all stand together */
struct row_pictures {
    rgba *alone[SHEET_PLACES][ROWS][GROUNDS];
    rgba *together[ROWS];
};

struct rows_from { const struct outfit_text *who; enum outfit outfit; const wchar_t *dance, *data; const struct dance_text *text; };    /* text: what stands in the file dance */
bool rows_draw(const struct rows_from *from, const wchar_t *folder, struct row_pictures *to, char why[REASON_ROOM]);    /* folder: where the review room may put its files; it is gone again afterwards */
void rows_free(struct row_pictures *r);
