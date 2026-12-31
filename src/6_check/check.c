/* check.c: looks over a section of the dance, or all of it, and lists its faults with moment and dancer; or only those that another dance has not.
 * In:     the section, by its number or name; the dance's text and the private files it names; the text of another dance, if that is asked for
 * Out:    the faults, and what could not be looked at; ends with 0 only if everything was looked at and nothing is wrong, or new, see README.md
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "compared.h"
#include "maps_told.h"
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

static struct scene scene, other;            /* other: the dance that it is held against */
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
    printf("Say which section to look over, by its number or its name, or all of them: build\\tools\\check.exe <section>|all [--against <dance text>] [--at <frame or time>,...] [--pictures <folder>] [--dance <file>] [--data <folder>]\n");
    for (int i = 0; i < text->section_count; i++) printf("%4d  %s\n", i + 1, text->sections[i].name);
    return CANNOT;
}

/* What was found in one is worse than that something could not be looked at in another. */
static enum verdict worse(enum verdict a, enum verdict b) { return a == CANNOT || b == CANNOT ? CANNOT : a == FAULTS || b == FAULTS ? FAULTS : max(a, b); }

/* Both have to have the section, and in the same frames; else there is nothing to hold against each other. */
static bool has_section(const struct dance_text *text, const struct dance_text *against, int section)
{
    const struct section *it = &text->sections[section];
    int there = dance_text_section(against, it->name);
    return there >= 0 && dance_text_frame(text->begins) == dance_text_frame(against->begins) && dance_text_first_frame(text, it->first) == dance_text_first_frame(against, against->sections[there].first)
        && dance_text_first_frame(text, it->last + 1) == dance_text_first_frame(against, against->sections[there].last + 1);
}

/* Without her files in the other dance all that is wrong with her would look as if it were new. */
static void say_missing(void)
{
    for (int i = 0; i < other.text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS_WORN && (!outfit || other.bodies[i][OUTFIT_DEFAULT].is_there); outfit++)
        if (scene.bodies[i][outfit].is_there && !other.bodies[i][outfit].is_there && other.bodies[i][outfit].why[0]) printf("in the other dance %s cannot be shown, so what is wrong with her counts as new: %s\n", other.text->dancers[i].name, other.bodies[i][outfit].why);
}

/* tally: NULL, or it is held against the other dance. */
static enum verdict look_over(int section, struct tally *tally, const struct moments *moments, bool with_table, const wchar_t *pictures)
{
    const struct section *it = &scene.text->sections[section];
    enum verdict verdict = ALL_WELL;
    scene_choose(&scene, section);
    other.is_told_still = scene.is_told_still;
    if (tally) scene_choose(&other, dance_text_section(other.text, it->name));
    printf("%s, bars %d to %d, ", it->name, it->first, it->last);
    say_moment(scene.section, scene.text, true);
    printf("\n");
    for (int i = 0; i < CHECK_COUNT; i++) {
        struct found found, there;
        if (CHECKS[i].is_for && !CHECKS[i].is_for(&scene)) continue;
        found_begin(&found, CHECKS[i].limit, scene.section);
        CHECKS[i].look(&scene, &found);
        if (tally) {
            found_begin(&there, CHECKS[i].limit, other.section);
            if (!CHECKS[i].is_for || CHECKS[i].is_for(&other)) CHECKS[i].look(&other, &there);
            verdict = worse(verdict, compared_say(&found, &there, scene.text, tally));
            found_end(&there);
        } else verdict = worse(verdict, found_say(&found, scene.text));
        found_end(&found);
    }
    printf("\n");
    if (!tally) maps_told_say(&scene);    /* no fault and nothing new, whatever they say; and whoever holds a dance against another asks for nothing else */
    if (with_table && !moments_show(&scene, moments, pictures)) verdict = CANNOT;
    return verdict;
}

static void say_at_last(enum verdict verdict)
{
    printf("%s\n", verdict == CANNOT ? "Not all that was asked for could be shown." : verdict == FAULTS ? "There are faults: look at these places." : verdict == ALL_WELL ? "Nothing is beyond a limit, and everything was looked at."
                                                                                    : "Nothing is beyond a limit where it could be looked at; but not all of it could.");
}
static void say_new_at_last(enum verdict verdict, const struct tally *tally, const wchar_t *against)
{
    if (verdict == CANNOT) printf("Not all that was asked for could be shown. ");
    else printf("%s", verdict == FAULTS ? SAYS_NEW_AT_LAST ": look at these places. " : verdict == ALL_WELL ? SAYS_NOTHING_NEW ". " : SAYS_NOTHING_NEW " where it could be looked at; but there is less of that than in the other dance. ");
    printf("%d known from the other dance, %d gone", tally->known, tally->gone);
    if (tally->lost) printf(", %d not to be looked at any more", tally->lost);
    printf(". It was held against %ls\n", against);
}

int wmain(int count, wchar_t **word)
{
    setlocale(LC_CTYPE, ".UTF8");
    const wchar_t *asked = NULL, *dance = NULL, *data = NULL, *at = NULL, *pictures = NULL, *against = NULL;
    static struct moments moments;
    wchar_t own_dance[MAX_PATH], own_data[MAX_PATH];
    char why[REASON_ROOM];
    for (int i = 1; i < count; i++) {
        if (!wcscmp(word[i], L"--dance") && i + 1 < count) dance = word[++i];
        else if (!wcscmp(word[i], L"--data") && i + 1 < count) data = word[++i];
        else if (!wcscmp(word[i], L"--against") && i + 1 < count) against = word[++i];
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

    const struct dance_text *other_text = against ? dance_text_open(against, why) : NULL;
    if (against && !other_text) {
        printf("The text file of the dance to hold it against: %s (%ls)\n", why, against);
        return CANNOT;
    }
    for (int i = 0; against && i < text->section_count; i++) if ((section == ALL_OF_THEM || section == i) && !has_section(text, other_text, i)) {
        printf("%ls has no section \"%s\" in the same frames: there is nothing to hold it against.\n", against, text->sections[i].name);
        return CANNOT;
    }

    scene_open(&scene, text, data, NULL);
    if (against) { scene_open(&other, other_text, data, &scene); say_missing(); }
    struct tally tally = { 0 };
    enum verdict verdict = ALL_WELL;
    for (int i = 0; i < text->section_count; i++) if (section == ALL_OF_THEM || section == i) verdict = worse(verdict, look_over(i, against ? &tally : NULL, &moments, at || pictures, pictures));
    if (against) { scene_close(&other); say_new_at_last(verdict, &tally, against); }
    else say_at_last(verdict);
    scene_close(&scene);
    return verdict;
}
