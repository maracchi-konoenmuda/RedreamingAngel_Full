/* layers.h: makes the layers of the sheet from the rows: the backdrop, and one figure on each, all as large as the sheet.
 * In:     the pictures of the figures on black and on white
 * Out:    the layers with color and cover; how high each figure is; and whether they give, laid over each other, what is drawn in one go
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once
#include "rows.h"

struct layers {
    rgba *backdrop, *figures[SHEET_PLACES];  /* CANVAS_WIDE by CANVAS_HIGH */
    float heights[SHEET_PLACES];             /* m, from the floor to the top of what is seen of her */
    int count, most_off, off;                /* figures; levels, and pixels, by which the layers over each other are off from the one drawing of all */
};
bool layers_make(const struct row_pictures *rows, int figures, struct layers *to, char why[REASON_ROOM]);
bool layers_keep(const struct layers *l, const wchar_t *folder, const wchar_t names[SHEET_PLACES][PATH_ROOM], char why[REASON_ROOM]);    /* and together.png, all of them over each other */
void layers_free(struct layers *l);

#define BACKDROP_NAME L"0-backdrop.png"
#define TOGETHER_NAME L"together.png"
