/* dance_fill_moves.c: puts what a dance says of its moves into the structure that all programs go by, and refuses what cannot be: from which key pose to which, by which lead, and what the key pose tells.
 * In:     one thing that is said of a move, already taken apart
 * Out:    the moves, or in plain words what is wrong with what was said
 * Test:   tests/shared/test_whole_dance.c
 *         What a text may say of it is tested by tests/7_flow/test_flow.c. */
#include "dance_fill.h"
#include <string.h>

const char *const PART_WORDS[BODY_PARTS] = { "hips", "chest", "head", "arms", "hands", "feet" };
const char LEFT_OPEN[] = "open";
bool is_left_open(const char *said) { return !*said || !strcmp(said, LEFT_OPEN); }

static const char HAS_ONE[] = "the move above has such a line already.", NO_MOVE_YET[] = "a line \"move\" has to come before this one.";

int dance_move_called(const struct dance_text *t, const char *name)
{
    for (int i = 0; i < t->move_count; i++) if (strcmp(name, LEFT_OPEN) && !strcmp(t->moves[i].name, name)) return i;
    return NO_MOVE;
}

static const char *take(char to[MOVE_ROOM], const char *said)
{
    if (strlen(said) >= MOVE_ROOM) return "this is too long; 255 letters are the most.";
    strcpy_s(to, MOVE_ROOM, said);
    for (char *tab = to; (tab = strchr(tab, '\t')) != NULL;) *tab = ' ';    /* it stands between two values in what src/7_flow writes */
    return NULL;
}

const char *fill_move(struct dance_text *t, struct frames frames, enum body_part lead, const char *name)
{
    if (t->move_count == MOST_MOVES) return "there are too many moves; 1024 are the most.";
    struct move_text *m = &t->moves[t->move_count];
    *m = (struct move_text){ .frames = frames, .lead = lead, .held = NO_FRAME, .like = NO_MOVE };
    if (frames.first < 0 || frames.last <= frames.first) return "this move ends before it begins.";
    if (t->move_count && frames.first < m[-1].frames.first) return "this move begins before the one above it does; they stand in the order of the dance.";
    if (dance_move_called(t, name) >= 0) return "another move is called so already; a line \"like\" could not tell them apart.";
    const char *fault = take(m->name, name);
    if (!fault) t->move_count++;
    return fault;
}

const char *fill_move_tells(struct dance_text *t, const char *said)
{
    struct move_text *m = &t->moves[t->move_count - 1];
    return !t->move_count ? NO_MOVE_YET : *m->tells ? HAS_ONE : take(m->tells, said);
}
const char *fill_move_like(struct dance_text *t, const char *said)
{
    struct move_text *m = &t->moves[t->move_count - 1];
    return !t->move_count ? NO_MOVE_YET : *m->like_what ? HAS_ONE : take(m->like_what, said);
}
const char *fill_move_held(struct dance_text *t, int until)
{
    struct move_text *m = &t->moves[t->move_count - 1];
    if (!t->move_count) return NO_MOVE_YET;
    if (m->held != NO_FRAME) return HAS_ONE;
    if (until <= m->frames.last) return "this moving hold is over before the key pose.";
    m->held = until;
    return NULL;
}

bool dance_moves_find_like(struct dance_text *t, char why[REASON_ROOM])    /* it may come further down */
{
    for (int i = 0; i < t->move_count; i++) {
        struct move_text *m = &t->moves[i];
        if (!*m->like_what) continue;
        m->like = dance_move_called(t, m->like_what);
        if (m->like < 0 || m->like == i) return refuse(why, "the move %d-%d is to be like \"%s\", which is no other move.", m->frames.first, m->frames.last, m->like_what);
    }
    return true;
}
