/* mend.h: carries out what the text says about one color texture: smooths where it is asked for, and leaves every other pixel as it is.
 * In:     a garment on the table, and the lines of the text
 * Out:    its colors in all sizes, changed only inside of what is asked for and in a soft edge round it
 * Test:   tests/9_clean/test_clean.c */
#pragma once
#include "look_text.h"
#include "wardrobe.h"

struct mended { rgba *was, *is; long long asked, changed; };    /* the largest size, before and after; pixels that were asked for, and that are different now */

/* Lays made over the colors where asked says so, over a soft edge that stops at lines, hard edges and the border of the piece. */
void lay_over(const struct cloth_table *t, const rgba *made, const uint8_t *asked, rgba *colors);

/* Takes out what the text wants left alone. False if a line lies beyond the texture. */
bool mend_leave(const struct look_text *text, struct cloth_table *t, char why[REASON_ROOM]);
bool mend_carry_out(const struct look_text *text, const wchar_t *data, const struct cloth_table *t, struct mended *to, char why[REASON_ROOM]);
void mend_free(struct mended *m);

uint8_t *mend_all_sizes(const struct texture *of, const struct mended *m);    /* one after another from the largest down, as a .colors file has them; free it */
