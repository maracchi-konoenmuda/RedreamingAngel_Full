/* into.c: writes the matrices for other programs: one value a line, with a name for all that it belongs to.
 * In:     matrices, and the text they were taken by
 * Out:    a file with tabs between the columns; README.md says what each holds
 * Test:   tests/7_flow/test_flow.c */
#include "into.h"
#include "memory.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static const char HEAD[] = "section\tmove\tbeside\tfirst\tlast\tdancer\toutfit\tpart\tmeasure\tvalue\n";
static const char NONE[] = "none";                    /* there is no such value: the part hardly moves, there is no moving hold, and so on */
enum { LINE_ROOM = 4 * MOVE_ROOM };

struct place { struct bytes *b; const char *section, *move, *beside; struct frames frames; const char *dancer, *outfit, *part; };

static void put_words(const struct place *p, const char *measure, const char *value)
{
    char line[LINE_ROOM];
    int length = _snprintf_s(line, sizeof line, _TRUNCATE, "%s\t%s\t%s\t%d\t%d\t%s\t%s\t%s\t%s\t%s\n", p->section, p->move, p->beside, p->frames.first, p->frames.last, p->dancer, p->outfit, p->part, measure, value);
    if (length < 0 || !bytes_put(p->b, line, length)) stop_for_memory();    /* a line has room for all that a text can say */
}
static void put_value(const struct place *p, const char *measure, bool is_there, const char *form, double value)
{
    char word[64];
    sprintf_s(word, sizeof word, form, value);
    put_words(p, measure, is_there ? word : NONE);
}
static void put_frame(const struct place *p, const char *measure, int frame) { put_value(p, measure, frame != NO_FRAME, "%.0f", frame); }

static void put_text(struct place p, const struct move_text *m)
{
    p.dancer = "text"; p.outfit = ""; p.part = "move";
    put_words(&p, "lead", PART_WORDS[m->lead]);
    put_frame(&p, "key pose, frame", m->frames.last);
    put_frame(&p, "moving hold until, frame", m->held);
    put_words(&p, "what she does", *m->name ? m->name : NONE);
    put_words(&p, "key pose tells", *m->tells ? m->tells : NONE);
    put_words(&p, "like", *m->like_what ? m->like_what : NONE);
}

static const char *side_of(int part, int side) { return part < PART_ARMS ? NONE : side == LEFT ? "left" : "right"; }

static void put_way(const struct place *p, const char *what, const char *how_much, const struct way_off *way)
{
    char measure[64];
    bool is_there = way->frame != NO_FRAME;
    sprintf_s(measure, sizeof measure, "%s, part", what);
    put_words(p, measure, is_there ? PART_WORDS[way->part] : NONE);
    sprintf_s(measure, sizeof measure, "%s, side", what);
    put_words(p, measure, is_there ? side_of(way->part, way->side) : NONE);
    sprintf_s(measure, sizeof measure, "%s, frame", what);
    put_frame(p, measure, way->frame);
    sprintf_s(measure, sizeof measure, "%s, %s", what, how_much);
    put_value(p, measure, is_there, "%.3f", way->much);
}

static void put_body(struct place p, const struct column *c, double beat)
{
    static const char *const FOOT[SIDES] = { "left foot planted", "right foot planted" }, *const PLANTED[] = { "never", "all through", "from %d", "until %d" };
    const struct phases *b = &c->body;
    bool moves = b->lead_at != NO_FRAME;
    int settle = settle_of(b);
    p.part = "move";
    put_words(&p, "lead", moves ? PART_WORDS[b->lead] : NONE);
    put_frame(&p, "lead begins, frame", b->lead_at);
    put_words(&p, "last to begin", moves ? PART_WORDS[b->last] : NONE);
    put_words(&p, "last to begin, side", moves ? side_of(b->last, b->last_side) : NONE);
    put_value(&p, "last to begin, frames after lead", moves, "%.0f", b->last_at - b->lead_at);
    put_way(&p, "wind-back", "share of its way", &b->wind_back);
    put_value(&p, "tame, frames", b->tame > 0, "%.0f", b->tame);
    put_frame(&p, "tsume from, frame", b->tsume.first);
    put_frame(&p, "tsume until, frame", b->tsume.last);
    put_words(&p, "tsume is clear", b->is_tsume_clear ? "yes" : "no");
    put_value(&p, "fastest, legs a second", moves, "%.3f", b->fast);
    put_way(&p, "breakdown", "legs from the straight way", &b->breakdown);
    put_value(&p, "settle, frames", settle != NO_FRAME, "%.0f", settle);
    put_frame(&p, "key pose, frame", b->key_pose);
    put_frame(&p, "moving hold from, frame", b->quiet.first);
    put_frame(&p, "moving hold until, frame", b->quiet.last);
    for (int side = 0; side < SIDES; side++) {
        char word[32];
        sprintf_s(word, sizeof word, PLANTED[b->feet[side].is], b->feet[side].frame);
        put_words(&p, FOOT[side], word);
    }
    put_words(&p, "looks like", b->is_cardboard ? "Cardboard" : b->is_dominoes ? "Dominoes" : c->is_statue ? "Statue" : NONE);
    for (int part = 0; part < BODY_PARTS; part++) {
        const struct cell *cell = &b->parts[part];
        bool goes = cell->begins != NO_FRAME;
        p.part = PART_WORDS[part];
        put_value(&p, "after lead, frames", goes, "%.0f", cell->begins - b->lead_at);
        put_value(&p, "after lead, beats", goes, "%.3f", (cell->begins - b->lead_at) / beat);
        put_words(&p, "begins with the lead", cell->leads ? "yes" : "no");
        put_value(&p, "fastest, legs a second", goes, "%.3f", cell->fast);
        if (part >= PART_ARMS) put_words(&p, "side", goes ? side_of(part, cell->side) : NONE);
    }
}

static void put_hanging(struct place p, const struct column *c, double beat)
{
    for (int i = 0; i < c->hang_count; i++) {
        const struct hang_cell *h = &c->hangs[i];
        if (!h->name) continue;
        p.part = h->name;
        put_value(&p, "late, frames", h->is_late_known, "%.0f", h->late);
        put_value(&p, "late, beats", h->is_late_known, "%.3f", h->late / beat);
        put_value(&p, "from hanging, degrees, mean", true, "%.1f", h->mean);
        put_value(&p, "from hanging, degrees, most", true, "%.1f", h->most);
        put_value(&p, "at rest after tsume, frames", h->rests == RESTS, "%.0f", h->rest);
        put_value(&p, "at rest after tsume, beats", h->rests == RESTS, "%.3f", h->rest / beat);
    }
}

void into_begin(struct bytes *b)
{
    *b = (struct bytes){ 0 };
    if (!bytes_put(b, HEAD, sizeof HEAD - 1)) stop_for_memory();
}

void into_put(struct bytes *b, const char *section, const char *move, const char *beside, const struct cast *cast, const struct flow_matrix *m)
{
    struct place p = { b, section, move, beside, m->move.frames };
    if (*m->move.name) put_text(p, &m->move);
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct column *c = &m->columns[i][outfit];
        p.dancer = cast->text->dancers[i].name;
        p.outfit = outfit == OUTFIT_MOONLIT ? "Moonlit" : "default";
        if (!c->is_there) continue;
        if (*m->move.name) put_body(p, c, cast->beat);
        put_hanging(p, c, cast->beat);
    }
}
