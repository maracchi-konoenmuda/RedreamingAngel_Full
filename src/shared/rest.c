/* rest.c: finds its way through what follows the clips in a character's file.
 * In:     a file, read up to there
 * Out:    where each of its things lies
 * Test:   tests/0_separate/test_separate.c */
#include "rest.h"
#include <stdlib.h>

_Static_assert(sizeof(struct file_swing) == 12 && sizeof(struct file_cloth) == 96 && sizeof(struct file_node) == 76 && sizeof(struct file_bump) == 36, "as in the file");
_Static_assert(sizeof(struct file_link) == 16 && sizeof(struct file_sway) == 32 && sizeof(struct file_looking) == 40 && sizeof(struct file_steps) == 144, "as in the file");
_Static_assert(sizeof(struct file_state) == 84 && sizeof(struct file_extra) == 16 && sizeof(struct file_move) == 48, "as in the file");

enum { MOST_STATES = 4096 };                      /* no character has a tenth of it */

size_t rest_state_size(const struct file_state *state)
{
    return sizeof *state + (size_t)state->frames * sizeof(uint32_t) + (size_t)state->extras * sizeof(struct file_extra);
}
const uint32_t *rest_feet(const struct file_state *state) { return (const uint32_t *)(state + 1); }

static bool read_cloths(struct rest *rest, uint32_t cloths, struct reader *r)
{
    static const char WHAT[] = "what swings";
    if (!(rest->cloths = calloc((size_t)cloths + 1, sizeof *rest->cloths))) return refuse(r->why, "there is no memory for it.");
    rest->cloth_bytes = r->next;
    for (rest->cloth_count = 0; rest->cloth_count < cloths; rest->cloth_count++) {
        struct cloth *cloth = &rest->cloths[rest->cloth_count];
        const struct file_cloth *head = cloth->head = take(r, 1, sizeof *head, WHAT);
        if (!head || !(cloth->nodes = take(r, head->nodes, sizeof *cloth->nodes, WHAT)) || !(cloth->bumps = take(r, head->bumps, sizeof *cloth->bumps, WHAT))
            || !(cloth->links = take(r, head->links, sizeof *cloth->links, WHAT)) || !(cloth->sways = take(r, head->sways, sizeof *cloth->sways, WHAT))) return false;
        cloth->first = rest->node_count;
        rest->node_count += head->nodes;
    }
    rest->cloths_size = (size_t)(r->next - rest->cloth_bytes);
    return true;
}

static bool read_states(struct rest *rest, struct reader *r)
{
    static const char WHAT[] = "how she is driven";
    if (rest->state_count > MOST_STATES) return refuse(r->why, "it claims to hold more states than any character has.");
    if (!(rest->states = calloc((size_t)rest->state_count + 1, sizeof *rest->states))) return refuse(r->why, "there is no memory for it.");
    for (uint32_t i = 0; i < rest->state_count; i++) {
        const struct file_state *state = rest->states[i] = take(r, 1, sizeof *state, WHAT);
        if (!state || !take(r, state->frames, sizeof(uint32_t), WHAT) || !take(r, state->extras, sizeof(struct file_extra), WHAT)) return false;
        if (!ends(state->name, NAME_ROOM)) return refuse(r->why, "a state has no proper name.");
    }
    return (rest->moves = take(r, rest->move_count, sizeof *rest->moves, WHAT)) != NULL;
}

bool rest_read(struct rest *rest, uint32_t cloths, uint32_t more, const uint32_t **counts, struct reader *r)
{
    static const char WHAT[] = "how she looks and is driven";
    *rest = (struct rest){ 0 };
    if (!(rest->swing = take(r, 1, sizeof *rest->swing, WHAT)) || !read_cloths(rest, cloths, r) || !(rest->looking = take(r, 1, sizeof *rest->looking, WHAT))) return false;
    const uint32_t *all = take(r, (size_t)2 + more, sizeof *all, WHAT);
    if (!all || !(rest->steps = take(r, 1, sizeof *rest->steps, WHAT))) return false;
    if (counts) *counts = all;
    rest->state_count = all[0];
    rest->move_count = all[1];
    return read_states(rest, r);
}

bool rest_ends(struct reader *r) { return !r->left || refuse(r->why, "it goes on for %zu bytes after its end.", r->left); }

void rest_free(struct rest *rest)
{
    free(rest->cloths);
    free((void *)rest->states);
    *rest = (struct rest){ 0 };
}
