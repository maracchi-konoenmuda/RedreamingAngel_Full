/* moved_off.h: evened out, long hair gets a little too near to her again: what is still in her is moved off once more, coming and going over a few frames.
 * In:     the hair, what it lies on, and how each piece is turned in each frame
 * Out:    the turns, so that all points of the locks are off her
 * Test:   tests/3_swing/test_hair.c */
#pragma once
#include "follow.h"
#include "on_her.h"

/* Only the frames from first to last. sways: what of it goes as in a clip of hers. turns: of each frame all pieces. Gives back how far a piece was moved at most, in m. */
double moved_off(const struct hanging *hair, const struct on_her *o, const struct sways *sways, int first, int last, struct quat *turns);
/* The same for all that a line "kept-off" names, off its round bodies; all else stays as it is. */
double kept_off_at_last(const struct hanging *hangs, const struct stage *stage, const struct sways *sways, int first, int last, struct quat *turns);
