/* told.h: says what is wrong with how the dancers go: which fault, of whom, in which frames, and by how much at the most.
 * In:     what is beyond its limit in each frame
 * Out:    lines to read, and which frames are at fault
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "known.h"

struct told { int frames[W_FAULTS]; double worst[W_FAULTS]; };    /* of all dancers together: in how many frames, and by how much at the most, in the unit that is said */

/* counts: which frames of each are looked at; first: which frame of the timeline the first is. says: whether every stretch is told, or only the whole. */
void tell_faults(const struct known *k, const struct w_pulls *pulls, const bool *counts, const struct dance_text *text, int first, bool says, struct told *all);
void tell_before_and_after(const struct told *before, const struct told *after);
