/* inflate.h: unpacks what was packed by "deflate" (RFC 1951), as in .zip and .npz files.
 * In:     the packed bytes
 * Out:    the bytes as they were
 * Test:   tests/6_check/test_check.c */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* False if it is damaged, or does not come to just so many bytes as there is room for. */
bool inflate(const uint8_t *packed, size_t size, uint8_t *to, size_t room);
