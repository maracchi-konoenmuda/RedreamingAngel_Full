/* free_frames.h: which frames of a dance may be made anew, and which the owner has accepted, so that nobody touches them.
 * In:     a dance's text: what it says of its sections, and its lines "reading" and "open-again"
 * Out:    of each frame whether it is free; the longest stretch of free ones among some
 * Test:   tests/4_join/test_join.c */
#pragma once
#include "dance_text.h"

/* Not free is an accepted section; and of one whose way out alone is open, all that no line "reading" covers: that is the game's clip.
 * Free all the same is what a line "open-again" names. count: frames of the dance, from its first on. To be freed. */
bool *free_frames(const struct dance_text *text, int count);
struct frames free_stretch(const bool *free, struct frames of);    /* in frames of the dance; its last is before its first if there is none */
