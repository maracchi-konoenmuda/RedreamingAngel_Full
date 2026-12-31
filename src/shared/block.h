/* block.h: all bones of several dancers in all frames of a stretch in one piece of memory, worked out at once: by one launch on the graphics card, or on all cores without it.
 * In:     how each bone hangs on its parent, in each frame
 * Out:    how each is in the room; or of two dances how far they are apart, frame by frame
 * Test:   tests/shared/test_block.c
 *
 * Begin it, add each dancer, ask for room, fill in hung, and have it worked out. What little changes afterwards is worked out by whoever changed it: block_again. */
#pragma once
#include "block_frame.h"

struct card_block;
struct block {
    struct block_part *parts;
    int part_count, parent_count, *parents, frames;    /* frames: of all parts together */
    long long bones;                         /* in all frames of all parts */
    struct on_parent *hung;                       /* to be filled in */
    union bone_matrix *is;
    struct quat *round;                      /* how it is turned in the room */
    struct card_block *on_card;              /* NULL: the memory is our own */
};

int block_add(struct block *b, int bones, const int *parents, int frames);    /* b: all 0 at first. Which part she is */
/* asks_card: whether it is enough for the card. Not to be called by several cores at once then. */
void block_room(struct block *b, bool asks_card);
void block_work(struct block *b);
/* The second half of the parts is held against the first, which has as many bones and frames. apart: of each frame of each part of the first half. Without is and round: they stay on the card. */
void block_apart(struct block *b, struct frame_apart *apart);
void block_again(struct block *b, int part, int first, int last);    /* these frames of a part, on this core alone, after hung was changed there */
void block_end(struct block *b);

static inline long long block_at(const struct block *b, int part, int frame) { return b->parts[part].first + (long long)frame * b->parts[part].bones; }    /* where the bones of a frame begin */
