/* afresh.h: what a run begins with: the dance as it was before these sections were made the last time, so that making them again gives the same as making them once.
 * In:     a dance's text, whose lines "made" and "changed" say where that dance lies; the frames that are to be made anew
 * Out:    the dance with these frames put back, or the text alone if nothing was done to them yet; its lines "made" say of them where they came from
 * Test:   tests/8_make/test_make_again.c */
#pragma once
#include "before.h"
#include "work.h"

struct afresh { const struct dance_text *text; struct pieces pieces; bool puts_back; };    /* puts_back: something was done to these frames */

bool afresh_find(struct afresh *f, const struct dance_text *text, const wchar_t *data, const struct frames *of, int count, char why[REASON_ROOM]);
/* The first steps of the work. what: IT_IS_KEPT if the dance is needed later on, else IT_IS_PASSED_ON. */
bool afresh_begin(struct afresh *f, struct work *w, enum comes_out what, char why[REASON_ROOM]);
void afresh_end(struct afresh *f);
