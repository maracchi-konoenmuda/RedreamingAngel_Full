/* work.h: the folder of one reading: where each file of it lies, and what of it is done already.
 * In:     a folder, and what is read into it
 * Out:    paths; and whether the folder is of the same reading
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "files.h"
#include "plan.h"
#include "reason.h"
#include <windows.h>

enum { PATH_ROOM = 2 * MAX_PATH };

struct work { wchar_t folder[MAX_PATH], inside[MAX_PATH]; void *lock; };    /* inside: what can go once the reading is whole */

/* Makes both folders. Refused if another run is working there, or if the folder holds a reading of something else: read_from says what this one is of. */
bool work_begin(struct work *w, const wchar_t *folder, const char *read_from, char why[REASON_ROOM]);
void work_end(struct work *w);                                         /* lets others in */

bool work_is_there(const wchar_t *path);
void work_path(const struct work *w, bool inside, wchar_t path[PATH_ROOM], const wchar_t *name, ...);    /* name as printf takes it */
int work_count(const wchar_t *folder, const wchar_t *which);           /* files, such as *.jpg */
void work_empty(const wchar_t *folder);                                /* deletes the files in a folder that this program made, and the folder */
