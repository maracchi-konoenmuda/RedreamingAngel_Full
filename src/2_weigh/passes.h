/* passes.h: on which side of the other a limb is where two of them cross.
 * In:     where her limbs are, frame by frame, before anything is changed
 * Out:    for frames in which one is so deep in another that the nearest way out may be the wrong one: which way out is
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "known.h"

void passes_take(struct known *k, int her);
