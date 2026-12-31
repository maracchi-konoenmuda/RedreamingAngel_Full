/* dance_read.h: the two ways in which a dance is said: as code, call by call, or as a text, line by line.
 * In:     the folder with a dance's code; or a file with lines, each a word and what it says
 * Out:    all that they say, put into the dance by dance_fill.h; or in plain words what is wrong, and in which line
 * Test:   tests/shared/test_whole_dance.c
 *         The lines of a text are tested by tests/5_play/test_timeline.c and by those that dance_text.c names. */
#pragma once
#include "dance_fill.h"
#include <stdio.h>

/* dance_told.c: folder: with the_dance.c in it, whose library is there. */
bool dance_read_code(struct filling *f, const wchar_t *folder, char why[REASON_ROOM]);

/* ---- dance_text.c: a text ---- */

/* only_wishes: nothing but lines "change", "shape" and "code" may stand in it, and a change is told by the file's name. */
bool dance_read(struct filling *f, const wchar_t *path, bool only_wishes, char why[REASON_ROOM]);

enum { LINE_LONG = 512 };                             /* bytes, with the end of the line */
/* The word of a line, and what stands behind it; both end where they do, without blanks. False for a line that says nothing. */
bool dance_read_line(char *line, char **word, char **said);
