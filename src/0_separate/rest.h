/* rest.h: what follows the clips in a character's file: for swinging, looking and driving. It is taken over, but nothing reads it yet.
 * In:     a file of the earlier or of the new form, read up to there
 * Out:    where each of its things lies
 * Test:   tests/0_separate/test_separate.c */
#pragma once
#include "reader.h"

struct rest {
    const struct file_swing *swing;
    const uint8_t *cloths;           /* all of them, one after the other */
    size_t cloths_size;
    const struct file_looking *looking;
    const struct file_steps *steps;
    uint32_t state_count, move_count, form_count;    /* form_count: only in an earlier file: how many others she can become in combat */
    const struct file_state **states;
    const struct file_move *moves;
};

size_t rest_state_size(const struct file_state *state);    /* with its frames and extras */

/* It has to end where the file does. False if it does not; the reader then says why. */
bool rest_read(struct rest *rest, uint32_t cloths, bool earlier, struct reader *r);
void rest_free(struct rest *rest);
