/* compare.h: whether the new files say of her what the earlier one said.
 * In:     an earlier file, and what src/shared reads in the new ones
 * Out:    yes, or in plain words the first thing that is not the same
 * Test:   tests/0_separate/test_separate.c */
#pragma once
#include "dance_file.h"
#include "earlier.h"

/* Bones, textures, materials, parts, shapes, every clip that stays and all that follows them. defaults: her default outfit before, if this is another. */
bool compare_character(const struct earlier *before, const struct earlier *defaults, const struct character *after, char why[REASON_ROOM]);

/* Every key of the dance, and in each of its frames where every bone is and what the face does. */
bool compare_dance(const struct earlier *before, const struct character *her, const struct dance *after, char why[REASON_ROOM]);
