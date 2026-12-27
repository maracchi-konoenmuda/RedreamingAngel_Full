/* stands.h: which foot stands from when until when, as the pictures of the rehearsal video have it, or as the dance's text says that it was looked up.
 * In:     what was read of a dancer; lines of the dance's text
 * Out:    for each foot the stretches in which it stands
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "even.h"
#include "taken.h"

struct stands { struct run *runs; int count; };    /* one after another */

/* larger: how long her leg is on the skeleton that the movement is stored on, against the AI model's. said: of her feet, in frames of the movement. */
void stands_find(const struct taken *t, double larger, struct stretch of, const struct foot_text *said, int said_count, struct stands feet[SIDES]);
void stands_free(struct stands feet[SIDES]);
