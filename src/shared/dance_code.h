/* dance_code.h: takes wishes that stand in code into a dance's text, in the place where a line "code" of it names their file.
 * In:     a line such as "code dances/chorus.c"; the library that into_code.exe --compile or wish.exe made of that file
 * Out:    the same changes, one after another, as if they were lines "change" of the text; or in plain words why not
 * Test:   tests/shared/test_dance_code.c */
#pragma once
#include "dance_text.h"
#include "dance_told.h"
#include <windows.h>

/* A line that names code: false if the word is another one. fault: what is wrong in it, or NULL. */
bool dance_code_take(struct dance_text *text, const char *word, const char *said, const char **fault);
/* A whole dance in code: all that it says goes to told, one thing after another, and its wishes into the text as those of a line "code" do. library: the one of its folder; it stays open until dance_code_leave, as the others. */
bool dance_code_whole(struct dance_text *text, const wchar_t *library, takes_told *told, void *to, char why[REASON_ROOM]);
bool dance_code_find(const wchar_t *source, wchar_t library[MAX_PATH], char why[REASON_ROOM]);    /* by the way that is set below; source: a file, or the_dance.c for its whole folder */
const char *dance_code_settle(const struct dance_text *text, struct change_text *change);    /* once all that it may name is read: what the call says goes into it. What is wrong in it, or NULL */
/* The calls of a file that is no part of the text, as the text would say them behind the word "change". A number from LOOKED_FOR on (dance_call.h) stands there as "?0", "?1" and so on. */
bool dance_code_lines(const struct dance_text *text, const wchar_t *source, char (*lines)[CHANGE_ROOM], int most, int *count, char why[REASON_ROOM]);
void dance_code_leave(void);                                         /* once the text is read: the libraries are closed, so that they can be made anew */

enum { NUMBER_ROOM = 32 };
void dance_code_number(double number, char to[NUMBER_ROOM]);         /* with as few digits as give the same number back */

/* Where the library of a file lies. By itself that is where build.cmd puts that of a folder, and into_code.exe --compile that of a single file, and one that is older than its file is refused. Whoever stays open may have another way: it compiles the file at once. */
typedef bool dance_code_finds(const wchar_t *source, wchar_t library[MAX_PATH], char why[REASON_ROOM]);
void dance_code_found_by(dance_code_finds *finds);
dance_code_finds dance_code_built;                                   /* the way by itself */
bool dance_code_library(const wchar_t *source, wchar_t library[MAX_PATH], char why[REASON_ROOM]);    /* where that of a single file with wishes belongs, as a line "code" names one */
bool dance_code_newest(const wchar_t *source, FILETIME *written);    /* when the file, or a header beside it, was written last; false if it is not there */
