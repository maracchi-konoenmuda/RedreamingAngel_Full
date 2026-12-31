/* sheet_text.h: the words of the reference sheet: titles, names, what is pointed at, and whose colors are shown.
 * In:     the dance's sheet.c, by the library that was made of it; or a text, line by line. README.md explains the words
 * Out:    what it says, or in plain words what is wrong in it
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once
#include "dance_text.h"
#include "form.h"
#include "result.h"
#include "sheet_measures.h"

enum { MOST_SWATCHES = 6, MOST_POINTED = 8 };    /* so many have room */
struct swatch_text { char texture[NAME_ROOM], what[TEXT_ROOM]; int x, y; };    /* a pixel of the texture */
struct pointed_text { float x, y; char what[TEXT_ROOM]; };                     /* m: to the reader's right of her middle, and above the floor, as she is seen from the front */

struct figure_text {
    int dancer;                              /* in the dance's text */
    char height[TEXT_ROOM];                  /* up to where her height goes */
    struct swatch_text swatches[MOST_SWATCHES];
    struct pointed_text pointed[MOST_POINTED];
    int swatch_count, pointed_count;
};
struct outfit_text { char about[TEXT_ROOM]; struct figure_text figures[SHEET_PLACES]; int figure_count; };    /* from left to right */
struct sheet_text { char title[TEXT_ROOM]; struct outfit_text outfits[OUTFITS]; };

const struct sheet_text *sheet_text_open(const wchar_t *path, const struct dance_text *dance, char why[REASON_ROOM]);    /* NULL if something is wrong; free it */
