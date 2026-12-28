/* changed_lines.h: the lines of a dance's text that say which changes are in it, and where the dance before them lies.
 * In:     a dance's text that was just written; the frames that were made anew; the lines that hold now
 * Out:    the text with these lines. A line about frames that were made anew holds no more: it goes, or is cut to the frames that are left
 * Test:   tests/2_change/test_change_lines.c */
#pragma once
#include "dance_text.h"

bool changed_lines_put(const wchar_t *path, struct frames anew, const char *lines, char why[REASON_ROOM]);    /* lines: each with its end; "" for none */
