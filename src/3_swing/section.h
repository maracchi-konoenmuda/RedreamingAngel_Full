/* section.h: has what hangs on one dancer in one outfit go along with a section of her dance, and lays that on the dance.
 * In:     her file and her dance, which are open; the section; the lines of the dance's text
 * Out:    the dance, whose hair and clothes swing by it in the section and are as they were elsewhere; and how far they went
 * Test:   tests/3_swing/test_hang.c */
#pragma once
#include "hanging.h"

struct swung { int pieces; double furthest, joins; };    /* rad: how far one got from how it hangs as she stands; and how far one is, where the section begins, from what is there */

/* of, within: frames of the dance. It begins some seconds before the section, from how the dance has it there; before the first frame of within, and behind its last, she stands still. */
bool section_swing(const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, struct frames of, struct frames within, bool *used, struct swung *swung, char why[REASON_ROOM]);
