/* private_files.h: which of the private files are not there or cannot be used.
 * In:     the data folder, the dance's text, and what those who read a file find wrong with it
 * Out:    their names, one on each line
 * Test:   tests/5_play/test_start.c */
#pragma once
#include "dance_text.h"

/* Gives back how many are missing. */
int private_files_missing(const wchar_t *data, const struct dance_text *text, wchar_t *names, size_t room);

/* Where a file is; false if it is not there. The path has 2 * MAX_PATH letters. */
bool private_files_find(const wchar_t *data, const wchar_t *name, wchar_t *path);

void private_files_cannot_use(const wchar_t *name, const char *why);    /* tells the hidden run, and keeps it for the window */
const wchar_t *private_files_unusable(void);                            /* a line for each of those, with why */
