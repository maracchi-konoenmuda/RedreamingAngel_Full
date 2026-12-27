/* flow.c: measures the moves of a section, or of the whole dance, and holds each against what the text says of it and against the move it is like.
 * In:     the section, by its number or name; the dance's text and the private files it names; perhaps the text of another version of the dance
 * Out:    the matrix of each move, and proposals where none are written. It ends with 0 whatever they say, see README.md
 * Test:   tests/7_flow/test_flow.c */
#include "into.h"
#include "matrix.h"
#include "memory.h"
#include "place.h"
#include "propose.h"
#include "say.h"
#include <windows.h>
#include <limits.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum ends { MEASURED = 0, NOT_ALL_MEASURED = 2, CANNOT = NO_MEMORY };    /* somebody or some move could not be measured; it could not begin */
enum { ALL_OF_THEM = -1, NO_SUCH = -2 };

struct asked { const wchar_t *section, *dance, *data, *against, *into; };
struct work {
    const struct asked *asked;
    struct cast cast, other;         /* other: only with asked->against */
    struct bytes out;
    bool all_seen;
};
static struct work work;

static int stop(const char *why)
{
    printf("%s\n", why);
    return CANNOT;
}

static bool take_words(int count, wchar_t **word, struct asked *asked)
{
    const struct { const wchar_t *word; const wchar_t **to; } OPTIONS[] = { { L"--dance", &asked->dance }, { L"--data", &asked->data }, { L"--against", &asked->against }, { L"--into", &asked->into } };
    for (int i = 1; i < count; i++) {
        int k = 0;
        while (k < _countof(OPTIONS) && wcscmp(word[i], OPTIONS[k].word)) k++;
        if (k < _countof(OPTIONS) && i + 1 < count) *OPTIONS[k].to = word[++i];
        else if (!asked->section && wcsncmp(word[i], L"--", 2)) asked->section = word[i];
        else { printf("It does not know what to do with \"%ls\".\n", word[i]); return false; }
    }
    return true;
}

static int section_called(const struct dance_text *text, const wchar_t *asked)
{
    char name[4 * TEXT_ROOM];
    if (!_wcsicmp(asked, L"all")) return ALL_OF_THEM;
    if (!WideCharToMultiByte(CP_UTF8, 0, asked, -1, name, sizeof name, NULL, NULL)) return NO_SUCH;
    int section = dance_text_section(text, name);
    return section < 0 ? NO_SUCH : section;
}
static int say_sections(const struct dance_text *text)
{
    printf("Say which section to measure, by its number or its name, or all of them:\nbuild\\flow.exe <section>|all [--dance <file>] [--data <folder>] [--against <another dance's text>] [--into <file>]\n");
    for (int i = 0; i < text->section_count; i++) printf("%4d  %s\n", i + 1, text->sections[i].name);
    return CANNOT;
}

static const struct dance_text *open_text(const wchar_t *path)
{
    char why[REASON_ROOM];
    const struct dance_text *text = dance_text_open(path, why);
    if (!text) printf("The dance's text file: %s (%ls)\n", why, path);
    return text;
}

/* ---- The moves of a section ---- */

static struct frames frames_of(const struct cast *cast, int section)    /* the dance may begin before the first one, and end after the last */
{
    const struct section *it = &cast->text->sections[section];
    struct frames f = { max(dance_text_first_frame(cast->text, it->first), cast->begins), dance_text_first_frame(cast->text, it->last + 1) - 1 };
    int ends = NO_FRAME;
    for (int i = 0; i < cast->text->dancer_count; i++) if (cast->dancers[i][OUTFIT_DEFAULT].is_there) ends = max(ends, cast->begins + (int)cast->dancers[i][OUTFIT_DEFAULT].dance.clip.frames - 1);
    if (!section) f.first = cast->begins;
    if (ends != NO_FRAME) f.last = section == cast->text->section_count - 1 ? ends : min(f.last, ends);
    return f;
}
/* A move belongs to the section in which its key pose lies. One on the section's first beat may come a little before that. */
static const double EARLY = 0.25;    /* beats */
static bool belongs(const struct cast *cast, const struct move_text *move, int section)
{
    double at = move->frames.last + EARLY * cast->beat;
    return (!section || at >= dance_text_first_frame(cast->text, cast->text->sections[section].first))
        && (section == cast->text->section_count - 1 || at < dance_text_first_frame(cast->text, cast->text->sections[section].last + 1));
}

static void see_all(const struct cast *cast, const struct flow_matrix *m)
{
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++)
        if (outfit == OUTFIT_DEFAULT || cast->text->dancers[i].outfit) work.all_seen &= m->columns[i][outfit].is_there;
}

/* The same move in the other version: by its name if that text has it, for it may lie elsewhere there; or else in the same frames. */
static void hold_against(const char *section, const struct flow_matrix *m)
{
    static struct flow_matrix that;
    int same = dance_move_called(work.other.text, m->move.name);
    matrix_take(&work.other, same < 0 ? &m->move : &work.other.text->moves[same], &that);
    see_all(&work.other, &that);
    say_beside(&work.cast, m, &work.other, &that, same < 0 ? "the same frames of the other dance" : "the same move of the other dance");
    into_put(&work.out, section, m->move.name, "against", &work.other, &that);
    matrix_free(&that);
}

static void hold_beside_like(const char *section, const struct flow_matrix *m)
{
    static struct flow_matrix that;
    char what[MOVE_ROOM + 32];
    matrix_take(&work.cast, &work.cast.text->moves[m->move.like], &that);
    see_all(&work.cast, &that);
    sprintf_s(what, sizeof what, "\"%s\", which it is like", that.move.name);
    say_beside(&work.cast, m, &work.cast, &that, what);
    into_put(&work.out, section, m->move.name, "like", &work.cast, &that);
    matrix_free(&that);
}

static void measure_move(const char *section, const struct move_text *move, bool is_written)
{
    static struct flow_matrix m;
    matrix_take(&work.cast, move, &m);
    see_all(&work.cast, &m);
    say_move(&work.cast, &m, is_written);
    into_put(&work.out, section, move->name, "", &work.cast, &m);
    if (move->like != NO_MOVE) hold_beside_like(section, &m);
    if (work.asked->against) hold_against(section, &m);
    matrix_free(&m);
}

static void measure_section(int section)
{
    static struct move_text proposed[MOST_MOVES];
    static struct flow_matrix hangs;
    const struct section *it = &work.cast.text->sections[section];
    struct frames frames = frames_of(&work.cast, section);
    int written = 0;
    printf("%s, bars %d to %d, frames %d to %d; a beat has %.2f frames\n\n", it->name, it->first, it->last, frames.first, frames.last, work.cast.beat);
    for (int i = 0; i < work.cast.text->move_count; i++) if (belongs(&work.cast, &work.cast.text->moves[i], section)) {
        measure_move(it->name, &work.cast.text->moves[i], true);
        written++;
    }
    if (!written) {
        int count = propose(&work.cast, frames, proposed);
        if (count) printf("No moves are written for this section. These are proposed, from where the bodies are slowest to where they are so again. What she does and what the key pose tells is open:\n\n");
        else printf("No moves are written for this section, and none can be proposed.\n\n");
        for (int i = 0; i < count; i++) say_as_line(&proposed[i]);
        if (count) printf("\n");
        for (int i = 0; i < count; i++) measure_move(it->name, &proposed[i], false);
    }
    if (frames.last <= frames.first) { work.all_seen = false; return; }
    matrix_take_hanging(&work.cast, frames, &hangs);
    say_hanging(&work.cast, &hangs);
    into_put(&work.out, it->name, "", "", &work.cast, &hangs);
    matrix_free(&hangs);
}

int wmain(int count, wchar_t **word)
{
    setlocale(LC_CTYPE, ".UTF8");
    struct asked asked = { 0 };
    wchar_t own_dance[MAX_PATH], own_data[MAX_PATH];
    char why[REASON_ROOM];
    if (!take_words(count, word, &asked)) return CANNOT;
    if (!asked.dance) { if (!place_of_dance(own_dance, why)) return stop(why); asked.dance = own_dance; }
    if (!asked.data) { if (!place_beside(L"data", own_data, why)) return stop(why); asked.data = own_data; }
    const struct dance_text *text = open_text(asked.dance), *other = text && asked.against ? open_text(asked.against) : NULL;
    if (!text || (asked.against && !other)) return CANNOT;
    int section = asked.section ? section_called(text, asked.section) : NO_SUCH;
    if (section == NO_SUCH) return say_sections(text);

    work.asked = &asked;
    work.all_seen = true;
    into_begin(&work.out);
    cast_open(&work.cast, text, asked.data);
    if (other) cast_open(&work.other, other, asked.data);
    for (int i = 0; i < text->section_count; i++) if (section == ALL_OF_THEM || section == i) measure_section(i);
    say_not_keyed(&work.cast);
    if (other) cast_close(&work.other);
    cast_close(&work.cast);
    bool kept = !asked.into || bytes_keep_text(&work.out, asked.into, why);
    bytes_free(&work.out);
    if (!kept) return stop(why);
    if (!work.all_seen) printf("Not all of it could be measured.\n");
    return work.all_seen ? MEASURED : NOT_ALL_MEASURED;
}
