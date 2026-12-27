/* rest.c: finds its way through what follows the clips in a character's file.
 * In:     a file of the earlier or of the new form, read up to there
 * Out:    where each of its things lies
 * Test:   tests/0_separate/test_separate.c
 *
 * An earlier file holds more than form.h says: beside the counts of states and moves two more, of forms; after the moves the forms, by which one
 * dancer becomes another in combat; and a gauge of combat, which ends the file. Nothing is left of these in the new ones. */
#include "rest.h"
#include <stdlib.h>

_Static_assert(sizeof(struct file_swing) == 12 && sizeof(struct file_cloth) == 96 && sizeof(struct file_node) == 76 && sizeof(struct file_bump) == 36, "as in the file");
_Static_assert(sizeof(struct file_link) == 16 && sizeof(struct file_limit) == 32 && sizeof(struct file_looking) == 40 && sizeof(struct file_steps) == 144, "as in the file");
_Static_assert(sizeof(struct file_state) == 84 && sizeof(struct file_extra) == 16 && sizeof(struct file_move) == 48, "as in the file");

enum { MOST_STATES = 4096 };                      /* no character has a tenth of it */
struct form { uint8_t unknown[128]; };            /* a move leads into it as into a state; their numbers go on after the states' */
struct other_form { uint8_t unknown[216]; };
struct gauge { char name[NAME_ROOM]; uint32_t marks; uint8_t unknown[24]; };
struct gauge_mark { uint8_t unknown[24]; };

size_t rest_state_size(const struct file_state *state)
{
    return sizeof *state + (size_t)state->frames * sizeof(uint32_t) + (size_t)state->extras * sizeof(struct file_extra);
}

static bool read_cloths(struct rest *rest, uint32_t cloths, struct reader *r)
{
    static const char WHAT[] = "what swings";
    rest->cloths = r->next;
    for (uint32_t i = 0; i < cloths; i++) {
        const struct file_cloth *cloth = take(r, 1, sizeof *cloth, WHAT);
        if (!cloth || !take(r, cloth->nodes, sizeof(struct file_node), WHAT) || !take(r, cloth->bumps, sizeof(struct file_bump), WHAT)
            || !take(r, cloth->links, sizeof(struct file_link), WHAT) || !take(r, cloth->limits, sizeof(struct file_limit), WHAT)) return false;
    }
    rest->cloths_size = (size_t)(r->next - rest->cloths);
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

static bool pass_combat(const uint32_t forms[2], struct reader *r)
{
    static const char WHAT[] = "what belongs to combat";
    if (!take(r, forms[0], sizeof(struct form), WHAT) || !take(r, forms[1], sizeof(struct other_form), WHAT)) return false;
    const struct gauge *gauge = take(r, 1, sizeof *gauge, WHAT);
    return gauge && take(r, gauge->marks, sizeof(struct gauge_mark), WHAT);
}

bool rest_read(struct rest *rest, uint32_t cloths, bool earlier, struct reader *r)
{
    static const char WHAT[] = "how she looks and is driven";
    *rest = (struct rest){ 0 };
    if (!(rest->swing = take(r, 1, sizeof *rest->swing, WHAT)) || !read_cloths(rest, cloths, r) || !(rest->looking = take(r, 1, sizeof *rest->looking, WHAT))) return false;
    const uint32_t *counts = take(r, earlier ? 4 : 2, sizeof *counts, WHAT);
    if (!counts || !(rest->steps = take(r, 1, sizeof *rest->steps, WHAT))) return false;
    rest->state_count = counts[0];
    rest->move_count = counts[1];
    rest->form_count = earlier ? counts[2] : 0;
    if (!read_states(rest, r) || (earlier && !pass_combat(counts + 2, r))) return false;
    return !r->left || refuse(r->why, "it goes on for %zu bytes after its end.", r->left);
}

void rest_free(struct rest *rest)
{
    free((void *)rest->states);
    *rest = (struct rest){ 0 };
}
