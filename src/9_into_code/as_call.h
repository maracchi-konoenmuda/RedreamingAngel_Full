/* as_call.h: a line "change" of a dance's text, put as a call in C.
 * In:     what stands behind the word "change", in a text that was read and found right
 * Out:    the call; for a kind that has none of its own, or what a call has no words for, the line itself in not_yet_code()
 * Test:   tests/shared/test_dance_code.c */
#pragma once
#include <stdbool.h>
#include <stddef.h>

enum { CALL_ROOM = 1024 };                                   /* letters; a line has 255 at most, and its words become three times as long at most */

void name_in_code(const char *name, char to[CALL_ROOM]);      /* a dancer's: large letters, and _ for all that no name in C may have */
bool as_call(const char *said, char to[CALL_ROOM]);          /* false if it has become not_yet_code() */
