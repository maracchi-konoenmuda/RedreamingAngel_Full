/* overview.c: tells all moves of a section as one matrix on a screen or two: a row for each move, a column for each word.
 * In:     the matrices of the moves, and of what hangs over the whole section
 * Out:    the matrix, what the key poses tell, how all that hangs swings, and what there is to look at, on the console
 * Test:   tests/7_flow/test_flow.c */
#include "overview.h"
#include "alike.h"
#include "apart.h"
#include "differs.h"
#include "swing_table.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CELL_ROOM = 32, WHAT_WIDE = 47, HALF_WIDE = SCREEN_WIDE / 2 - 1 };    /* letters */
enum { MOST_COLUMNS = MOST_DANCERS * OUTFITS };

/* ---- One word of one dancer ---- */

struct seen { struct frames at; char word[CELL_ROOM]; int when; };    /* at: what is held against the others; when: a frame that is told with the word, or NO_FRAME */
typedef struct seen see(const struct phases *p);

static struct seen nothing_seen(void) { return (struct seen){ .at = { NO_FRAME, NO_FRAME }, .word = "-", .when = NO_FRAME }; }
static struct seen see_last(const struct phases *p)
{
    struct seen s = nothing_seen();
    if (p->lead_at == NO_FRAME) return s;
    s.at.first = s.at.last = p->last_at - p->lead_at;
    sprintf_s(s.word, CELL_ROOM, "%s%s %+d", PART_WORDS[p->last], side_of(p->last, p->last_side), s.at.first);
    return s;
}
static struct seen see_wind_back(const struct phases *p)
{
    const struct way_off *w = &p->wind_back;
    struct seen s = nothing_seen();
    if (w->frame == NO_FRAME) return s;
    s.at.first = s.at.last = s.when = w->frame;
    sprintf_s(s.word, CELL_ROOM, "%s%s %.0f%%", PART_WORDS[w->part], side_of(w->part, w->side), 100 * w->much);
    return s;
}
static struct seen see_tame(const struct phases *p)
{
    struct seen s = nothing_seen();
    if (!p->tame) return s;
    s.at.first = s.at.last = p->tame;
    sprintf_s(s.word, CELL_ROOM, "%d", p->tame);
    return s;
}
static struct seen see_tsume(const struct phases *p)    /* one that is not clear takes up the whole move, and is held against the others as that */
{
    struct seen s = nothing_seen();
    if (p->tsume.first == NO_FRAME) return s;
    s.at = p->tsume;
    if (p->is_tsume_clear) sprintf_s(s.word, CELL_ROOM, "%d-%d", p->tsume.first, p->tsume.last);
    else strcpy_s(s.word, CELL_ROOM, "none clear");
    return s;
}
static struct seen see_breakdown(const struct phases *p)
{
    const struct way_off *b = &p->breakdown;
    struct seen s = nothing_seen();
    if (b->frame == NO_FRAME) return s;
    s.at.first = s.at.last = s.when = b->frame;
    sprintf_s(s.word, CELL_ROOM, "%s%s %.2f", PART_WORDS[b->part], side_of(b->part, b->side), b->much);
    return s;
}
static struct seen see_settle(const struct phases *p)
{
    struct seen s = nothing_seen();
    int settle = settle_of(p);
    if (settle == NO_FRAME) return s;
    s.at.first = s.at.last = settle;
    sprintf_s(s.word, CELL_ROOM, "%d", settle);
    return s;
}
static struct seen see_hold(const struct phases *p)
{
    struct seen s = nothing_seen();
    if (p->quiet.first == NO_FRAME) return s;
    s.at = p->quiet;
    sprintf_s(s.word, CELL_ROOM, "%d-%d", p->quiet.first, p->quiet.last);
    return s;
}

static const struct { const char *head; int wide; see *see; } WORDS[] = {
    { "last to begin", 15, see_last }, { "wind-back", 13, see_wind_back }, { "tame", 6, see_tame }, { "tsume", 13, see_tsume }, { "breakdown", 14, see_breakdown }, { "settle", 8, see_settle }, { "moving hold", 12, see_hold },
};

/* ---- The three together ---- */

struct together { int count, best; struct seen seen[MOST_COLUMNS]; char names[MOST_COLUMNS][HER_NAME_ROOM]; bool is_apart[MOST_COLUMNS], any_apart; };

static bool agree(const struct seen *a, const struct seen *b) { return are_near(a->at.first, b->at.first) && are_near(a->at.last, b->at.last); }

/* The word that most of them agree with, and that most of those say in just that way, stands for all. */
static void see_together(const struct cast *cast, const struct flow_matrix *m, see *see, struct together *t)
{
    int most = -1;
    *t = (struct together){ 0 };
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) if (is_told(cast, m, i, outfit)) {
        struct seen s = see(&m->columns[i][outfit].body);
        const struct column *defaults = &m->columns[i][OUTFIT_DEFAULT];
        if (outfit != OUTFIT_DEFAULT && defaults->is_there) {
            struct seen usual = see(&defaults->body);
            if (agree(&s, &usual)) continue;
        }
        name_her(cast, i, outfit, t->names[t->count]);
        t->seen[t->count++] = s;
    }
    for (int i = 0; i < t->count; i++) {
        int near_it = 0, same = 0;
        for (int k = 0; k < t->count; k++) { near_it += agree(&t->seen[i], &t->seen[k]); same += !strcmp(t->seen[i].word, t->seen[k].word); }
        if (near_it * MOST_COLUMNS + same > most) { most = near_it * MOST_COLUMNS + same; t->best = i; }
    }
    for (int i = 0; i < t->count; i++) t->any_apart |= t->is_apart[i] = !agree(&t->seen[t->best], &t->seen[i]);
}

/* ---- The matrix ---- */

static void put_cell(const char *word, const char *mark, int wide)
{
    int letters = 0;
    for (const char *c = word; *c; c++) letters += (*c & 0xC0) != 0x80;    /* in UTF-8 a letter may take several bytes */
    printf("%s%s%*s", word, mark, max(wide - letters - (int)strlen(mark), 1), "");
}
static void put_frames(struct frames f)
{
    char word[CELL_ROOM];
    sprintf_s(word, sizeof word, "%d-%d", f.first, f.last);
    put_cell(word, "", FRAMES_WIDE);
}
static void put_what(const char *name)    /* cut between two words if it is too long */
{
    char word[MOVE_ROOM + 4];
    strcpy_s(word, sizeof word, name);
    if (strlen(word) > WHAT_WIDE - 2) {
        int end = WHAT_WIDE - 2 - 3;
        while (end > 0 && word[end] != ' ') end--;
        if (!end) for (end = WHAT_WIDE - 2 - 3; end > 0 && (word[end] & 0xC0) == 0x80;) end--;
        while (end > 0 && (word[end - 1] == ',' || word[end - 1] == ' ')) end--;
        strcpy_s(word + end, sizeof word - end, "...");
    }
    put_cell(word, "", WHAT_WIDE);
}

static void say_row(const struct cast *cast, const struct flow_matrix *m, bool is_written)
{
    static struct together t;
    const struct move_text *move = &m->move;
    char at[CELL_ROOM];
    double beats = (move->frames.last / (double)FRAMES_A_SECOND - cast->text->first_bar) * cast->text->tempo / 60;    /* the key pose, from bar 1 on */
    int tenths = (int)floor(beats * 10 + 0.5), a_bar = 10 * cast->text->beats, bar = (int)floor((double)tenths / a_bar), apart = 0;
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) if (is_told(cast, m, i, outfit)) apart |= what_is_apart(cast, move, &m->columns[i][outfit]);
    if (!is_written) apart = 0;
    put_frames(move->frames);
    sprintf_s(at, sizeof at, "%d:%.1f", bar + 1, (tenths - bar * a_bar) / 10.0 + 1);
    put_cell(at, apart & KEY_POSE_APART ? "*" : "", 10);
    put_what(move->name);
    put_cell(PART_WORDS[move->lead], apart & LEAD_APART ? "*" : "", 7);
    for (int k = 0; k < _countof(WORDS); k++) {
        char mark[3] = "";
        see_together(cast, m, WORDS[k].see, &t);
        if (t.any_apart) strcat_s(mark, sizeof mark, "~");
        if (WORDS[k].see == see_hold && apart & HOLD_APART) strcat_s(mark, sizeof mark, "*");
        put_cell(t.count ? t.seen[t.best].word : "?", mark, WORDS[k].wide);
    }
    printf("\n");
}

static void say_matrix(const struct cast *cast, const struct overview_row *rows, int count, bool is_written)
{
    put_cell("frames", "", FRAMES_WIDE); put_cell("key pose", "", 10); put_cell("what she does", "", WHAT_WIDE); put_cell("lead", "", 7);
    for (int k = 0; k < _countof(WORDS); k++) put_cell(WORDS[k].head, "", WORDS[k].wide);
    printf("\n");
    for (int i = 0; i < count; i++) say_row(cast, &rows[i].move, is_written);
    printf("Key pose: bar:beat. Last to begin: frames after the lead. Tame, settle: frames. Wind-back: share of its way. Breakdown: legs from the straight way.\n");
    printf("%s~: not all of them. --move \"<what she does>\", or its frames, tells all of one move, --whole of all.\n\n", is_written ? "*: measured otherwise than the text says. " : "");
}

/* ---- What stands below it ---- */

static bool is_open(const char *said) { return !*said || !strcmp(said, LEFT_OPEN); }

static void say_what_they_tell(const struct overview_row *rows, int count)
{
    int told[MOST_MOVES], number = 0, no_name = 0, no_tells = 0;
    bool fits = true;
    for (int i = 0; i < count; i++) {
        const struct move_text *move = &rows[i].move.move;
        no_name += is_open(move->name), no_tells += is_open(move->tells);
        if (is_open(move->tells)) continue;
        told[number++] = i;
        fits &= FRAMES_WIDE + strlen(move->tells) < HALF_WIDE;
    }
    int lines = fits ? (number + 1) / 2 : number;    /* one half beside the other, each read downwards */
    if (number) printf("What the key poses tell\n");
    for (int i = 0; i < lines; i++) for (int k = i; k < number; k += lines) {
        bool is_last = k + lines >= number;
        put_frames(rows[told[k]].move.move.frames);
        printf("%-*s%s", is_last ? 0 : HALF_WIDE - FRAMES_WIDE, rows[told[k]].move.move.tells, is_last ? "\n" : "");
    }
    if (no_name || no_tells) printf("Not filled in yet: what she does in %d moves, what the key pose tells in %d\n", no_name, no_tells);
    if (number || no_name || no_tells) printf("\n");
}

static void say_who_differs(const struct cast *cast, const struct overview_row *rows, int count)
{
    static struct together t;
    bool titled = false;
    for (int i = 0; i < count; i++) {
        struct wrapped line = { 0 };
        for (int k = 0; k < _countof(WORDS); k++) {
            see_together(cast, &rows[i].move, WORDS[k].see, &t);
            bool named = false;
            for (int who = 0; who < t.count; who++) if (t.is_apart[who]) {
                char word[HER_NAME_ROOM + 2 * CELL_ROOM], when[CELL_ROOM] = "";
                const struct seen *s = &t.seen[who];
                if (s->when != NO_FRAME) sprintf_s(when, sizeof when, " at %d", s->when);
                sprintf_s(word, sizeof word, "%s%s%s %s%s", named ? "" : WORDS[k].head, named ? "" : ": ", t.names[who], strcmp(s->word, "-") ? s->word : "none", when);
                if (!titled) { printf("~ Not all of them: more than %d frames from the word in the matrix\n", FEW_FRAMES); titled = true; }
                if (!line.at) wrap_begin(&line, rows[i].move.move.frames, "");
                wrap_word(&line, word);
                named = true;
            }
        }
        if (line.at) printf("\n");
    }
    if (titled) printf("\n");
}

typedef int say_some(const struct cast *cast, const struct flow_matrix *matrix, const char *before);
static void say_list(const struct cast *cast, const struct overview_row *rows, int count, const char *head, say_some *say)
{
    int lines = 0;
    for (int i = 0; i < count; i++) lines += say(cast, &rows[i].move, NULL);
    if (!lines) { printf("%s: nothing\n", head); return; }
    printf("%s\n", head);
    for (int i = 0; i < count; i++) {
        char before[CELL_ROOM], frames[CELL_ROOM];
        sprintf_s(frames, sizeof frames, "%d-%d", rows[i].move.move.frames.first, rows[i].move.move.frames.last);
        sprintf_s(before, sizeof before, "%-*s", FRAMES_WIDE, frames);
        say(cast, &rows[i].move, before);
    }
}

static void say_not_measured(const struct cast *cast, const struct overview_row *rows, int count)    /* somebody whose dance is there, but not these frames of it */
{
    for (int i = 0; i < count; i++) for (int who = 0; who < cast->text->dancer_count; who++) {
        const struct column *c = &rows[i].move.columns[who][OUTFIT_DEFAULT];
        if (!c->is_there && cast->dancers[who][OUTFIT_DEFAULT].is_there) printf("%d-%d was not measured of %s: %s\n", rows[i].move.move.frames.first, rows[i].move.move.frames.last, cast->text->dancers[who].name, c->why);
    }
}

void say_overview(const struct cast *cast, const struct overview_row *rows, int count, const struct flow_matrix *hanging, const struct cast *other, const struct flow_matrix *hanging_there, bool is_written)
{
    if (count) {
        say_matrix(cast, rows, count, is_written);
        say_who_differs(cast, rows, count);
        say_what_they_tell(rows, count);
    }
    if (hanging) say_swing(cast, rows, count, hanging);
    if (count) {
        if (is_written) say_list(cast, rows, count, "* What text and measurement disagree about", say_apart);
        say_list(cast, rows, count, "Patterns to look at", say_patterns);
        say_beside_others(cast, rows, count, other, hanging, hanging_there);
        say_not_measured(cast, rows, count);
        printf("\n");
    }
}
