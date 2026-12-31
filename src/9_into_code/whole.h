/* whole.h: a whole dance that is a text, written as code: the_dance.c with all that it says besides its wishes, names.h with its names, and the files of its wishes beside them.
 * In:     the words of the command: --whole, --same-dance or --compile
 * Out:    the folder with the code; or each thing in which two dances differ; or the library of a folder
 * Test:   tests/shared/test_whole_dance.c */
#pragma once
#include "dance_text.h"

bool whole_is_asked(const wchar_t *option);                  /* whether a command that begins so is for here */
int whole_command(int count, wchar_t **word);                /* and carries it out. What the program ends with */

bool whole_write(const wchar_t *text, const wchar_t *into, char why[REASON_ROOM]);    /* --whole */
int whole_differs(const struct dance_text *a, const struct dance_text *b);            /* --same-dance: says each difference, the first twenty; how many there are */
