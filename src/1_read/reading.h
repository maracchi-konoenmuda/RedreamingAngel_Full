/* reading.h: makes one reading of the three ways in which a dancer was read.
 * In:     her body as each of the three ways has it
 * Out:    the bytes of a .reading
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "body.h"
#include "bytes.h"
#include "people.h"
#include "reading_file.h"
#include "task.h"

bool reading_make(const struct body ways[WAYS], const struct outlines *o, int dancer, const struct lens *lens, struct bytes *made, char why[REASON_ROOM]);
