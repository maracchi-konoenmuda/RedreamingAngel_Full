/* whole_file.h: says where a file of the clothes lies, and reads it as a whole.
 * In:     its folder and its name
 * Out:    its bytes, or in plain words why there are none
 * Test:   tests/0_dress/test_dress.c */
#pragma once
#include "result.h"
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

bool path_in(const wchar_t *folder, const wchar_t *name, wchar_t path[PATH_ROOM], char why[REASON_ROOM]);
uint8_t *whole_file(const wchar_t *path, size_t *size, char why[REASON_ROOM]);    /* NULL if it cannot be read; free it */
