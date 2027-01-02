/* as_call.h: a line "change" of a dance's text, put as a call in C; and a line "shape" as the constant that such a call takes.
 * In:     what stands behind the word, in a text that was read and found right
 * Out:    the call or the constant; or, for a line that no program would carry out either, why there is none
 * Test:   tests/shared/test_dance_code.c */
#pragma once
#include "dance_code.h"
#include "dance_read.h"
#include "dance_text.h"

enum { CALL_ROOM = 1024 };                                   /* letters; a line has 255 at most, and its words become three times as long at most */

void name_in_code(const char *name, char to[CALL_ROOM]);      /* a dancer's, a move's or a shape's: large letters, and one _ for all that no name in C may have */
void number_in_code(double is, char to[NUMBER_ROOM]);         /* with as few digits as give the same number back in C; -0 as -0.0, as -0 is a whole number there, and so 0 */
void as_remark(const char *said, char to[2 * LINE_LONG]);    /* the rest of a line, for a comment in C: what would end or begin one is parted by a blank */
bool as_call(const char *said, char to[CALL_ROOM]);          /* false if there is no such call: the line is not what its kind needs */
bool put_parts(char *to, unsigned parts);                    /* bits of enum changed_part, behind what is in to; false if no names are just these */
bool shape_as_constant(const struct shape_text *shape, char to[CALL_ROOM]);
