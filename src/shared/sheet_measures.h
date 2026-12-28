/* sheet_measures.h: how a row of the reference sheet is laid out in metres, for the review room that draws it and for the sheet that is put together from it.
 * In:     -
 * Out:    the measures
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once

#define SHEET_PLACES 3          /* side by side in a row */
#define SHEET_SPACING 1.4f      /* m, from the middle of one to that of the next: an arm held aside does not come into her neighbour's place */
#define SHEET_HIGH 2.4f         /* m that a row shows, from bottom to top: the tallest with her horns, and some air */
#define SHEET_FLOOR 0.15f       /* m that it shows below the floor */
#define SHEET_WIDE (SHEET_PLACES * SHEET_SPACING)
