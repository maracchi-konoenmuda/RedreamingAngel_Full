/* dance_compile.h: compiles the code of a dance without build.cmd, for whoever stays open while somebody writes in it.
 * In:     files with code; build/obj/code.txt, in which build.cmd says where the compiler is and what it is told
 * Out:    objects, and a library of them; or what the compiler says is wrong
 * Test:   tests/2_wish/test_wish_in_code.c
 *         A whole folder is tested by tests/shared/test_whole_dance.c.
 *
 * The compiler and its linker need nothing of the environment that vcvars64.bat makes, which alone would take longer than all else: the code includes only our own files, and is linked to nothing of Windows or C. */
#pragma once
#include "reason.h"
#include <wchar.h>
#include <windows.h>

enum { MOST_FILES_OF_CODE = 64 };                                    /* in one dance: one for each section, and there are at most so many */

bool compile_objects(wchar_t (*sources)[MAX_PATH], int count, const wchar_t *into, char why[REASON_ROOM]);     /* into: a folder that is there; each object is called like its file */
bool compile_library(wchar_t (*sources)[MAX_PATH], int count, const wchar_t *objects, const wchar_t *library, char why[REASON_ROOM]);    /* of the objects of these files, which lie in that folder */
int compile_sources(const wchar_t *folder, wchar_t sources[MOST_FILES_OF_CODE][MAX_PATH]);                      /* its .c files; more than there is room for are none at all */
bool compile_folder(const wchar_t *folder, const wchar_t *library, char why[REASON_ROOM]);                     /* all of it anew */
bool compile_file(const wchar_t *source, const wchar_t *library, char why[REASON_ROOM]);                       /* a library of this one alone */
