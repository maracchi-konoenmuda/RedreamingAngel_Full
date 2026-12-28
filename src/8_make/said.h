/* said.h: what a step said, in short.
 * In:     all that its program printed
 * Out:    the lines that somebody has to know, on the screen; which frames it worked on
 * Test:   tests/8_make/test_make.c */
#pragma once
#include "dance_text.h"

void said_tell(const char *said, bool only_faults);    /* only_faults: of the check, what is beyond a limit and what it says at last */
struct frames said_frames(const char *said);           /* as each step names them first: "frames 2592 to 2960"; its last is before its first if there are none */
