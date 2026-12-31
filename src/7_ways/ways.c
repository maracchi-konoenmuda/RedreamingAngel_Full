/* ways.c: measures the ways that single joints go in a section or in some frames: whether they are straight, and whether they are evenly spaced or have a tame and a tsume.
 * In:     the section, by its number or name, or the frames; the dance's text and the private files it names
 * Out:    a table of all joints of all dancers, or every way, also as a file. It ends with 0 whatever they say, see README.md
 * Test:   tests/7_ways/test_ways.c */
#include "tell.h"
#include "memory.h"
#include "place.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum ends { MEASURED = 0, NOT_ALL_MEASURED = 2, CANNOT = NO_MEMORY };    /* as flow.exe: somebody or some frames could not be measured; it could not begin */
enum { NO_SUCH = -1, AROUND = 2 * FRAMES_A_SECOND };                     /* frames that are looked at before and after, so that a way or a tame which began earlier is whole */

struct asked { const wchar_t *section, *frames, *dance, *data, *into; bool all; };

static int stop(const char *why)
{
    printf("%s\n", why);
    return CANNOT;
}

static bool take_words(int count, wchar_t **word, struct asked *asked)
{
    const struct { const wchar_t *word; const wchar_t **to; } OPTIONS[] = { { L"--frames", &asked->frames }, { L"--dance", &asked->dance }, { L"--data", &asked->data }, { L"--into", &asked->into } };
    for (int i = 1; i < count; i++) {
        int k = 0;
        while (k < _countof(OPTIONS) && wcscmp(word[i], OPTIONS[k].word)) k++;
        if (!wcscmp(word[i], L"--all")) asked->all = true;
        else if (k < _countof(OPTIONS) && i + 1 < count) *OPTIONS[k].to = word[++i];
        else if (!asked->section && wcsncmp(word[i], L"--", 2)) asked->section = word[i];
        else { printf("It does not know what to do with \"%ls\".\n", word[i]); return false; }
    }
    return true;
}

static int section_called(const struct dance_text *text, const wchar_t *asked)
{
    char name[4 * TEXT_ROOM];
    return WideCharToMultiByte(CP_UTF8, 0, asked, -1, name, sizeof name, NULL, NULL) ? dance_text_section(text, name) : NO_SUCH;
}
static int say_sections(const struct dance_text *text)
{
    printf("Say which section to measure, by its number or its name, or which frames:\nbuild\\tools\\ways.exe <section>|--frames <first>-<last> [--dance <file .made>] [--data <folder>] [--all] [--into <file>]\n");
    for (int i = 0; i < text->section_count; i++) printf("%4d  %s\n", i + 1, text->sections[i].name);
    return CANNOT;
}

/* As in flow.exe: the dance may begin before its first section, and end after its last one. */
static struct frames frames_of(const struct dance_text *text, int section)
{
    const struct section *it = &text->sections[section];
    return (struct frames){ section ? dance_text_first_frame(text, it->first) : 0, section == text->section_count - 1 ? INT_MAX - AROUND : dance_text_first_frame(text, it->last + 1) - 1 };
}

/* False if she cannot be measured, or not in all of the frames, and why. */
static bool measure_dancer(const struct dance_text *text, const wchar_t *data, int dancer, struct frames asked, bool needs_all, struct joint_ways *ways, char *why)
{
    static struct dancer her;
    struct goes goes;
    const int begins = dance_text_frame(text->begins);
    const double beat = 60.0 * FRAMES_A_SECOND / text->tempo;
    her = (struct dancer){ 0 };
    dancer_open(data, text->dancers[dancer].file, text->dancers[dancer].dance, NULL, &her);
    if (!her.is_there) return refuse(why, "%s", her.why);
    const int ends = begins + (int)her.dance.clip.frames - 1;
    const bool taken = goes_take(&her, begins, (struct frames){ asked.first - AROUND, asked.last + AROUND }, &goes, why);
    if (taken) joint_ways_add(ways, dancer, &goes, asked, beat);
    if (taken) goes_free(&goes);
    dancer_close(&her);
    if (taken && (asked.first > ends || asked.last < begins || (needs_all && (asked.first < begins || asked.last > ends)))) return refuse(why, "her dance goes from frame %d to %d, and does not have all of these.", begins, ends);
    return taken;
}

int wmain(int count, wchar_t **word)
{
    setlocale(LC_CTYPE, ".UTF8");
    struct asked asked = { 0 };
    wchar_t own_dance[MAX_PATH], own_data[MAX_PATH], behind;
    char why[REASON_ROOM];
    struct frames frames;
    if (!take_words(count, word, &asked)) return CANNOT;
    if (!asked.dance) { if (!place_of_dance(own_dance, why)) return stop(why); asked.dance = own_dance; }
    if (!asked.data) { if (!place_beside(L"data", own_data, why)) return stop(why); asked.data = own_data; }
    const struct dance_text *text = dance_text_open(asked.dance, why);
    if (!text) { printf("The dance's text file: %s (%ls)\n", why, asked.dance); return CANNOT; }
    if (!asked.section == !asked.frames) return say_sections(text);
    if (asked.frames) {
        if (swscanf_s(asked.frames, L"%d-%d%c", &frames.first, &frames.last, &behind, 1) != 2 || frames.first < 0 || frames.last <= frames.first || frames.last >= INT_MAX - AROUND) return stop("--frames needs the first and the last frame, as in: --frames 5176-5700");
    } else {
        const int section = section_called(text, asked.section);
        if (section == NO_SUCH) return say_sections(text);
        frames = frames_of(text, section);
        printf("%s, ", text->sections[section].name);
    }

    struct joint_ways ways = { 0 };
    bool all_seen = true;
    if (asked.section && frames.last > INT_MAX / 2) printf("from frame %d on\n\n", frames.first); else printf("frames %d to %d\n\n", frames.first, frames.last);
    for (int i = 0; i < text->dancer_count; i++) if (!measure_dancer(text, asked.data, i, frames, asked.frames != NULL, &ways, why)) { printf("%s: %s\n", text->dancers[i].name, why); all_seen = false; }
    if (asked.all) tell_all(text, &ways); else tell_table(text, &ways);
    struct bytes out = { 0 };
    put_all(&out, text, &ways);
    const bool kept = !asked.into || bytes_keep_text(&out, asked.into, why);
    bytes_free(&out);
    free(ways.all);
    if (!kept) return stop(why);
    if (!all_seen) printf("Not all of it could be measured.\n");
    return all_seen ? MEASURED : NOT_ALL_MEASURED;
}
