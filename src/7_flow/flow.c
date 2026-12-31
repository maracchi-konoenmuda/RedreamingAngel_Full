/* flow.c: measures the moves of a section, or of the whole dance, and holds each against what the text says of it and against the move it is like.
 * In:     the section, by its number or name; the dance's text and the private files it names; perhaps the text of another version of the dance
 * Out:    all moves as one matrix, or all of one move, and proposals where none are written. It ends with 0 whatever they say, see README.md
 * Test:   tests/7_flow/test_flow.c */
#include "into.h"
#include "matrix.h"
#include "memory.h"
#include "overview.h"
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

struct asked { const wchar_t *section, *dance, *data, *against, *into, *move; bool is_whole; };    /* move: the only one to be shown, and all of it; is_whole: all of every one */
struct work {
    const struct asked *asked;
    struct cast cast, other;         /* other: only with asked->against */
    struct bytes out;
    bool all_seen, is_found;         /* everybody and every frame could be measured; the move that was asked for is there */
};
static struct work work;

static int stop(const char *why)
{
    printf("%s\n", why);
    return CANNOT;
}

static bool take_words(int count, wchar_t **word, struct asked *asked)
{
    const struct { const wchar_t *word; const wchar_t **to; } OPTIONS[] = { { L"--dance", &asked->dance }, { L"--data", &asked->data }, { L"--against", &asked->against }, { L"--into", &asked->into }, { L"--move", &asked->move } };
    for (int i = 1; i < count; i++) {
        int k = 0;
        while (k < _countof(OPTIONS) && wcscmp(word[i], OPTIONS[k].word)) k++;
        if (!wcscmp(word[i], L"--whole")) asked->is_whole = true;
        else if (k < _countof(OPTIONS) && i + 1 < count) *OPTIONS[k].to = word[++i];
        else if (!asked->section && wcsncmp(word[i], L"--", 2)) asked->section = word[i];
        else { printf("It does not know what to do with \"%ls\".\n", word[i]); return false; }
    }
    asked->is_whole &= !asked->move;    /* one move is asked for, and gets shown whole anyway */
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
    printf("Say which section to measure, by its number or its name, or all of them:\nbuild\\tools\\flow.exe <section>|all [--move \"<what she does>\"|--whole] [--dance <file>] [--data <folder>] [--against <another dance's text>] [--into <file>]\n");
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
static bool is_named_there(const struct flow_matrix *m) { return dance_move_called(work.other.text, m->move.name) >= 0; }
static void measure_move(const char *section, const struct move_text *move, struct overview_row *row)
{
    matrix_take(&work.cast, move, &row->move);
    see_all(&work.cast, &row->move);
    into_put(&work.out, section, move->name, "", &work.cast, &row->move);
    row->has_like = move->like != NO_MOVE;
    row->has_against = work.asked->against != NULL;
    if (row->has_like) {
        matrix_take(&work.cast, &work.cast.text->moves[move->like], &row->like);
        see_all(&work.cast, &row->like);
        into_put(&work.out, section, move->name, "like", &work.cast, &row->like);
    }
    if (row->has_against) {
        matrix_take(&work.other, is_named_there(&row->move) ? &work.other.text->moves[dance_move_called(work.other.text, move->name)] : move, &row->against);
        see_all(&work.other, &row->against);
        into_put(&work.out, section, move->name, "against", &work.other, &row->against);
    }
}

static void say_whole(const struct overview_row *row, bool is_written)
{
    char what[MOVE_ROOM + 32];
    say_move(&work.cast, &row->move, is_written);
    sprintf_s(what, sizeof what, "\"%s\", which it is like", row->like.move.name);
    if (row->has_like) say_beside(&work.cast, &row->move, &work.cast, &row->like, what);
    if (row->has_against) say_beside(&work.cast, &row->move, &work.other, &row->against, is_named_there(&row->move) ? "the same move of the other dance" : "the same frames of the other dance");
}

static bool is_asked(const struct move_text *move)    /* by what she does, or by its frames, as several may still be open */
{
    char name[MOVE_ROOM], frames[32];
    if (!work.asked->move || !WideCharToMultiByte(CP_UTF8, 0, work.asked->move, -1, name, sizeof name, NULL, NULL)) return false;
    sprintf_s(frames, sizeof frames, "%d-%d", move->frames.first, move->frames.last);
    return !_stricmp(name, move->name) || !strcmp(name, frames);
}

/* What is written for the section, or else proposed. Gives back how many. */
static int moves_of(int section, struct frames frames, struct move_text *moves, bool *is_written)
{
    int count = 0;
    for (int i = 0; i < work.cast.text->move_count; i++) if (belongs(&work.cast, &work.cast.text->moves[i], section)) moves[count++] = work.cast.text->moves[i];
    *is_written = count > 0;
    return count ? count : propose(&work.cast, frames, moves);
}
static void say_proposed(const struct move_text *moves, int count)
{
    if (count) printf("No moves are written for this section. These are proposed, from where the bodies are slowest to where they are so again.\nWhat she does and what the key pose tells is open:\n\n");
    else printf("No moves are written for this section, and none can be proposed.\n\n");
    for (int i = 0; i < count; i++) say_as_line(&moves[i]);
    if (count) printf("\n");
}

/* All is measured, and written for other programs, whatever is to be shown of it. False if there is no memory for it. */
static bool measure_section(int section)
{
    static struct move_text moves[MOST_MOVES];
    static struct flow_matrix hangs, hangs_there;
    const struct section *it = &work.cast.text->sections[section];
    struct frames frames = frames_of(&work.cast, section);
    bool is_written, has_frames = frames.last > frames.first, is_all = !work.asked->move;
    int count = moves_of(section, frames, moves, &is_written);
    struct overview_row *rows = calloc((size_t)count + 1, sizeof *rows);
    if (!rows) return false;
    for (int i = 0; i < count; i++) measure_move(it->name, &moves[i], &rows[i]);
    if (has_frames) {
        matrix_take_hanging(&work.cast, frames, &hangs);
        into_put(&work.out, it->name, "", "", &work.cast, &hangs);
        if (work.asked->against) matrix_take_hanging(&work.other, frames, &hangs_there);
    } else work.all_seen = false;

    if (is_all) printf("%s, bars %d to %d, frames %d to %d; a beat has %.2f frames\n\n", it->name, it->first, it->last, frames.first, frames.last, work.cast.beat);
    if (is_all && !has_frames) printf("%s: the dance is over before it begins.\n\n", it->name);
    if (is_all && !is_written) say_proposed(moves, count);
    for (int i = 0; i < count; i++) if (work.asked->is_whole || is_asked(&moves[i])) { say_whole(&rows[i], is_written); work.is_found = true; }
    if (is_all && work.asked->is_whole && has_frames) say_hanging(&work.cast, &hangs);
    else if (is_all) say_overview(&work.cast, rows, count, has_frames ? &hangs : NULL, work.asked->against ? &work.other : NULL, work.asked->against && has_frames ? &hangs_there : NULL, is_written);

    for (int i = 0; i < count; i++) { matrix_free(&rows[i].move); matrix_free(&rows[i].like); matrix_free(&rows[i].against); }
    if (has_frames) { matrix_free(&hangs); if (work.asked->against) matrix_free(&hangs_there); }
    free(rows);
    return true;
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
    for (int i = 0; i < text->section_count; i++) if ((section == ALL_OF_THEM || section == i) && !measure_section(i)) return stop("There is no memory for it.");
    if (!asked.move) say_not_keyed(&work.cast, asked.is_whole);
    if (other) cast_close(&work.other);
    cast_close(&work.cast);
    bool kept = !asked.into || bytes_keep_text(&work.out, asked.into, why);
    bytes_free(&work.out);
    if (!kept) return stop(why);
    if (asked.move && !work.is_found) { printf("No move there is called \"%ls\", nor has these frames. Without --move all of them are listed.\n", asked.move); return CANNOT; }
    if (!work.all_seen) printf("Not all of it could be measured.\n");
    return work.all_seen ? MEASURED : NOT_ALL_MEASURED;
}
