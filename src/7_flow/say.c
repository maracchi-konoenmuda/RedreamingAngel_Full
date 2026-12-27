/* say.c: tells a matrix to people: the move as it is meant, and beside it what is there.
 * In:     matrices, and the text they were taken by
 * Out:    tables and sentences on the console. Where text and dance differ it says so, and never that one of them is wrong
 * Test:   tests/7_flow/test_flow.c */
#include "say.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { WORD_ROOM = 64, FIRST_COLUMN = 31, COLUMN = 25, WIDE_COLUMN = 46 };    /* letters */

/* ---- What is the same is told once ---- */

/* A frame more or less is not seen. */
static bool near_by(int a, int b) { return a == b || (a != NO_FRAME && b != NO_FRAME && abs(a - b) <= 1); }
static bool same_way(const struct way_off *a, const struct way_off *b) { return near_by(a->frame, b->frame) && (a->frame == NO_FRAME || (a->part == b->part && a->side == b->side && fabs(a->much - b->much) < 0.05)); }
static bool same_cell(const struct cell *a, const struct cell *b) { return near_by(a->begins, b->begins) && (a->begins == NO_FRAME || fabs(a->fast - b->fast) < 0.1); }
bool same_body(const struct column *a, const struct column *b)
{
    const struct phases *p = &a->body, *q = &b->body;
    if (!a->is_there || !b->is_there || a->is_statue != b->is_statue) return false;
    for (int part = 0; part < BODY_PARTS; part++) if (!same_cell(&p->parts[part], &q->parts[part])) return false;
    for (int side = 0; side < SIDES; side++) if (p->feet[side].is != q->feet[side].is || !near_by(p->feet[side].frame, q->feet[side].frame)) return false;
    return p->is_tsume_clear == q->is_tsume_clear && near_by(p->tsume.first, q->tsume.first) && near_by(p->tsume.last, q->tsume.last) && fabs(p->fast - q->fast) < 0.1 && near_by(p->key_pose, q->key_pose)
        && near_by(p->last_at, q->last_at) && near_by(p->quiet.first, q->quiet.first) && near_by(p->quiet.last, q->quiet.last) && same_way(&p->wind_back, &q->wind_back) && same_way(&p->breakdown, &q->breakdown);
}

static const struct hang_cell *thing_called(const struct column *c, const char *name)
{
    for (int i = 0; i < c->hang_count; i++) if (c->hangs[i].name && !strcmp(c->hangs[i].name, name)) return &c->hangs[i];
    return NULL;
}
bool same_hanging(const struct column *c, const struct column *defaults, int i)
{
    const struct hang_cell *a = &c->hangs[i], *b = thing_called(defaults, a->name);
    return b && a->is_late_known == b->is_late_known && a->late == b->late && a->rests == b->rests && a->rest == b->rest && fabs(a->mean - b->mean) < 0.5 && fabs(a->most - b->most) < 0.5;
}

const struct column *same_dancer(const struct cast *cast, int dancer, int outfit, const struct cast *other, const struct flow_matrix *that)
{
    for (int i = 0; i < other->text->dancer_count; i++)
        if (!strcmp(cast->text->dancers[dancer].name, other->text->dancers[i].name)) return that->columns[i][outfit].is_there ? &that->columns[i][outfit] : NULL;
    return NULL;
}

/* The columns that are told: Moonlit only if her body goes otherwise in it. */
static bool is_told(const struct cast *cast, const struct flow_matrix *m, int dancer, int outfit)
{
    const struct column *c = &m->columns[dancer][outfit];
    return dancer < cast->text->dancer_count && c->is_there && (outfit == OUTFIT_DEFAULT || !same_body(c, &m->columns[dancer][OUTFIT_DEFAULT]));
}
static void name_her(const struct cast *cast, int dancer, int outfit, char name[2 * TEXT_ROOM])
{
    sprintf_s(name, 2 * TEXT_ROOM, "%s%s", cast->text->dancers[dancer].name, outfit == OUTFIT_MOONLIT ? ", Moonlit" : "");
}

/* ---- The body ---- */

static const char *side_of(int part, int side) { return part < PART_ARMS ? "" : side == LEFT ? " l" : " r"; }

typedef void tell(double beat, const struct column *c, int which, char word[WORD_ROOM]);    /* which: part of the body, or foot */

static void tell_lead(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    (void)beat; (void)which;
    if (c->body.lead_at == NO_FRAME) strcpy_s(word, WORD_ROOM, "nothing moves");
    else sprintf_s(word, WORD_ROOM, "%s, %d", PART_WORDS[c->body.lead], c->body.lead_at);
}
static void tell_last(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    int later = c->body.last_at - c->body.lead_at;
    (void)which;
    if (c->body.lead_at == NO_FRAME) strcpy_s(word, WORD_ROOM, "-");
    else sprintf_s(word, WORD_ROOM, "%s%s, %+d (%.2f)", PART_WORDS[c->body.last], side_of(c->body.last, c->body.last_side), later, later / beat);
}
static void tell_wind_back(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    const struct way_off *w = &c->body.wind_back;
    (void)beat; (void)which;
    if (w->frame == NO_FRAME) strcpy_s(word, WORD_ROOM, "none");
    else sprintf_s(word, WORD_ROOM, "%s%s, %.0f %% at %d", PART_WORDS[w->part], side_of(w->part, w->side), 100 * w->much, w->frame);
}
static void tell_tame(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    (void)which;
    if (!c->body.tame) strcpy_s(word, WORD_ROOM, "none");
    else sprintf_s(word, WORD_ROOM, "%d (%.2f)", c->body.tame, c->body.tame / beat);
}
static void tell_tsume(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    const struct frames *t = &c->body.tsume;
    (void)beat; (void)which;
    if (t->first == NO_FRAME) strcpy_s(word, WORD_ROOM, "-");
    else if (!c->body.is_tsume_clear) sprintf_s(word, WORD_ROOM, "none clear  %.1f", c->body.fast);
    else sprintf_s(word, WORD_ROOM, "%d to %d  %.1f", t->first, t->last, c->body.fast);
}
static void tell_tsume_length(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    int length = c->body.tsume.last - c->body.tsume.first;
    if (!c->body.is_tsume_clear) tell_tsume(beat, c, which, word);
    else sprintf_s(word, WORD_ROOM, "%d (%.2f)  %.1f", length, length / beat, c->body.fast);
}
static void tell_breakdown(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    const struct way_off *b = &c->body.breakdown;
    (void)beat; (void)which;
    if (b->frame == NO_FRAME) strcpy_s(word, WORD_ROOM, "goes straight");
    else sprintf_s(word, WORD_ROOM, "%s%s, %.2f at %d", PART_WORDS[b->part], side_of(b->part, b->side), b->much, b->frame);
}
static void tell_settle(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    int settle = settle_of(&c->body);
    (void)which;
    if (settle == NO_FRAME) strcpy_s(word, WORD_ROOM, "-");
    else sprintf_s(word, WORD_ROOM, "%d (%.2f)", settle, settle / beat);
}
static void tell_key_pose(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    (void)beat; (void)which;
    if (c->body.key_pose == NO_FRAME) strcpy_s(word, WORD_ROOM, "does not slow down");
    else sprintf_s(word, WORD_ROOM, "%d", c->body.key_pose);
}
static void tell_quiet(double beat, const struct column *c, int which, char word[WORD_ROOM])
{
    (void)beat; (void)which;
    if (c->body.quiet.first == NO_FRAME) strcpy_s(word, WORD_ROOM, "none");
    else sprintf_s(word, WORD_ROOM, "%d to %d", c->body.quiet.first, c->body.quiet.last);
}
static void tell_foot(double beat, const struct column *c, int side, char word[WORD_ROOM])
{
    static const char *const PLANTED[] = { "not planted", "planted all through", "planted from %d on", "planted until %d" };
    (void)beat;
    sprintf_s(word, WORD_ROOM, PLANTED[c->body.feet[side].is], c->body.feet[side].frame);
}
static void tell_part(double beat, const struct column *c, int part, char word[WORD_ROOM])
{
    const struct cell *cell = &c->body.parts[part];
    int later = cell->begins - c->body.lead_at;
    if (cell->begins == NO_FRAME) strcpy_s(word, WORD_ROOM, "hardly moves");
    else sprintf_s(word, WORD_ROOM, "%+d (%.2f)%s  %.1f%s", later, later / beat, cell->leads ? "*" : "", cell->fast, side_of(part, cell->side));
}
static void tell_both_parts(double beat, const struct column *c, double other_beat, const struct column *that, int part, char word[2 * WORD_ROOM])
{
    const struct cell *a = &c->body.parts[part], *b = &that->body.parts[part];
    int here = a->begins - c->body.lead_at, there = b->begins - that->body.lead_at;
    if (a->begins == NO_FRAME || b->begins == NO_FRAME) strcpy_s(word, 2 * WORD_ROOM, a->begins != NO_FRAME ? "hardly moves there" : b->begins != NO_FRAME ? "hardly moves here" : "hardly moves in either");
    else sprintf_s(word, 2 * WORD_ROOM, "%+d | %+d (%+.2f)  %.1f | %.1f (%+.1f)", here, there, here / beat - there / other_beat, a->fast, b->fast, a->fast - b->fast);
}

/* tell: NULL for the names of the dancers. that: what it stands beside, or NULL. */
static void say_row(const char *head, const struct cast *cast, const struct flow_matrix *m, const struct cast *other, const struct flow_matrix *that, tell *tell, int which)
{
    printf("  %-*s", FIRST_COLUMN, head);
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) if (is_told(cast, m, i, outfit)) {
        const struct column *c = &m->columns[i][outfit], *beside = that ? same_dancer(cast, i, outfit, other, that) : NULL;
        char here[WORD_ROOM], there[WORD_ROOM], word[2 * TEXT_ROOM + 2 * WORD_ROOM];
        if (!tell) name_her(cast, i, outfit, word);
        else if (that && !beside) strcpy_s(word, sizeof word, "she is not there");
        else if (that && tell == tell_part) tell_both_parts(cast->beat, c, other->beat, beside, which, word);
        else {
            tell(cast->beat, c, which, here);
            if (that) tell(other->beat, beside, which, there);
            sprintf_s(word, sizeof word, that ? "%s | %s" : "%s", here, there);
        }
        printf("%-*s", that ? WIDE_COLUMN : COLUMN, word);
    }
    printf("\n");
}

/* ---- What hangs ---- */

static void tell_late(const struct hang_cell *h, double beat, char word[WORD_ROOM])
{
    if (!h->is_late_known) strcpy_s(word, WORD_ROOM, "?");
    else sprintf_s(word, WORD_ROOM, "%.0f (%.2f)", h->late, h->late / beat);
}
static void tell_rest(const struct hang_cell *h, double beat, char word[WORD_ROOM])
{
    if (h->rests != RESTS) strcpy_s(word, WORD_ROOM, h->rests == NO_HOLD ? "-" : "goes on");
    else sprintf_s(word, WORD_ROOM, "%.0f (%.2f)", h->rest, h->rest / beat);
}

static bool any_hangs(const struct cast *cast, const struct flow_matrix *m)
{
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct column *c = &m->columns[i][outfit];
        for (int k = 0; c->is_there && k < c->hang_count; k++) if (c->hangs[k].name) return true;
    }
    return false;
}

/* For each dancer what hangs on her; of Moonlit only what the default outfit has not, or what does otherwise there. */
static void say_things(const struct cast *cast, const struct flow_matrix *m, const struct cast *other, const struct flow_matrix *that)
{
    if (!any_hangs(cast, m)) return;
    printf("  Frames (beats). ?: it does not turn as what carries it does. -: no moving hold. goes on: it does not come to rest in the moving hold\n");
    printf("  %-*s%-*s%-*s%s\n", FIRST_COLUMN, "Swing", COLUMN, that ? "late, here | there" : "late", COLUMN, "from hanging, degrees", "at rest after the tsume");
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct column *c = &m->columns[i][outfit], *beside = that ? same_dancer(cast, i, outfit, other, that) : NULL;
        char name[2 * TEXT_ROOM], late[WORD_ROOM], rest[WORD_ROOM], from[WORD_ROOM];
        bool named = false;
        for (int k = 0; c->is_there && k < c->hang_count; k++) {
            const struct hang_cell *h = &c->hangs[k];
            if (!h->name || (outfit == OUTFIT_MOONLIT && m->columns[i][OUTFIT_DEFAULT].is_there && same_hanging(c, &m->columns[i][OUTFIT_DEFAULT], k))) continue;
            if (!named) { name_her(cast, i, outfit, name); printf("  %s\n", name); named = true; }
            tell_late(h, cast->beat, late);
            tell_rest(h, cast->beat, rest);
            sprintf_s(from, sizeof from, "%.0f, at most %.0f", h->mean, h->most);
            if (that) {
                const struct hang_cell *t = beside ? thing_called(beside, h->name) : NULL;
                char late_there[WORD_ROOM] = "not there", rest_there[WORD_ROOM] = "not there", both[2 * WORD_ROOM + 4];
                if (t) { tell_late(t, other->beat, late_there); tell_rest(t, other->beat, rest_there); sprintf_s(from, sizeof from, "%.0f | %.0f (%+.0f)", h->mean, t->mean, h->mean - t->mean); }
                sprintf_s(both, sizeof both, "%s | %s", late, late_there);
                printf("    %-*s%-*s%-*s%s | %s\n", FIRST_COLUMN - 2, h->name, COLUMN, both, COLUMN, from, rest, rest_there);
            } else printf("    %-*s%-*s%-*s%s\n", FIRST_COLUMN - 2, h->name, COLUMN, late, COLUMN, from, rest);
        }
    }
}

void say_hanging(const struct cast *cast, const struct flow_matrix *m)
{
    if (!any_hangs(cast, m)) return;
    printf("Swing over the whole section, frames %d to %d\n", m->move.frames.first, m->move.frames.last);
    say_things(cast, m, NULL, NULL);
    printf("\n");
}

void say_not_keyed(const struct cast *cast)
{
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct dancer *d = &cast->dancers[i][outfit];
        char name[2 * TEXT_ROOM];
        int count = 0;
        name_her(cast, i, outfit, name);
        if (!d->is_there && (outfit == OUTFIT_DEFAULT || cast->text->dancers[i].outfit)) printf("%s was not measured: %s\n", name, d->why);
        for (int k = 0; d->is_there && k < d->thing_count; k++) if (!d->things[k].strand_count) printf(count++ ? ", %s" : "%s: the dance keys nothing of %s", count ? d->things[k].name : name, d->things[k].name);
        if (count) printf("\n");
    }
}

/* ---- Text against dance ---- */

static void say_lead_apart(const struct flow_matrix *m, const struct phases *p, const char *name, bool *apart)
{
    const char *written = PART_WORDS[m->move.lead];
    const struct cell *cell = &p->parts[m->move.lead];
    if (p->lead_at == NO_FRAME || cell->leads) return;
    if (cell->begins == NO_FRAME) printf("  DIFFERENT lead: by the text %s, which hardly move on %s; there it is %s.\n", written, name, PART_WORDS[p->lead]);
    else printf("  DIFFERENT lead: by the text %s; on %s it is %s, %d frames before.\n", written, name, PART_WORDS[p->lead], cell->begins - p->lead_at);
    *apart = true;
}
static void say_key_pose_apart(const struct cast *cast, const struct flow_matrix *m, const struct phases *p, const char *name, bool *apart)
{
    int written = m->move.frames.last, held = m->move.held;
    if (p->lead_at == NO_FRAME) return;
    if (!agrees_on_key_pose(p, written, cast->beat)) {
        if (p->key_pose == NO_FRAME) printf("  DIFFERENT key pose: by the text it is at %d; %s does not slow down there.\n", written, name);
        else printf("  DIFFERENT key pose: by the text it is at %d; %s settles from %d to %d.\n", written, name, min(p->tsume.last, p->key_pose), p->key_pose);
        *apart = true;
    }
    if (held != NO_FRAME && !agrees_on_hold(p, held, cast->beat)) {
        if (p->quiet.first == NO_FRAME) printf("  DIFFERENT moving hold: by the text it goes until %d; %s has none.\n", held, name);
        else printf("  DIFFERENT moving hold: by the text it goes until %d; on %s until %d.\n", held, name, p->quiet.last);
        *apart = true;
    }
}

/* What looks like a fault of GLOSSARY.md is only named, with its numbers. */
static void say_patterns(const struct flow_matrix *m, const struct column *c, const char *name)
{
    const struct phases *p = &c->body;
    if (p->is_cardboard) printf("  To look at: Cardboard on %s? Every part begins within %d frames, and they stop together too.\n", name, p->last_at - p->lead_at);
    if (p->is_dominoes) {
        printf("  To look at: Dominoes on %s? Every part begins the same wait after the one before:", name);
        for (int part = 0; part < BODY_PARTS; part++) if (p->parts[part].begins != NO_FRAME) printf(" %s %+d", PART_WORDS[part], p->parts[part].begins - p->lead_at);
        printf(".\n");
    }
    if (c->is_statue) printf("  To look at: Statue on %s? In the moving hold until %d nothing moves, no hair and no clothes either.\n", name, m->move.held);
}

/* ---- A move ---- */

void say_as_line(const struct move_text *move)
{
    printf("move         %d-%d %s %s\n", move->frames.first, move->frames.last, PART_WORDS[move->lead], move->name);
    if (*move->tells) printf("tells        %s\n", move->tells);
    if (move->held != NO_FRAME) printf("moving-hold  %d\n", move->held);
}

static bool is_open(const char *said) { return !*said || !strcmp(said, LEFT_OPEN); }
static void say_as_meant(const struct cast *cast, const struct move_text *move, bool is_written)
{
    double at = (move->frames.last / (double)FRAMES_A_SECOND - cast->text->first_bar) * cast->text->tempo / 60;    /* of the key pose, in beats */
    int bar = (int)floor(at / cast->text->beats);
    printf("%s\n", move->name);
    printf("  frames %d to %d, %.2f beats, to the key pose in bar %d at beat %.1f\n", move->frames.first, move->frames.last, (move->frames.last - move->frames.first) / cast->beat, bar + 1, at - bar * cast->text->beats + 1);
    if (!is_open(move->tells)) printf("  the key pose tells: %s\n", move->tells);
    if (is_open(move->name) || is_open(move->tells)) printf("  not filled in yet: %s%s%s\n", is_open(move->name) ? "what she does" : "", is_open(move->name) && is_open(move->tells) ? ", and " : "", is_open(move->tells) ? "what the key pose tells" : "");
    if (!is_written) return;
    printf("  the text: lead %s", PART_WORDS[move->lead]);
    if (move->held != NO_FRAME) printf(", moving hold until %d", move->held);
    printf("\n");
}

void say_move(const struct cast *cast, const struct flow_matrix *m, bool is_written)
{
    static const struct { const char *head; tell *tell; int which; } ROWS[] = {
        { "lead, and when it begins", tell_lead, 0 }, { "last to begin, after the lead", tell_last, 0 }, { "wind-back", tell_wind_back, 0 }, { "tame", tell_tame, 0 }, { "tsume, and how fast", tell_tsume, 0 },
        { "breakdown", tell_breakdown, 0 }, { "settle", tell_settle, 0 }, { "key pose", tell_key_pose, 0 }, { "moving hold", tell_quiet, 0 }, { "left foot", tell_foot, LEFT }, { "right foot", tell_foot, RIGHT },
    };
    bool apart = false, any = false;
    say_as_meant(cast, &m->move, is_written);
    for (int i = 0; i < cast->text->dancer_count; i++) {
        for (int outfit = 0; outfit < OUTFITS; outfit++) any |= m->columns[i][outfit].is_there;
        if (!m->columns[i][OUTFIT_DEFAULT].is_there) printf("  %s: %s\n", cast->text->dancers[i].name, m->columns[i][OUTFIT_DEFAULT].why);
    }
    if (!any) { printf("\n"); return; }
    say_row("The dance", cast, m, NULL, NULL, NULL, 0);
    for (int i = 0; i < _countof(ROWS); i++) say_row(ROWS[i].head, cast, m, NULL, NULL, ROWS[i].tell, ROWS[i].which);
    printf("  Overlap: begins so many frames (beats) after the lead; *: to the eye with it. Then how fast, in lengths of her own leg a second; l, r: left or right\n");
    for (int part = 0; part < BODY_PARTS; part++) say_row(PART_WORDS[part], cast, m, NULL, NULL, tell_part, part);
    say_things(cast, m, NULL, NULL);
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) if (is_told(cast, m, i, outfit)) {
        const struct column *c = &m->columns[i][outfit];
        char name[2 * TEXT_ROOM];
        name_her(cast, i, outfit, name);
        if (is_written) {
            say_lead_apart(m, &c->body, name, &apart);
            say_key_pose_apart(cast, m, &c->body, name, &apart);
        }
        say_patterns(m, c, name);
    }
    if (is_written && !apart) printf("  Lead and key pose are as the text says.\n");
    printf("\n");
}

void say_beside(const struct cast *cast, const struct flow_matrix *m, const struct cast *other, const struct flow_matrix *that, const char *what)
{
    printf("  Beside %s, frames %d to %d: here | there (difference). Differences are to be looked at; they are no faults.\n", what, that->move.frames.first, that->move.frames.last);
    say_row("Beats and legs a second", cast, m, other, that, NULL, 0);
    say_row("last to begin, after the lead", cast, m, other, that, tell_last, 0);
    say_row("tsume, how long and how fast", cast, m, other, that, tell_tsume_length, 0);
    say_row("settle", cast, m, other, that, tell_settle, 0);
    for (int part = 0; part < BODY_PARTS; part++) say_row(PART_WORDS[part], cast, m, other, that, tell_part, part);
    say_things(cast, m, other, that);
    printf("\n");
}
