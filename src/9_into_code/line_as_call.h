/* line_as_call.h: one line of a text beside the dance's own as a call in C, and the names of things that such calls use.
 * In:     a line, in a text that was read and found right
 * Out:    the call, in the words of src/shared/faces_words.h, look_words.h, sheet_words.h or clothes_words.h; the names, each with its type
 * Test:   tests/shared/test_text_code.c */
#pragma once
#include "bytes.h"
#include "form.h"
#include <stdbool.h>

enum text_kind { TEXT_OF_FACES, TEXT_OF_LOOK, TEXT_OF_SHEET, TEXT_OF_CLOTHES };

enum { LINE_AS_CALL_ROOM = 8192 };                           /* letters; a line has 511 at most, and no word of it becomes ten times as long */

enum name_of { NAME_OF_WHO, NAME_OF_CLIP, NAME_OF_MADE, NAME_OF_SHAPE, NAME_OF_BONE, NAME_OF_TEXTURE, KINDS_OF_NAMES };
struct name_in_text { enum name_of of; char is[NAME_ROOM * 2], code[NAME_ROOM * 2]; };
struct names { int count; struct name_in_text *all; };

/* Goes on behind what it took: all of the line, but where it names more moments than one call may have; then a line with the rest is there. */
bool line_as_call(enum text_kind kind, const char **line, struct names *names, char to[LINE_AS_CALL_ROOM]);
void names_put(const struct names *names, struct bytes *to);    /* a line that declares each, kind by kind */
