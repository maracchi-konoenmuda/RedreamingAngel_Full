/* swing_table.c: tells in one small table how all that hangs on the dancers swings over a whole section.
 * In:     the matrix of what hangs over the section, and those of its moves
 * Out:    the table on the console, the dancers beside each other
 * Test:   tests/7_flow/test_flow.c */
#include "swing_table.h"
#include "alike.h"
#include "apart.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { WIDE = 53, NAME_WIDE = 27, ACROSS = SCREEN_WIDE / WIDE, MOST_LINES = 128 };    /* letters; and dancers beside each other */
static const double FEW_DEGREES = 5;                 /* what is told of Moonlit has to differ by more, as less is not seen on a cape */

struct list { int count; char lines[MOST_LINES][WIDE]; };
#define ADD(list, ...) do { if ((list)->count < MOST_LINES) _snprintf_s((list)->lines[(list)->count++], WIDE, _TRUNCATE, __VA_ARGS__); } while (0)

/* The move with the longest moving hold that all of them have; NO_MOVE if there is none. */
static int longest_hold(const struct cast *cast, const struct overview_row *rows, int count)
{
    int longest = 0, move = NO_MOVE;
    for (int i = 0; i < count; i++) {
        int shortest = -1;
        for (int who = 0; who < cast->text->dancer_count; who++) {
            const struct column *c = &rows[i].move.columns[who][OUTFIT_DEFAULT];
            int length = c->body.quiet.first == NO_FRAME ? 0 : max(c->body.quiet.last - max(c->body.quiet.first, c->body.tsume.last), 0);    /* the next move may lie in the same one: it only has what is left */
            if (c->is_there) shortest = shortest < 0 ? length : min(shortest, length);
        }
        if (shortest > longest) { longest = shortest; move = i; }
    }
    return move;
}

static bool is_as_usual(const struct hang_cell *h, const struct column *defaults)    /* what Moonlit has as the default outfit does */
{
    const struct hang_cell *usual = thing_called(defaults, h->name);
    return usual && usual->is_late_known == h->is_late_known && fabs(usual->late - h->late) <= FEW_FRAMES && fabs(usual->mean - h->mean) <= FEW_DEGREES && fabs(usual->most - h->most) <= FEW_DEGREES;
}

static void list_things(struct list *list, const struct column *c, const struct column *defaults, const struct column *at_rest)
{
    bool titled = !defaults;
    for (int k = 0; c->is_there && k < c->hang_count; k++) {
        const struct hang_cell *h = &c->hangs[k], *r = at_rest && h->name ? thing_called(at_rest, h->name) : NULL;
        char late[8] = "?", rest[8] = "-";
        if (!h->name || (defaults && defaults->is_there && is_as_usual(h, defaults))) continue;
        if (!titled) { ADD(list, "in Moonlit:"); titled = true; }
        if (h->is_late_known) sprintf_s(late, sizeof late, "%.0f", h->late);
        if (r && r->rests == RESTS) sprintf_s(rest, sizeof rest, "%.0f", r->rest);
        if (r && r->rests == GOES_ON) strcpy_s(rest, sizeof rest, "on");
        ADD(list, "%-*.*s%4s%9.0f%5.0f%5s", NAME_WIDE, NAME_WIDE - 1, h->name, late, h->mean, h->most, rest);
    }
}

void say_swing(const struct cast *cast, const struct overview_row *rows, int count, const struct flow_matrix *hanging)
{
    static struct list lists[MOST_DANCERS];
    int hold = longest_hold(cast, rows, count), told[MOST_DANCERS], number = 0;
    for (int i = 0; i < cast->text->dancer_count; i++) {
        lists[i].count = 0;
        for (int outfit = 0; outfit < OUTFITS; outfit++)
            list_things(&lists[i], &hanging->columns[i][outfit], outfit == OUTFIT_DEFAULT ? NULL : &hanging->columns[i][OUTFIT_DEFAULT], hold == NO_MOVE ? NULL : &rows[hold].move.columns[i][outfit]);
        if (lists[i].count) told[number++] = i;
    }
    if (!number) return;
    printf("Swing over the whole section. late: frames after what carries it; ?: not turning as that does. hanging, most: degrees from hanging down, mean and at most.\n");
    if (hold == NO_MOVE) printf("rest: -, as there is no moving hold that all of them have\n");
    else printf("rest: frames from the tsume of %d-%d, with the longest moving hold, until it rests; on: it does not\n", rows[hold].move.move.frames.first, rows[hold].move.move.frames.last);
    for (int from = 0; from < number; from += ACROSS) {
        int to = min(from + ACROSS, number), lines = 0;
        for (int i = from; i < to; i++) {
            printf("%-*.*s%4s%9s%5s%5s%s", NAME_WIDE, NAME_WIDE - 1, cast->text->dancers[told[i]].name, "late", "hanging", "most", "rest", i == to - 1 ? "\n" : "   ");
            lines = max(lines, lists[told[i]].count);
        }
        for (int line = 0; line < lines; line++) for (int i = from; i < to; i++) {
            const struct list *l = &lists[told[i]];
            printf("%-*s%s", i == to - 1 ? 0 : WIDE, line < l->count ? l->lines[line] : "", i == to - 1 ? "\n" : "");
        }
    }
    printf("\n");
}
