/* block.h: all bones of several dancers in all frames of a stretch, worked out by one launch.
 * In:     how each bone hangs on its parent, in each frame
 * Out:    how each is in the room; or of two dances how far they are apart, frame by frame
 * Test:   tests/shared/test_block.c
 *
 * What the functions do and give back: src/shared/card_asks.h. */
#pragma once
#include "card_asks.h"

struct card_block *block_begin(long long bones, struct on_parent **hung, union bone_matrix **is, struct quat **round);
bool block_work(struct card_block *b, const struct block_part *parts, int part_count, const int *parents, int parent_count, struct frame_apart *apart);
void block_end(struct card_block *b);
