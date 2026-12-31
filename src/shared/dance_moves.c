/* dance_moves.c: takes the lines of a dance's text apart that say what its moves are meant to be: from which key pose to which, by which lead, and what the key pose tells.
 * In:     a line's word and what stands behind it, one line after another
 * Out:    the moves, or in plain words what is wrong in a line
 * Test:   tests/7_flow/test_flow.c */
#include "dance_fill.h"
#include <stdio.h>
#include <string.h>

static const char MOVE[] = "move needs its frames from key pose to key pose, its lead, and what she does, as in: move 600-623 hips Step to the side; "
                           "the lead is hips, chest, head, arms, hands or feet";

static const char *take_move(struct dance_text *t, const char *said)
{
    struct frames frames;
    char lead[16];
    int end = 0, part = 0;
    if (sscanf(said, "%d-%d %15s %n", &frames.first, &frames.last, lead, &end) != 3 || !end || !said[end]) return MOVE;
    while (part < BODY_PARTS && strcmp(lead, PART_WORDS[part])) part++;
    return part == BODY_PARTS ? MOVE : fill_move(t, frames, (enum body_part)part, said + end);
}

static const char *take_hold(struct dance_text *t, const char *said)
{
    int until, end = 0;
    if (sscanf(said, "%d%n", &until, &end) != 1 || said[end]) return "moving-hold needs the last frame of it, as in: moving-hold 641";
    return fill_move_held(t, until);
}

bool dance_moves_take(struct dance_text *t, const char *word, const char *said, const char **fault)
{
    static const char *const OF_A_MOVE[] = { "tells", "like", "moving-hold" };
    enum { TELLS, LIKE, HOLD, WORDS };
    int which = 0;
    bool is_move = !strcmp(word, "move");
    *fault = NULL;
    while (which < WORDS && strcmp(word, OF_A_MOVE[which])) which++;
    if (!is_move && which == WORDS) return false;
    if (!*said) { *fault = "nothing stands after this word."; return true; }
    if (is_move) { *fault = take_move(t, said); return true; }
    if (which == HOLD && t->move_count && t->moves[t->move_count - 1].held == NO_FRAME) *fault = take_hold(t, said);
    else *fault = which == HOLD ? fill_move_held(t, NO_FRAME) : which == LIKE ? fill_move_like(t, said) : fill_move_tells(t, said);
    return true;
}
