/* dance_moves.c: reads the lines of a dance's text that say what its moves are meant to be: from which key pose to which, by which lead, and what the key pose tells.
 * In:     a line's word and what stands behind it, one line after another
 * Out:    the moves, or in plain words what is wrong in a line
 * Test:   tests/7_flow/test_flow.c */
#include "dance_text.h"
#include <stdio.h>
#include <string.h>

const char *const PART_WORDS[BODY_PARTS] = { "hips", "chest", "head", "arms", "hands", "feet" };
const char LEFT_OPEN[] = "open";
bool is_left_open(const char *said) { return !*said || !strcmp(said, LEFT_OPEN); }

static const char MOVE[] = "move needs its frames from key pose to key pose, its lead, and what she does, as in: move 600-623 hips Step to the side; "
                           "the lead is hips, chest, head, arms, hands or feet";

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

static const char *take_move(struct dance_text *t, const char *said)
{
    if (t->move_count == MOST_MOVES) return "there are too many moves; 1024 are the most.";
    struct move_text *m = &t->moves[t->move_count];
    char lead[16];
    int end = 0, part = 0;
    *m = (struct move_text){ .held = NO_FRAME, .like = NO_MOVE };
    if (sscanf(said, "%d-%d %15s %n", &m->frames.first, &m->frames.last, lead, &end) != 3 || !end || !said[end]) return MOVE;
    while (part < BODY_PARTS && strcmp(lead, PART_WORDS[part])) part++;
    if (part == BODY_PARTS) return MOVE;
    m->lead = (enum body_part)part;
    said += end;
    if (m->frames.first < 0 || m->frames.last <= m->frames.first) return "this move ends before it begins.";
    if (t->move_count && m->frames.first < m[-1].frames.first) return "this move begins before the one above it does; they stand in the order of the dance.";
    if (dance_move_called(t, said) >= 0) return "another move is called so already; a line \"like\" could not tell them apart.";
    const char *fault = take(m->name, said);
    if (!fault) t->move_count++;
    return fault;
}

static const char *take_hold(struct move_text *m, const char *said)
{
    int until, end = 0;
    if (sscanf(said, "%d%n", &until, &end) != 1 || said[end]) return "moving-hold needs the last frame of it, as in: moving-hold 641";
    if (until <= m->frames.last) return "this moving hold is over before the key pose.";
    m->held = until;
    return NULL;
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
    if (!t->move_count) { *fault = "a line \"move\" has to come before this one."; return true; }
    struct move_text *m = &t->moves[t->move_count - 1];
    if (which == HOLD ? m->held != NO_FRAME : *(which == LIKE ? m->like_what : m->tells)) *fault = "the move above has such a line already.";
    else *fault = which == HOLD ? take_hold(m, said) : take(which == LIKE ? m->like_what : m->tells, said);
    return true;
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
