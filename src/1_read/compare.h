/* compare.h: whether two readings of the same frames are the same, within a limit that the owner has accepted.
 * In:     two readings of one dancer
 * Out:    how far they are apart, in words; and whether that is within the limit
 * Test:   tests/1_read/test_like.c */
#pragma once
#include "bytes.h"
#include "reading.h"

enum sameness { SAME, NOT_THE_SAME, NOT_COMPARED };
enum sameness compare_readings(const struct reading *before, const struct reading *again, struct bytes *words, char why[REASON_ROOM]);    /* why: only if NOT_COMPARED */
