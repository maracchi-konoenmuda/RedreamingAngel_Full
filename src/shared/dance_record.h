/* dance_record.h: the record beside a made dance: by which code it was made, in which folder its dances and its movement lie, and what was made, changed and cleared in which frames. The programs write it, and nobody else.
 * In:     a line of such a record; the record or the code of the dance that a step began with
 * Out:    what it says of the dance; a new record with the code beside it
 * Test:   tests/shared/test_whole_dance.c
 *
 *     code        <name>                                    the folder beside this record with the dance's code as it was, and its library
 *     lies-in     <folder>                                  where the dances of all dancers lie, by the names that every step gives them, as seen from the data folder. Without it: where the code says
 *     movement    <folder>                                  the same of the movement as it is stored
 * and the lines of written_lines.h. */
#pragma once
#include "dance_fill.h"
#include <windows.h>

bool dance_record_folder(const wchar_t *record, wchar_t folder[MAX_PATH], char why[REASON_ROOM]);    /* the folder with its code */
bool dance_record_read(struct filling *f, const wchar_t *record, char why[REASON_ROOM]);              /* laid over what the code has said already */

/* The record at path, and the code beside it. source: what the step began with: another record, whose lines all go along but for these two, or the folder with a dance's code, which has none yet.
 * lies_in, movement: as seen from the data folder; NULL to leave them as they were. */
bool dance_record_keep(const wchar_t *path, const wchar_t *source, const wchar_t *lies_in, const wchar_t *movement, char why[REASON_ROOM]);
