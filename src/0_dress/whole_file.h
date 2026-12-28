/* whole_file.h: reads a file of the clothes as a whole.
 * In:     its path
 * Out:    its bytes, or in plain words why there are none
 * Test:   tests/0_dress/test_dress.c */
#pragma once
#include "reason.h"
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

uint8_t *whole_file(const wchar_t *path, size_t *size, char why[REASON_ROOM]);    /* NULL if it cannot be read; free it */
