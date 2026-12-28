/* apart.c: says in which frames two moves are apart by more than a few, and nothing else of them.
 * In:     each move, the one it is like, and the same one in another dance
 * Out:    a line for each pair, wrapped at the width of the screen
 * Test:   tests/7_flow/test_flow.c */
#include "apart.h"
#include "alike.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { WORD_ROOM = 256, LAST_TO_BEGIN = BODY_PARTS, TSUME_LENGTH, SETTLE_LENGTH, LENGTHS };    /* the first ones are the parts of the body */

bool are_near(int a, int b) { return a == b || (a != NO_FRAME && b != NO_FRAME && abs(a - b) <= FEW_FRAMES); }

void wrap_begin(struct wrapped *line, struct frames frames, const char *head)
{
    char at[32];
    sprintf_s(at, sizeof at, "%d-%d", frames.first, frames.last);
    *line = (struct wrapped){ .indent = FRAMES_WIDE };
    line->at = printf("%-*s%s", line->indent, at, head);
}
void wrap_word(struct wrapped *line, const char *word)
{
    int length = (int)strlen(word);
    if (line->words++) line->at += printf(";");
    if (line->at + 1 + length >= SCREEN_WIDE) line->at = printf("\n%*s", line->indent, "") - 1;
    else if (line->words > 1) line->at += printf(" ");
    line->at += printf("%s", word);
}

/* ---- Beside another ---- */

static const char *name_of(int which)
{
    static const char *const LENGTH_WORDS[] = { "last to begin", "tsume, how long", "settle" };
    return which < BODY_PARTS ? PART_WORDS[which] : LENGTH_WORDS[which - BODY_PARTS];
}
static int length_of(const struct phases *p, int which)    /* frames; NO_FRAME if there is none */
{
    if (p->lead_at == NO_FRAME) return NO_FRAME;
    if (which == LAST_TO_BEGIN) return p->last_at - p->lead_at;
    if (which == TSUME_LENGTH) return p->tsume.last - p->tsume.first;
    if (which == SETTLE_LENGTH) return settle_of(p);
    return p->parts[which].begins == NO_FRAME ? NO_FRAME : p->parts[which].begins - p->lead_at;
}

struct pair { double here, there; bool is_here, is_there; };    /* frames, by our beats */
static struct pair pair_of(const struct cast *cast, const struct column *c, const struct cast *other, const struct column *that, int which)
{
    int here = length_of(&c->body, which), there = length_of(&that->body, which);
    return (struct pair){ here, there * cast->beat / other->beat, here != NO_FRAME, there != NO_FRAME };
}
static bool is_apart(struct pair p) { return p.is_here != p.is_there || (p.is_here && fabs(p.here - p.there) > FEW_FRAMES); }
static void put_pair(struct wrapped *line, const char *what, const char *name, struct pair p)    /* name: whose; "" if it is so with all */
{
    char word[WORD_ROOM], here[16] = "none", there[16] = "none";
    if (p.is_here) sprintf_s(here, sizeof here, "%.0f", p.here);
    if (p.is_there) sprintf_s(there, sizeof there, "%.0f", p.there);
    int at = sprintf_s(word, sizeof word, "%s %s%s%s | %s", what, name, *name ? " " : "", here, there);
    if (p.is_here && p.is_there) sprintf_s(word + at, sizeof word - at, " (%+.0f)", p.here - p.there);
    wrap_word(line, word);
}

static void say_lengths(struct wrapped *line, const struct cast *cast, const struct flow_matrix *m, const struct cast *other, const struct flow_matrix *that, int which)
{
    struct pair first = { 0 };
    int told = 0, with_first = 0;
    for (int say = 0; say < 2; say++) {    /* first it is seen whether it is so with all of them */
        for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) if (is_told(cast, m, i, outfit)) {
            const struct column *beside = same_dancer(cast, i, outfit, other, that);
            char name[HER_NAME_ROOM];
            if (!beside) continue;
            struct pair p = pair_of(cast, &m->columns[i][outfit], other, beside, which);
            name_her(cast, i, outfit, name);
            if (say) { if (is_apart(p)) put_pair(line, name_of(which), name, p); continue; }
            if (!told++) first = p;
            with_first += is_apart(p) && p.is_here == first.is_here && p.is_there == first.is_there && fabs(p.here - first.here) <= FEW_FRAMES && fabs(p.there - first.there) <= FEW_FRAMES;
        }
        if (told && with_first == told) { put_pair(line, name_of(which), "", first); return; }
    }
}

/* Over a whole section, where lateness is sure; that of a single move is not. */
static void say_things_apart(struct wrapped *line, const struct cast *cast, const struct flow_matrix *m, const struct cast *other, const struct flow_matrix *that)
{
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct column *c = &m->columns[i][outfit], *defaults = &m->columns[i][OUTFIT_DEFAULT], *beside = same_dancer(cast, i, outfit, other, that);
        for (int k = 0; c->is_there && beside && k < c->hang_count; k++) {
            const struct hang_cell *h = &c->hangs[k], *t = h->name ? thing_called(beside, h->name) : NULL;
            char name[HER_NAME_ROOM], what[HER_NAME_ROOM + 16];
            if (!t || (outfit != OUTFIT_DEFAULT && defaults->is_there && same_hanging(c, defaults, k))) continue;
            struct pair late = { h->late, t->late * cast->beat / other->beat, true, true };
            name_her(cast, i, outfit, name);
            sprintf_s(what, sizeof what, "%s late", h->name);
            if (h->is_late_known && t->is_late_known && is_apart(late)) put_pair(line, what, name, late);
        }
    }
}

static void say_pair(const struct cast *cast, const struct flow_matrix *m, const struct cast *other, const struct flow_matrix *that, const char *head)
{
    char before[96];
    struct wrapped line;
    sprintf_s(before, sizeof before, "%s %d-%d: ", head, that->move.frames.first, that->move.frames.last);
    wrap_begin(&line, m->move.frames, before);
    for (int i = 0; i < cast->text->dancer_count; i++) if (m->columns[i][OUTFIT_DEFAULT].is_there && !same_dancer(cast, i, OUTFIT_DEFAULT, other, that)) {
        char word[HER_NAME_ROOM + 32];
        sprintf_s(word, sizeof word, "%s is not there", cast->text->dancers[i].name);
        wrap_word(&line, word);
    }
    for (int which = 0; which < LENGTHS; which++) say_lengths(&line, cast, m, other, that, which);
    printf(line.words ? "\n" : "nothing\n");
}

void say_beside_others(const struct cast *cast, const struct overview_row *rows, int count, const struct cast *other, const struct flow_matrix *hanging, const struct flow_matrix *hanging_there)
{
    bool any = false;
    for (int i = 0; i < count; i++) any |= rows[i].has_like || rows[i].has_against;
    if (!any) return;
    printf("Beside another move, here | there (difference): what is more than %d frames apart. Parts by how long after the lead they begin. --move tells the rest\n", FEW_FRAMES);
    for (int i = 0; i < count; i++) {
        if (rows[i].has_like) say_pair(cast, &rows[i].move, cast, &rows[i].like, "like");
        if (rows[i].has_against) say_pair(cast, &rows[i].move, other, &rows[i].against, "in the other dance");
    }
    if (hanging && hanging_there) {
        struct wrapped line;
        wrap_begin(&line, hanging->move.frames, "swing in the same frames of the other dance: ");
        say_things_apart(&line, cast, hanging, other, hanging_there);
        printf(line.words ? "\n" : "nothing\n");
    }
}
