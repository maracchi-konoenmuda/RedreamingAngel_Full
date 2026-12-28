/* make.c: makes a section of the dance anew, or all of them, by one command: it starts the program of each step after the other, and hands on what came out.
 * In:     the name of a section, or all; a dance's text, and in data/ what it names; the programs beside this one
 * Out:    in a folder of its own: the dance with that section made anew, a dance's text that names it, and said.log with all that the steps said
 * Test:   tests/8_make/test_make.c */
#include "bytes.h"
#include "form.h"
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

static const wchar_t FOLDER[] = L"8_carried_over";
static const wchar_t *const PROGRAMS[TOOLS] = { L"read", L"carry", L"change", L"clear", L"swing", L"join" };
static const char *const DOES[TOOLS] = { "reads the video", "carries over", "changes", "clears the arms", "has hair and clothes swing", "joins, and gives faces" };
enum { CHECK_CANNOT = 3 };                                   /* what check.exe ends with if it could not begin; with less it has looked, whatever it found */

static struct plan plan;
static struct work work;

struct words { const wchar_t *data, *dance, *into, *section; bool read_again; };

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

/* The steps say of a section what they did as a person would call them; the options are those that each README lists. */
static bool do_step(const struct dance_text *t, const struct step *s, struct frames *carried, bool is_last, char *why)
{
    wchar_t options[256] = L"";
    struct frames f = s->where_carried ? *carried : s->frames;
    if (s->earlier) wcscat_s(options, _countof(options), L" --earlier");
    if (s->chest) wcscat_s(options, _countof(options), L" --chest");
    if (s->inside) wcscat_s(options, _countof(options), L" --inside");
    if (f.first <= f.last) swprintf_s(options + wcslen(options), _countof(options) - wcslen(options), L" --frames %d-%d", f.first, f.last);
    printf("%-11s %s ...", s->across ? "Borders" : t->sections[s->section].name, DOES[s->tool]);
    fflush(stdout);
    if (!work_do(&work, PROGRAMS[s->tool], options, t->sections[s->section].name, s->tool == READ ? NOTHING_COMES_OUT : is_last ? IT_IS_THE_RESULT : s->kept ? IT_IS_KEPT : IT_IS_PASSED_ON, why)) return false;
    printf(" %.1f s%s\n", work.seconds, s->chest ? ", with the chest" : "");
    said_tell(work.said, false);
    if (s->tool == CARRY) *carried = said_frames(work.said);
    return s->tool != CARRY || carried->first <= carried->last || refuse(why, "carry does not say which frames it carried over.");
}

static bool begin(const struct words *w, const struct dance_text **text, bool *all, int *section, char *why)
{
    wchar_t data[MAX_PATH], dance[MAX_PATH], into[PATH_ROOM];
    char asked[4 * TEXT_ROOM], because[REASON_ROOM];
    if (!(w->data ? result_path(w->data, data, why) : place_beside(L"data", data, why)) || !(w->dance ? result_path(w->dance, dance, why) : place_of_dance(dance, why))) return false;
    const struct dance_text *t = *text = dance_text_open(dance, because);
    if (!t) return refuse(why, "%ls: %s", dance, because);
    *all = !_wcsicmp(w->section, L"all");
    if (!WideCharToMultiByte(CP_UTF8, 0, w->section, -1, asked, sizeof asked, NULL, NULL)) return refuse(why, "the name of the section is too long.");
    *section = *all ? 0 : dance_text_section(t, asked);
    if (*section < 0) return refuse(why, "the dance has no section \"%s\".", asked);
    if (w->into) wcscpy_s(into, PATH_ROOM, w->into);
    else if (*all) swprintf_s(into, PATH_ROOM, L"%s\\%s\\made anew", data, FOLDER);
    else swprintf_s(into, PATH_ROOM, L"%s\\%s\\%hs, made anew", data, FOLDER, t->sections[*section].name);
    return work_begin(&work, data, dance, into, why);
}

static bool run(const struct words *w, char *why)
{
    const struct dance_text *t;
    struct frames carried = { 0, -1 };
    bool all, right = true;
    int first, made = 0;
    if (!begin(w, &t, &all, &first, why)) return false;
    int frames = frames_of_dance(work.data, t, why);
    if (!frames) return false;
    for (int i = first; i < (all ? t->section_count : first + 1); i++) {
        if (plan_section(&plan, t, i, frames, w->read_again)) made++;
        else if (!all) return refuse(why, "%s: %s.", t->sections[i].name, plan.says[i]);
        else { printf("%s: %s\n", t->sections[i].name, plan.says[i]); plan.says[i][0] = 0; }
    }
    if (!made) return refuse(why, "all of the dance is accepted, and stays.");
    if (made > 1) plan_across_borders(&plan, t, frames);

    ULONGLONG began = GetTickCount64();
    for (int i = 0; i < plan.count && right; i++) {
        const struct step *s = &plan.steps[i];
        if ((!i || s[-1].section != s->section) && plan.says[s->section][0]) printf("%s: this stays as it is:\n%s", t->sections[s->section].name, plan.says[s->section]);
        right = do_step(t, s, &carried, i == plan.count - 1, why);
    }
    if (!right) return false;
    printf("The check ...");
    fflush(stdout);
    bool looked = work_do(&work, L"check", L"", all ? "all" : t->sections[first].name, NOTHING_COMES_OUT, why) || (work.said && work.code < CHECK_CANNOT);
    printf(" %.1f s\n", work.seconds);
    if (looked) said_tell(work.said, true);
    work_say_where(&work, (GetTickCount64() - began) / 1000.0);
    return looked;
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
        else if (!wcscmp(word[i], L"--read")) w.read_again = true;
        else if (!w.section && wcsncmp(word[i], L"--", 2)) w.section = word[i];
        else right = false;
    }
    if (!right || !w.section) {
        printf("make [--read] [--into <folder>] [--data <folder>] [--dance <file>] <section>|all\n"
               "--read: reads the video anew first, which takes minutes; without it the readings that the dance's text names are taken. What is not said is put into data\\8_carried_over\\<section>, made anew\n");
        return 1;
    }
    right = run(&w, why);
    if (!right) printf("\n%s\n", why);
    if (!work_end(&work)) printf("The dance is as it was, and nothing new is there.\n");
    return !right;
}
