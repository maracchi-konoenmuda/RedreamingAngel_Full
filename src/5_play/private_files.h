/* private_files.h: which of the private files are not there.
 * In:     the data folder
 * Out:    their names, one on each line
 * Test:   tests/5_play/test_start.c */
#pragma once
#include <wchar.h>

/* Gives back how many are missing. */
int private_files_missing(const wchar_t *data, wchar_t *names, size_t room);
