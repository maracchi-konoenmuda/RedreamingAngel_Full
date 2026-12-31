/* dance_folder.h: where the code of a dance lies, whichever way it was named: by its folder, by the_dance.c in it, or by the record beside a made dance.
 * In:     what --dance said, a whole path
 * Out:    the folder, and the library that was made of all its .c files; or in plain words why there is none
 * Test:   tests/shared/test_whole_dance.c
 *
 * Whoever has more to say of a dance puts a .c file of its own into that folder, which gives it out by a function of its own, and opens the same library for it. */
#pragma once
#include "reason.h"
#include <wchar.h>
#include <windows.h>

extern const wchar_t THE_DANCE_FILE[];                               /* the_dance.c, by which a folder is one of a dance */
extern const wchar_t RECORD_ENDING[];                                /* .made */

enum dance_named { NAMED_BY_A_TEXT, NAMED_BY_ITS_FOLDER, NAMED_BY_A_RECORD };
/* Which way it was named, and the folder with its code. A text has none. False if it is a record that cannot be read, or that names no folder. */
bool dance_folder_of(const wchar_t *dance, enum dance_named *named, wchar_t folder[MAX_PATH], char why[REASON_ROOM]);

bool dance_file_written(const wchar_t *path, FILETIME *at);           /* when a file was written last; false if it is not there */
bool dance_folder_newest(const wchar_t *folder, FILETIME *written);   /* when one of its .c or .h files was written last; false if there is none */
bool dance_folder_library(const wchar_t *folder, wchar_t library[MAX_PATH], char why[REASON_ROOM]);  /* where its library has to lie: of a folder in dances\, build\dances\<name>.dll, and so of one in outfits\; of any other, such as one beside a made dance, the_dance.dll in itself */
bool dance_folder_built(const wchar_t *folder, wchar_t library[MAX_PATH], char why[REASON_ROOM]);    /* the same. Refused if there is none, or a file is newer */

/* What the file beside a result is called that says which dance it is: <name>.made; for a dance that is a text, that text's own name. */
void dance_record_name(const wchar_t *dance, wchar_t name[MAX_PATH]);
bool dance_folder_goes_along(const wchar_t *folder, const wchar_t *library, const wchar_t *to, char why[REASON_ROOM]);    /* the code and its library as they are, into a new folder */
