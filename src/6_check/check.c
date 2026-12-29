/* check.c: looks over a section of the dance, or all of it, and lists its faults with moment and dancer.
 * In:     the section, by its number or name; the dance's text and the private files it names
 * Out:    the faults, and what could not be looked at; ends with 0 only if everything was looked at and nothing is wrong, see README.md
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "memory.h"
#include "moments.h"
#include "place.h"
#include "said_words.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(CANNOT == NO_MEMORY, "one number for whatever keeps it from ending");

static struct scene scene;
enum { ALL_OF_THEM = -1, NO_SUCH = -2 };

static int stop(const char *why)
{
    printf("%s\n", why);
    return CANNOT;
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
    printf("Say which section to look over, by its number or its name, or all of them: build\\check.exe <section>|all [--at <frame or time>,...] [--pictures <folder>] [--dance <file>] [--data <folder>]\n");
    for (int i = 0; i < text->section_count; i++) printf("%4d  %s\n", i + 1, text->sections[i].name);
    return CANNOT;
}

/* What was found in one is worse than that something could not be looked at in another. */
static enum verdict worse(enum verdict a, enum verdict b) { return a == CANNOT || b == CANNOT ? CANNOT : a == FAULTS || b == FAULTS ? FAULTS : max(a, b); }

static enum verdict look_over(int section, const struct moments *moments, bool with_table, const wchar_t *pictures)
{
    const struct section *it = &scene.text->sections[section];
    enum verdict verdict = ALL_WELL;
    scene_choose(&scene, section);
    printf("%s, bars %d to %d, ", it->name, it->first, it->last);
    say_moment(scene.section, scene.text, true);
    printf("\n");
    for (int i = 0; i < CHECK_COUNT; i++) {
        struct found found;
        if (CHECKS[i].is_for && !CHECKS[i].is_for(scene.text)) continue;
        found_begin(&found, CHECKS[i].limit, scene.section);
        CHECKS[i].look(&scene, &found);
        verdict = worse(verdict, found_say(&found, scene.text));
        found_end(&found);
    }
    printf("\n");
    if (with_table && !moments_show(&scene, moments, pictures)) verdict = CANNOT;
    return verdict;
}

int wmain(int count, wchar_t **word)
{
    setlocale(LC_CTYPE, ".UTF8");
    const wchar_t *asked = NULL, *dance = NULL, *data = NULL, *at = NULL, *pictures = NULL;
    static struct moments moments;
    wchar_t own_dance[MAX_PATH], own_data[MAX_PATH];
    char why[REASON_ROOM];
    for (int i = 1; i < count; i++) {
        if (!wcscmp(word[i], L"--dance") && i + 1 < count) dance = word[++i];
        else if (!wcscmp(word[i], L"--data") && i + 1 < count) data = word[++i];
        else if (!wcscmp(word[i], L"--at") && i + 1 < count) at = word[++i];
        else if (!wcscmp(word[i], L"--pictures") && i + 1 < count) pictures = word[++i];
        else if (!asked && wcsncmp(word[i], L"--", 2)) asked = word[i];
        else { printf("It does not know what to do with \"%ls\".\n", word[i]); return CANNOT; }
    }
    if (at && !moments_read(at, &moments)) { printf("\"%ls\" is no row of moments such as 120,300,0:06.5: frames of the timeline, or minutes and seconds.\n", at); return CANNOT; }
    if (!dance) { if (!place_of_dance(own_dance, why)) return stop(why); dance = own_dance; }
    if (!data) { if (!place_beside(L"data", own_data, why)) return stop(why); data = own_data; }
    const struct dance_text *text = dance_text_open(dance, why);
    if (!text) {
        printf("The dance's text file: %s (%ls)\n", why, dance);
        return CANNOT;
    }
    int section = asked ? section_called(text, asked) : NO_SUCH;
    if (section == NO_SUCH) return say_sections(text);
    if (at && section == ALL_OF_THEM) return stop("Moments are looked at in one section: name it.");

    scene_open(&scene, text, data);
    enum verdict verdict = ALL_WELL;
    for (int i = 0; i < text->section_count; i++) if (section == ALL_OF_THEM || section == i) verdict = worse(verdict, look_over(i, &moments, at || pictures, pictures));
    scene_close(&scene);
    printf("%s\n", verdict == CANNOT ? "Not all that was asked for could be shown." : verdict == FAULTS ? SAYS_FAULTS_AT_LAST ": look at these places." : verdict == ALL_WELL ? SAYS_WELL_AT_LAST " a limit, and everything was looked at."
                                                                                  : SAYS_WELL_AT_LAST " a limit where it could be looked at; but not all of it could.");
    return verdict;
}
