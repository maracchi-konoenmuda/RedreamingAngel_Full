/* make.c: makes a section of the dance anew, or all of them, by one command: it starts the program of each step after the other, and hands on what came out.
 * In:     the name of a section, or all; a dance's text, and in data/ what it names; the programs beside this one
 * Out:    in a folder of its own: the dance with that section made anew, a dance's text that names it, and said.log with all that the steps said
 * Test:   tests/8_make/test_make.c */
#include "afresh.h"
#include "bytes.h"
#include "form.h"
#include "in_memory.h"
#include "memory.h"
#include "place.h"
#include "plan.h"
#include "said.h"
#include "work.h"
#include <windows.h>
#include <limits.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const wchar_t *const PROGRAMS[TOOLS] = { L"read", L"carry", L"change", L"weigh", L"clear", L"swing", L"join" };
static const char *const DOES[TOOLS] = { "reads the video", "carries over", "changes", "gives weight", "clears the arms", "has hair and clothes swing", "joins, and gives faces" };
enum { THE_PRESS = TOOLS, THE_CHECK, KINDS };                                   /* of steps, as they are told at last */
enum { CHECK_CANNOT = NO_MEMORY };                                  /* what check.exe ends with if it could not begin; with less it has looked, whatever it found */

static struct plan plan;
static struct work work;
static struct { int times; double seconds, card; } took[KINDS];      /* all steps of a kind together */

struct words { const wchar_t *data, *dance, *into, *section; enum goes_by by; };

/* How long the dance is stands in the head of the first dancer's. */
static int frames_of_dance(const wchar_t *data, const struct dance_text *t, char *why)
{
    struct { struct file_head head; struct file_dance dance; } begins = { 0 };
    wchar_t path[PATH_ROOM];
    swprintf_s(path, PATH_ROOM, L"%s/%s", data, t->dancers[0].dance);
    FILE *file = _wfopen(path, L"rb");
    bool right = file && fread(&begins, sizeof begins, 1, file) == 1 && begins.dance.frames > 0 && begins.dance.frames < INT_MAX / 2;
    if (file) fclose(file);
    if (!right) refuse(why, "%ls cannot be read, or is no dance.", path);
    return right ? (int)begins.dance.frames : 0;
}

static void count_in(int kind)
{
    took[kind].times++;
    took[kind].seconds += work.seconds;
    took[kind].card += work.card_seconds;
}

static void say_seconds(double seconds, double card)
{
    printf(" %.1f s", seconds);
    if (card > 0) printf(", %.1f s of it the graphics card", card);
}

static const char *name_of(int kind) { return kind == THE_CHECK ? "the check" : kind == THE_PRESS ? "has flesh give way" : DOES[kind]; }
static void say_what_took(void)
{
    printf("How long each step took:\n");
    for (int i = 0; i < KINDS; i++) {
        if (!took[i].times) continue;
        printf("  %-26s", name_of(i));
        say_seconds(took[i].seconds, took[i].card);
        if (took[i].times > 1) printf(", in %d times", took[i].times);
        printf("\n");
    }
}

static void names_of(const struct dance_text *t, struct tied s, char *names, size_t room)
{
    if (s.first == s.last) strcpy_s(names, room, t->sections[s.first].name);
    else sprintf_s(names, room, "%s to %s", t->sections[s.first].name, t->sections[s.last].name);
}

/* One step, with the options that its README lists. carried: where carry worked at last, which it says itself. */
static bool do_step(const struct dance_text *t, const struct step *s, struct frames *carried, bool is_last, char *why)
{
    wchar_t options[2 * PATH_ROOM] = L"";
    struct frames f = s->where_carried ? *carried : s->frames;
    if (s->earlier) wcscat_s(options, _countof(options), L" --earlier");
    else if (s->tool == CARRY) swprintf_s(options, _countof(options), L" --reading \"%s\"", work.reading);
    if (s->chest) wcscat_s(options, _countof(options), L" --chest");
    if (s->inside) wcscat_s(options, _countof(options), L" --inside");
    if (f.first <= f.last) swprintf_s(options + wcslen(options), _countof(options) - wcslen(options), L" --frames %d-%d", f.first, f.last);
    char names[2 * TEXT_ROOM + 8];
    names_of(t, (struct tied){ s->section, s->last_section }, names, sizeof names);
    printf("%-11s %s ...", s->across ? "Borders" : names, DOES[s->tool]);
    fflush(stdout);
    if (!work_do(&work, PROGRAMS[s->tool], options, t->sections[s->section].name, s->tool == READ ? IT_IS_A_READING : is_last ? IT_IS_THE_RESULT : s->kept ? IT_IS_KEPT : IT_IS_PASSED_ON, why)) return false;
    count_in(s->tool);
    say_seconds(work.seconds, work.card_seconds);
    printf("%s\n", s->chest ? ", with the chest" : "");
    said_tell(work.said, false);
    if (s->tool != CARRY) return true;
    const struct frames over = said_frames(work.said);
    if (over.first > over.last) return refuse(why, "carry does not say which frames it carried over.");
    *carried = s->goes_on ? (struct frames){ carried->first, over.last } : over;
    return true;
}

/* What gives way lies beside the dance, in files that bear the sum of all of it. So it is worked out for the whole of the result, once that is there; without the line chest-gives nothing is. */
static bool press(const struct dance_text *t, char *why)
{
    bool gives = false;
    for (int i = 0; i < t->dancer_count; i++) gives = gives || t->dancers[i].chest_gives > 0;
    if (!gives) return true;
    printf("The dance %s ...", name_of(THE_PRESS));
    fflush(stdout);
    const bool gave_way = work_do(&work, L"press", L"", "all", NOTHING_COMES_OUT, why);
    if (work.ran) { count_in(THE_PRESS); say_seconds(work.seconds, work.card_seconds); printf("\n"); }
    else printf(" it could not begin\n");
    if (gave_way) said_tell(work.said, false); else printf("    %s\n    The dance is there all the same. To do this step once more: build\\press.exe --dance \"%ls\"\n", why, work.dance);
    return gave_way;
}

static bool begin(const struct words *w, wchar_t data[MAX_PATH], wchar_t dance[MAX_PATH], wchar_t into[PATH_ROOM], const struct dance_text **text, bool *all, int *section, char *why)
{
    char asked[4 * TEXT_ROOM], because[REASON_ROOM];
    if (!(w->data ? result_path(w->data, data, why) : place_beside(L"data", data, why)) || !(w->dance ? result_path(w->dance, dance, why) : place_of_dance(dance, why))) return false;
    const struct dance_text *t = *text = dance_text_open(dance, because);
    if (!t) return refuse(why, "%ls: %s", dance, because);
    *all = !_wcsicmp(w->section, L"all");
    if (!WideCharToMultiByte(CP_UTF8, 0, w->section, -1, asked, sizeof asked, NULL, NULL)) return refuse(why, "the name of the section is too long.");
    *section = *all ? 0 : dance_text_section(t, asked);
    if (*section < 0) return refuse(why, "the dance has no section \"%s\".", asked);
    if (w->into) wcscpy_s(into, PATH_ROOM, w->into);
    else if (*all) swprintf_s(into, PATH_ROOM, L"%s\\%s\\made anew", data, RESULTS);
    else swprintf_s(into, PATH_ROOM, L"%s\\%s\\%hs, made anew", data, RESULTS, t->sections[*section].name);
    return true;
}

static bool run(const struct words *w, char *why)
{
    static struct afresh afresh;
    wchar_t data[MAX_PATH], dance[MAX_PATH], into[PATH_ROOM];
    const struct dance_text *t;
    struct frames made_anew[MOST_SECTIONS], carried = { 0, -1 };
    struct tied sections = { 0 };
    bool all, right = true;
    int first, made = 0, kept = 0, readings = 0;
    if (!begin(w, data, dance, into, &t, &all, &first, why)) return false;
    int frames = frames_of_dance(data, t, why);
    if (!frames) return false;
    for (int i = first; i < (all ? t->section_count : first + 1); i = max(i, sections.last) + 1) {
        int line;
        char names[2 * TEXT_ROOM + 8];
        sections = plan_tied(t, i, &line);
        names_of(t, sections, names, sizeof names);
        if (line) printf("%s are made together: line %d of the dance's text reaches over a border between them.\n", names, line);
        if (plan_sections(&plan, t, sections, frames, w->by, &made_anew[made])) made++;
        else if (!all) return refuse(why, "%s: %s.", names, plan.says[sections.first]);
        else { printf("%s: %s\n", names, plan.says[sections.first]); plan.says[sections.first][0] = 0; }
    }
    if (!made) return refuse(why, "all of the dance is accepted, and stays.");
    if (made > 1) plan_across_borders(&plan, t, frames);

    /* All that can stand in the way is looked for before the first step. */
    for (int i = 0; i < plan.count; i++) { kept += plan.steps[i].kept; readings += plan.steps[i].tool == READ; }
    if (!afresh_find(&afresh, t, data, made_anew, made, why)) return false;
    plan.begins_kept = plan.begins_kept && afresh.puts_back;
    kept += plan.begins_kept;
    if (!work_begin(&work, data, dance, into, kept, readings, why)) return false;
    if (afresh.puts_back) printf("Something was done to these frames before: that is taken back first, so that nothing adds up.\n");
    if (!afresh_begin(&afresh, &work, plan.begins_kept ? IT_IS_KEPT : IT_IS_PASSED_ON, why)) return false;
    afresh_end(&afresh);

    ULONGLONG began = GetTickCount64();
    for (int i = 0; i < plan.count && right; i++) {
        const struct step *s = &plan.steps[i];
        if ((!i || s[-1].last_section < s->section) && plan.says[s->section][0]) printf("%s: this stays as it is:\n%s", t->sections[s->section].name, plan.says[s->section]);
        right = do_step(t, s, &carried, i == plan.count - 1, why);
    }
    if (!right) return false;
    char why_not[REASON_ROOM];                              /* flesh does not give way: the dance is right all the same, and is looked at, and the check has reasons of its own */
    bool looked = true;
    const bool gave_way = press(t, why_not);
    if (all) sections.first = sections.last;                /* it is asked for all of them at once */
    for (int i = sections.first; i <= sections.last && looked; i++) {
        if (sections.first < sections.last) printf("The check of %s ...", t->sections[i].name);
        else printf("The check ...");
        fflush(stdout);
        looked = work_do(&work, L"check", L"", all ? "all" : t->sections[i].name, NOTHING_COMES_OUT, why) || (work.ran && work.code < CHECK_CANNOT);
        if (work.ran) { count_in(THE_CHECK); say_seconds(work.seconds, work.card_seconds); printf("\n"); }
        else printf(" it has not looked\n");
        if (looked) said_tell(work.said, true);
    }
    say_what_took();
    work_say_where(&work, (GetTickCount64() - began) / 1000.0);
    if (!looked && !gave_way) { char both[REASON_ROOM]; strcpy_s(both, REASON_ROOM, why); refuse(why, "%s\n%s", why_not, both); }
    else if (!gave_way) strcpy_s(why, REASON_ROOM, why_not);
    return looked && gave_way;
}

int wmain(int count, wchar_t **word)
{
    struct words w = { 0 };
    char why[REASON_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--data") ? &w.data : !wcscmp(word[i], L"--dance") ? &w.dance : !wcscmp(word[i], L"--into") ? &w.into : NULL;
        if (option) { if (i + 1 < count) *option = word[++i]; else right = false; }
        else if (!wcscmp(word[i], L"--read")) w.by = BY_A_NEW_READING;
        else if (!wcscmp(word[i], L"--by-reading")) w.by = max(w.by, BY_THE_READING);
        else if (!w.section && wcsncmp(word[i], L"--", 2)) w.section = word[i];
        else right = false;
    }
    if (!right || !w.section) {
        printf("make [--read | --by-reading] [--into <folder>] [--data <folder>] [--dance <file>] <section>|all\n"
               "--read: reads the video anew first, which takes minutes; without it the readings that the dance's text names are taken\n"
               "--by-reading: carries the readings over in frames too whose movement the dance's text calls better than their reading; --read does that by itself\n"
               "What is not said is put into data\\8_carried_over\\<section>, made anew\n");
        return 1;
    }
    if (!in_memory_begin()) printf("There is no memory to hand the dance on in: it goes by the disk.\n");    /* before any file is opened */
    right = run(&w, why);
    if (!right) printf("\n%s\n", why);
    if (!work_end(&work, why)) printf("The dance is as it was, and nothing new is there.\n");
    else if (why[0]) { printf("%s\n", why); right = false; }
    return !right;
}
