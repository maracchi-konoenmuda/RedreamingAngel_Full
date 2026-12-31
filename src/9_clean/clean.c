/* clean.c: finds faults in the colors of the dancers' clothes, and mends those that the text names.
 * In:     the characters' files; the dance's look.c
 * Out:    with --survey a page of the places that may be faults; with --ask what a model would be asked to paint; with --judge whether what came back may be used;
 *         without these a .colors file for each texture that is mended, in a folder of their own
 * Test:   tests/9_clean/test_clean.c */
#include "ask.h"
#include "card.h"
#include "colors_file.h"
#include "bytes.h"
#include "look_text.h"
#include "memory.h"
#include "mend.h"
#include "place.h"
#include "returned.h"
#include "survey.h"
#include "text_code.h"
#include "wardrobe.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { DONE = 0, CANNOT = NO_MEMORY };

struct asked { const wchar_t *dance, *data, *look, *into, *judged; bool survey, to_be_painted; };

static bool take_words(int count, wchar_t **word, struct asked *asked)
{
    const struct { const wchar_t *word; const wchar_t **to; } OPTIONS[] = { { L"--dance", &asked->dance }, { L"--data", &asked->data }, { L"--look", &asked->look }, { L"--into", &asked->into }, { L"--judge", &asked->judged } };
    for (int i = 1; i < count; i++) {
        int k = 0;
        while (k < _countof(OPTIONS) && wcscmp(word[i], OPTIONS[k].word)) k++;
        if (!wcscmp(word[i], L"--survey")) asked->survey = true;
        else if (!wcscmp(word[i], L"--ask")) asked->to_be_painted = true;
        else if (k < _countof(OPTIONS) && i + 1 < count) *OPTIONS[k].to = word[++i];
        else { printf("It does not know what to do with \"%ls\".\nbuild\\tools\\clean.exe [--survey | --ask | --judge <folder>] [--into <folder>] [--look <file>] [--dance <file>] [--data <folder>]\n", word[i]); return false; }
    }
    return true;
}

static bool is_mended(const struct look_text *text, const char *texture)
{
    for (int i = 0; i < text->count; i++) if (text->lines[i].does >= MEND_ALONG && !strcmp(text->lines[i].texture, texture)) return true;
    return false;
}

/* A name that nobody wears is a slip of the pen, and would otherwise be passed over without a word. */
static bool names_are_worn(const struct look_text *text, const struct wardrobe *w, char *why)
{
    for (int i = 0; i < text->count; i++) if (wardrobe_find(w, text->lines[i].texture) < 0) return refuse(why, "Nobody wears a texture called %s.", text->lines[i].texture);
    return true;
}

static bool mend_garment(const struct look_text *text, const struct wardrobe *w, int garment, const wchar_t *data, const wchar_t *folder, char *why)
{
    const struct garment *g = &w->garments[garment];
    struct cloth_table t;
    struct mended m = { 0 };
    wchar_t name[NAME_ROOM + 16], path[PATH_ROOM];
    cloth_lay_out(w, garment, &t);
    bool right = mend_leave(text, &t, why) && mend_carry_out(text, data, &t, &m, why);
    if (right) {
        uint8_t *all = mend_all_sizes(g->texture, &m);
        colors_name(name, g->texture->head);
        swprintf_s(path, _countof(path), L"%s\\%s", folder, name);
        right = colors_keep(path, g->texture, all, why);
        free(all);
        if (right) printf("  %-36s %lld of %lld pixels that were asked for are different now\n", g->name, m.changed, m.asked);
    }
    mend_free(&m);
    cloth_put_away(&t);
    return right;
}

static bool mend_all(const struct look_text *text, const struct wardrobe *w, const wchar_t *data, const wchar_t *folder, char *why)
{
    int count = 0;
    for (int i = 0; i < w->count; i++) {
        if (!is_mended(text, w->garments[i].name)) continue;
        if (!mend_garment(text, w, i, data, folder, why)) return false;
        count++;
    }
    return count || refuse(why, "The text has no line \"mend\" or \"painted\", so there is nothing to do. With --survey it says what there is.");
}

static bool survey(const struct look_text *text, const struct wardrobe *w, const wchar_t *folder, char *why)
{
    struct survey s = { 0 };
    const bool right = survey_of_all(w, text, &s, why) && survey_write(&s, w, folder, why);
    if (right) printf("%d places in %d textures\n", s.count, w->count);
    survey_free(&s);
    return right;
}

/* All goes into a folder that gets its name once everything is in it. One of that name has to be deleted before, so that nothing is lost by a slip. */
static bool work_into(const struct asked *asked, const struct look_text *text, const struct wardrobe *w, const wchar_t *data, char *why)
{
    wchar_t folder[MOST_PATH], part[PATH_ROOM];
    if (!result_path(asked->into ? asked->into : asked->survey ? L"build\\survey" : L"build\\clean-colors", folder, why)) return false;
    if (result_is_there(folder)) return refuse(why, "%ls is there already. Delete it, or name another folder by --into.", folder);
    swprintf_s(part, _countof(part), L"%s.part", folder);
    if (!result_begin(folder, part, why)) return false;
    const bool right = (asked->survey ? survey(text, w, part, why) : mend_all(text, w, data, part, why)) && file_name_it(part, folder, why);
    if (right) printf("%ls\n", folder); else result_forget(part);
    return right;
}

/* What is asked for by --look, or the dance's own. What the latter leaves alone is left alone whichever is used: a trial must not open what the owner closed. */
static struct look_text *open_look(const struct asked *asked, const wchar_t *dance, char *why)
{
    wchar_t beside[PATH_ROOM];
    char because[REASON_ROOM];
    if (!text_beside(dance, L"look", beside, why)) return NULL;
    struct look_text *own = look_text_open(beside, because), *other = own && asked->look ? look_text_open(asked->look, because) : NULL;
    if (!own || (asked->look && !other)) refuse(why, "%ls: %s", own ? asked->look : beside, because);
    if (!own || !asked->look) return own;
    if (other && !look_text_leaves_too(other, own, why)) { free(other); other = NULL; }
    free(own);
    return other;
}

/* What the dances in dances\ leave alone is left alone in any other dance too, a trial's for one. A texture that nobody wears there does no harm. */
static bool leave_what_is_closed(struct look_text *says, char *why)
{
    wchar_t all[MAX_PATH], path[PATH_ROOM];
    char because[REASON_ROOM];
    WIN32_FIND_DATAW found;
    bool right = place_beside(L"dances\\*", all, why);
    HANDLE search = right ? FindFirstFileW(all, &found) : INVALID_HANDLE_VALUE;
    for (BOOL more = search != INVALID_HANDLE_VALUE; right && more; more = FindNextFileW(search, &found)) {
        swprintf_s(path, _countof(path), L"%.*s%s\\look.c", (int)(wcsrchr(all, L'\\') + 1 - all), all, found.cFileName);
        if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || found.cFileName[0] == L'.' || !result_is_there(path)) continue;
        struct look_text *closed = look_text_open(path, because);
        if (!closed) { right = refuse(why, "%ls: %s", path, because); break; }
        right = look_text_leaves_too(says, closed, why);
        free(closed);
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return right;
}

int wmain(int count, wchar_t **word)
{
    struct asked asked = { 0 };
    char why[REASON_ROOM] = "";
    wchar_t dance[PATH_ROOM], data[MAX_PATH];
    setlocale(LC_CTYPE, ".UTF8");
    if (!take_words(count, word, &asked)) return CANNOT;
    if (asked.judged) {
        const bool may = returned_judge(asked.judged, why);
        printf("%s\n", may ? "It may be used." : why);
        return may ? DONE : CANNOT;
    }
    if (asked.dance) wcscpy_s(dance, _countof(dance), asked.dance);
    bool right = (asked.dance || place_of_dance(dance, why)) && (asked.data || place_beside(L"data", data, why));
    const struct dance_text *text = right ? dance_text_open(dance, why) : NULL;
    struct look_text *says = text ? open_look(&asked, dance, why) : NULL;
    static struct wardrobe wardrobe;
    const wchar_t *from = asked.data ? asked.data : data;
    right = says && wardrobe_open(text, from, &wardrobe, why) && names_are_worn(says, &wardrobe, why) && leave_what_is_closed(says, why)
         && (asked.to_be_painted ? ask_all(says, &wardrobe, from, why) : work_into(&asked, says, &wardrobe, from, why));
    if (!right) printf("%s\n", why);
    wardrobe_close(&wardrobe);
    free(says); free((void *)text);
    return right ? DONE : CANNOT;
}
