/* compared.h: holds what a check found in a dance against what it found in another one, and says only what is new.
 * In:     what the same check found in the same section of both dances
 * Out:    lines of text: how many faults are known from the other dance and how many are gone, and in full what is new
 * Test:   tests/6_check/test_check_against.c */
#pragma once
#include "found.h"

struct tally { int known, gone, lost; };    /* faults; lost: those of the other dance in frames that cannot be looked at any more, so that nobody knows */

/* FAULTS if one is new or clearly worse; NOT_ALL_MEASURED if none is, but something could be looked at only in the other dance. What was counted is added to the tally. */
enum verdict compared_say(struct found *now, struct found *other, const struct dance_text *text, struct tally *tally);
