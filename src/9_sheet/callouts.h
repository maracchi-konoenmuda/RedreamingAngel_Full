/* callouts.h: writes the sheet as an SVG: the layers as linked pictures, and over them names, heights, what is pointed at, and colors as real text and shapes in named groups.
 * In:     the words of the sheet, the heights, the measured colors, and the names of the layers' files
 * Out:    the .svg, which any drawing program opens layer by layer
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once
#include "layers.h"

struct callouts {
    const char *title;
    const struct outfit_text *words;
    const struct dance_text *dance;
    const float *heights;                    /* of each figure, m */
    const wchar_t (*files)[PATH_ROOM];       /* of each figure's layer, beside the .svg */
    uint8_t colors[SHEET_PLACES][MOST_SWATCHES][3];
};
bool callouts_write(const struct callouts *c, const wchar_t *path, char why[REASON_ROOM]);
