/* rest.h: what follows the clips in a character's file: for swinging, looking and driving. How she looks at something is not used yet.
 * In:     a file, read up to there
 * Out:    where each of its things lies
 * Test:   tests/0_separate/test_separate.c */
#pragma once
#include "reader.h"

struct cloth {
    const struct file_cloth *head;
    const struct file_node *nodes;
    const struct file_bump *bumps;
    const struct file_link *links;
    const struct file_sway *sways;
    uint32_t first;                  /* how many nodes the cloths before it have */
};

struct rest {
    const struct file_swing *swing;
    uint32_t cloth_count;
    struct cloth *cloths;
    uint32_t node_count;             /* of all cloths */
    const uint8_t *cloth_bytes;      /* all of them as they lie in the file */
    size_t cloths_size;
    const struct file_looking *looking;
    const struct file_steps *steps;
    uint32_t state_count, move_count;
    const struct file_state **states;
    const struct file_move *moves;
};

size_t rest_state_size(const struct file_state *state);             /* with its frames and extras */
const uint32_t *rest_feet(const struct file_state *state);          /* of each of its frames, which feet stand: enum feet */

/* Reads up to the last move. more: how many counts stand behind those of states and moves: none, but for an earlier file; counts: NULL, or where all
 * of them are then. False if the file ends before; the reader then says why. */
bool rest_read(struct rest *rest, uint32_t cloths, uint32_t more, const uint32_t **counts, struct reader *r);
bool rest_ends(struct reader *r);                                   /* whether nothing follows any more; if something does, the reader says so */
void rest_free(struct rest *rest);
