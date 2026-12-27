/* write.h: puts together the bytes of the new files.
 * In:     an earlier file
 * Out:    the file of her in that outfit, without the clips that go, and the file of her dance in it
 * Test:   tests/0_separate/test_separate.c */
#pragma once
#include "earlier.h"

struct bytes { uint8_t *all; size_t size; };

/* goes_with: for another outfit, the checksum of the new file of her default outfit. False if there is no memory for it. */
bool write_character(const struct earlier *e, const struct earlier *defaults, uint32_t goes_with, struct bytes *made);
bool write_dance(const struct earlier *e, uint32_t made_for, struct bytes *made);    /* made_for: the checksum of what write_character made of it */

uint32_t bytes_checksum(const struct bytes *made);    /* that in the file's head */
void bytes_free(struct bytes *made);
