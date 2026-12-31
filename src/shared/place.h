/* place.h: where the project's folders and the dance lie, wherever a program is started from.
 * In:     where the program itself lies, which is build/ or build/tools/
 * Out:    paths, or in plain words why there is none
 * Test:   tests/5_play/test_start.c */
#pragma once
#include "reason.h"
#include <wchar.h>
#include <windows.h>

bool place_beside(const wchar_t *what, wchar_t path[MAX_PATH], char why[REASON_ROOM]);    /* what: a folder or file beside build/, wherever in it the program lies */

/* The one dance in dances/, as --dance would name it: a folder with a file the_dance.c, or a text file. No dance is named in the code. Refused if there is none, or more than one. */
bool place_of_dance(wchar_t path[MAX_PATH], char why[REASON_ROOM]);
