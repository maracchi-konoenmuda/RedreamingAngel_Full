/* block.c: all bones of several dancers in all frames of a stretch, worked out at once: asks the graphics card, or does it on all cores.
 * In:     how each bone hangs on its parent, in each frame
 * Out:    how each is in the room; or of two dances how far they are apart, frame by frame
 * Test:   tests/shared/test_block.c
 *
 * src/card/block.cu does the same on the card; what is worked out in a frame stands in block_frame.h, once for both. */
#include "block.h"
#include "card.h"
#include "memory.h"
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

int block_add(struct block *b, int bones, const int *parents, int frames)
{
    const int nth = b->part_count;
    struct block_part *parts = room_for((size_t)nth + 1, sizeof *parts);
    int *all = room_for((size_t)b->parent_count + bones, sizeof *all);
    if (nth) memcpy(parts, b->parts, nth * sizeof *parts);
    if (b->parent_count) memcpy(all, b->parents, b->parent_count * sizeof *all);
    memcpy(all + b->parent_count, parents, bones * sizeof *all);
    parts[nth] = (struct block_part){ bones, frames, b->parent_count, b->frames, b->bones };
    free(b->parts);
    free(b->parents);
    b->parts = parts;
    b->parents = all;
    b->part_count++;
    b->parent_count += bones;
    b->frames += frames;
    b->bones += (long long)frames * bones;
    return nth;
}

/* A bone begins where a register may be read, and what memory.h gives need not. */
static void *own_room(long long count, size_t size)
{
    void *got = _aligned_malloc((size_t)max(count, 1) * size, _Alignof(union bone_matrix));
    if (!got) stop_for_memory();
    return got;
}
static void own_rooms(struct block *b)
{
    b->hung = own_room(b->bones, sizeof *b->hung);
    b->is = own_room(b->bones, sizeof *b->is);
    b->round = own_room(b->bones, sizeof *b->round);
}

void block_room(struct block *b, bool asks_card)
{
    const struct card_asks *asks = asks_card && b->bones ? card() : NULL;
    if (asks) {
        card_is_asked();
        b->on_card = asks->block_begin(b->bones, &b->hung, &b->is, &b->round);
        card_has_answered();
        if (!b->on_card) card_failed();
    }
    if (!b->on_card) own_rooms(b);
}

/* The card did not do it: what is known goes into memory of our own, and it is done here. */
static void goes_on_without_card(struct block *b)
{
    const struct on_parent *known = b->hung;
    struct card_block *there = b->on_card;
    const struct card_asks *asks = card();
    card_failed();
    b->on_card = NULL;
    own_rooms(b);
    memcpy(b->hung, known, (size_t)b->bones * sizeof *known);
    asks->block_end(there);
}

static void on_all_cores(struct block *b, struct frame_apart *apart)
{
    const int half = b->part_count / 2;
    for (int part = 0; part < b->part_count; part++) {
        int f;
#pragma omp parallel for schedule(static)
        for (f = 0; f < b->parts[part].frames; f++) block_follow(&b->parts[part], b->parents, b->hung, f, b->is, b->round);
    }
    for (int part = 0; apart && part < half; part++) {
        int f;
#pragma omp parallel for schedule(static)
        for (f = 0; f < b->parts[part].frames; f++) block_hold(&b->parts[part], &b->parts[part + half], b->hung, b->is, b->round, f, &apart[b->parts[part].frame + f]);
    }
}
static void work(struct block *b, struct frame_apart *apart)
{
    if (b->on_card) {
        card_is_asked();
        const bool right = card()->block_work(b->on_card, b->parts, b->part_count, b->parents, b->parent_count, apart);
        card_has_answered();
        if (right) return;
        goes_on_without_card(b);
    }
    on_all_cores(b, apart);
}
void block_work(struct block *b) { work(b, NULL); }
void block_apart(struct block *b, struct frame_apart *apart) { work(b, apart); }

void block_again(struct block *b, int part, int first, int last)
{
    for (int f = first; f <= last; f++) block_follow(&b->parts[part], b->parents, b->hung, f, b->is, b->round);
}

void block_end(struct block *b)
{
    if (b->on_card) card()->block_end(b->on_card);
    else { _aligned_free(b->hung); _aligned_free(b->is); _aligned_free(b->round); }
    free(b->parts);
    free(b->parents);
    *b = (struct block){ 0 };
}
