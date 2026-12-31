/* result.h: what each step that makes a dance anew begins and ends with: which frames are asked for, and the folder of its own that the result goes into; and what lies beside the dance's text.
 * In:     a section's name, or frames, as they were typed; the folders of the data and of the result; the dance's text
 * Out:    the frames; a folder that is not there yet, or in plain words why there can be none, and nothing of it if the run is refused; the file that is called like the text
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "dance_text.h"

extern const wchar_t RESULTS[];              /* the folder in the data in which all results lie, each in one of its own */
enum { MOST_PATH = 260, PATH_ROOM = 2 * MOST_PATH };    /* letters: MAX_PATH of Windows, which is not asked for here; and with more put behind such a path */

/* As the timeline counts them. frames: NULL, or as in 1200-1440 instead of the section's. The last section goes on to INT_MAX, the end of the dance. */
bool result_frames(const struct dance_text *text, const char *section, const wchar_t *frames, struct frames *of, char why[REASON_ROOM]);

bool result_path(const wchar_t *of, wchar_t path[MOST_PATH], char why[REASON_ROOM]);    /* the whole path, without a \ at its end */
bool result_is_there(const wchar_t *path);
bool result_named(const wchar_t *data, const wchar_t *folder, wchar_t to[PATH_ROOM], char why[REASON_ROOM]);    /* as a dance's text names that folder: from the data folder, with /. Both are whole paths */
bool result_begin(const wchar_t *folder, const wchar_t *part, char why[REASON_ROOM]);    /* makes part, in which all is put before it gets its name by file_name_it */
void result_forget(const wchar_t *part);    /* takes away part and all in it: a run that was refused leaves nothing behind, or the next one would take it for the work of another */
void result_beside(wchar_t to[PATH_ROOM], const wchar_t *dance, const wchar_t *ending);    /* the file beside the dance that is called like it but for its ending: beside its folder, its record or its text */
