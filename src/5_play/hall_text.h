/* hall_text.h: reads a file of the stage as one text.
 * In:     the folder of the stage's files, and a name in it
 * Out:    its text, or in plain words why there is none
 * Test:   tests/5_play/test_hall_files.c */
#pragma once
#include "reason.h"
#include <wchar.h>

char *hall_text(const wchar_t *folder, const char *name, char why[REASON_ROOM]);    /* NULL if it cannot be read; free it */
