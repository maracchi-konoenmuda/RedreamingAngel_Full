/* block.h: all bones of several dancers in all frames of a stretch in one piece of memory, worked out at once: by one launch on the graphics card, or on all cores without it.
 * In:     how each bone hangs on its parent, in each frame
 * Out:    how each is in the room; or of two dances how far they are apart, frame by frame
 * Test:   tests/shared/test_block.c
 *
 * The bones lie in one row: dancer after dancer, of each frame after frame, and in each bone after bone, a parent before its children.
 *
 *     | the first dancer                          | the second                    |
 *     | frame 0        | frame 1        |   ...   | frame 0     | frame 1     |   |
 *     | 0  1  2  ... n | 0  1  2  ... n |         | 0  1  ... m | 0  1  ... m |   |
 *
 * There are three such rows, and a bone has the same place in each: hung is given, is and round come of it. No frame asks for another one, so the card has a
 * thread for each, and the cores share them out.
 *
 * Begin it, add each dancer, ask for room, fill in hung, and have it worked out. What little changes afterwards is worked out by whoever changed it: danced.h. */
#pragma once
#include "block_frame.h"

struct card_block;
struct block {
    struct block_part *parts;                /* one for each dancer in one outfit and one dance */
    int part_count, parent_count, *parents;  /* parents: of all parts together, on which bone each hangs */
    int frames;                              /* of all parts together */
    long long bones;                         /* in all frames of all parts */
    struct on_parent *hung;                  /* given:  how each bone hangs on its parent; to be filled in */
    union bone_matrix *is;                   /* comes:  how it is in the room, as a matrix */
    struct quat *round;                      /* comes:  how it is turned in the room */
    struct card_block *on_card;              /* NULL: the memory is our own */
};

/* b: all 0 at first. as_built: no bone is made larger or smaller, in no frame. Says which part she is. */
int block_add(struct block *b, int bones, const int *parents, bool as_built, int frames);
/* asks_card: whether it is enough for the card. Not to be called by several cores at once then. */
void block_room(struct block *b, bool asks_card);
void block_work(struct block *b);
/* The second half of the parts is held against the first, which has as many bones and frames. apart: of each frame of each part of the first half. Without is and round: they stay on the card. */
void block_apart(struct block *b, struct frame_apart *apart);
void block_end(struct block *b);

/* Where the bones of a frame begin, in each of the three rows. */
static inline long long block_at(const struct block *b, int part, int frame) { return b->parts[part].first + (long long)frame * b->parts[part].bones; }
