/* read_frames.h: which frames of a dance can be carried over from the readings of the video that its text names.
 * In:     a dance's text with lines "reading"
 * Out:    the stretches that these cover without a gap, in frames of the timeline
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "dance_text.h"

enum { LEAST_FRAMES = 100 };             /* a section goes over into what is around it at both ends, and something has to be left between */

bool read_next(const struct dance_text *text, int first, struct frames of, struct frames *read);    /* the next of these frames, from first on; false if there are none */
struct frames read_longest(const struct dance_text *text, struct frames of);                        /* its last is before its first if there is none */
