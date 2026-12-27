/* doubts.h: where a reading is not to be trusted: the dancer is hidden, was not found, or the three ways do not agree.
 * In:     how much of her is seen in each frame, and where each way has her joints
 * Out:    the doubts of each frame, and what they are called
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "bones.h"
#include "files.h"

/* areas: pixels of her outline, frame by frame. places: of each way, frame by frame, joint by joint. False if there is no memory. */
bool doubts_find(const struct bones *b, int frames, const int32_t *areas, const double (*const places[WAYS])[3], uint32_t *doubts);

static const double HARDLY_SEEN = 0.12;    /* of her usual size: below it her outline is an arm or a mistake, and no box goes round it */
enum { DOUBTS_GAP = 6 };                   /* frames, a tenth of a second: doubts that are closer than that are told as one */

const char *doubt_in_words(enum doubt doubt);
