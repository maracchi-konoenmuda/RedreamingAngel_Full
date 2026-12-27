/* npz.h: takes arrays of numbers out of a .npz file, as numpy writes it: a .zip of .npy files.
 * In:     the file
 * Out:    an array and its shape, or why it cannot be used. What is damaged is found by its checksum
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "reason.h"
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

struct npz { uint8_t *bytes; size_t size; };
enum { MOST_AXES = 4 };
struct array { const uint8_t *bytes; size_t shape[MOST_AXES]; int axes; size_t each; uint8_t *own; };    /* each: bytes of one number. own: NULL if it lies in the file as it is */

bool npz_open(const wchar_t *path, struct npz *npz, char why[REASON_ROOM]);
void npz_close(struct npz *npz);

/* type: as numpy writes it, such as <f4. Of names, <U, their length may be any. The array is good as long as the file is open. */
bool npz_take(const struct npz *npz, const char *name, const char *type, int axes, struct array *array, char why[REASON_ROOM]);
void array_free(struct array *array);
