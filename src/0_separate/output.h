/* output.h: the new files on the disk. None is ever written over another, and none lies under its name before all of them are whole.
 * In:     a folder; names and bytes
 * Out:    the files; until output_finish they are called <name>.part. Such a file that was there before is never touched
 * Test:   tests/0_separate/test_separate.c */
#pragma once
#include "reason.h"
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

bool output_begin(const wchar_t *folder, char why[REASON_ROOM]);    /* makes the folder, if it is not there */

/* If there is a file of that name already and it is the same, it is left as it is; if it differs, this is refused. So it is if there is a <name>.part:
 * another run may be writing it.
 * Gives back where the bytes can be read, or NULL. */
const wchar_t *output_put(const wchar_t *name, const void *bytes, size_t size, bool *was_there, char why[REASON_ROOM]);

bool output_finish(char why[REASON_ROOM]);    /* gives them their names, one after another; nobody may be reading them. Those before one that fails keep theirs */
void output_drop(void);                       /* deletes those it made that have not got their names */
