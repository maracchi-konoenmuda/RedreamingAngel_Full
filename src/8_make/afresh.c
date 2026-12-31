/* afresh.c: what a run begins with: the dance as it was before these sections were made the last time, so that making them again gives the same as making them once.
 * In:     a dance's text, whose lines "made" and "changed" say where that dance lies; the frames that are to be made anew
 * Out:    the dance with these frames put back, or the text alone if nothing was done to them yet; its lines "made" say of them where they came from
 * Test:   tests/8_make/test_make_again.c */
#include "afresh.h"
#include "bytes.h"
#include "dance_folder.h"
#include "dance_record.h"
#include "free_frames.h"
#include "text_code.h"
#include "written_lines.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

enum { LINES = MOST_CHANGES * 512 };                         /* letters: more lines, or longer ones, a dance's text cannot have */

bool afresh_find(struct afresh *f, const struct dance_text *text, const wchar_t *data, const struct frames *of, int count, char *why)
{
    *f = (struct afresh){ .text = text };
    for (int i = 0; i < count; i++) if (!before_find(text, data, of[i], BEFORE_MAKING, &f->pieces, why)) return false;
    for (int i = 0; i < f->pieces.count; i++) f->puts_back |= !f->pieces.of[i].is_there;
    return true;
}

/* The text as it is, but for what it says of these frames. All in it is named from the data folder, so that it can lie anywhere. */
static bool write_text(const struct afresh *f, const wchar_t *folder, const struct work *w, char *why)
{
    static char lines[LINES];
    wchar_t path[PATH_ROOM];
    swprintf_s(path, PATH_ROOM, L"%s\\%s", folder, w->file);
    lines[0] = 0;
    if (!CreateDirectoryW(folder, NULL)) return refuse(why, "%ls cannot be made (error %lu).", folder, GetLastError());
    enum dance_named named;
    wchar_t code[MAX_PATH];
    if (!dance_folder_of(w->dance, &named, code, why)) return false;
    if (named != NAMED_BY_A_TEXT) { if (!dance_record_keep(path, w->dance, NULL, NULL, why)) return false; }
    else if (!CopyFileW(w->dance, path, TRUE)) return refuse(why, "%ls cannot be copied (error %lu).", w->dance, GetLastError());
    SetFileAttributesW(path, FILE_ATTRIBUTE_NORMAL);
    if (!text_goes_along(w->dance, L"faces", path, why) || !before_lines(&f->pieces, BEFORE_MAKING, lines, LINES, why)) return false;
    for (int i = 0; i < f->pieces.count; i++) if (!written_put(path, f->pieces.of[i].frames, WRITES_MADE | WRITES_CHANGED | WRITES_CHANGED_BY, "", why)) return false;
    return written_put(path, (struct frames){ 0, -1 }, 0, lines, why);
}

static bool put_back(const struct afresh *f, const struct work *w, const wchar_t *to, char *why)
{
    static struct anew all;
    static struct tracks tracks[MOST_DANCERS][OUTFITS];
    wchar_t frames[64];
    const struct pieces *p = &f->pieces;
    swprintf_s(frames, _countof(frames), L"%d-%d", p->of[0].frames.first, p->of[p->count - 1].frames.last);
    all.says_nothing = true;
    bool right = anew_open(&all, &(struct anew_words){ .data = w->data, .dance = w->dance, .into = to, .frames = frames, .section = L"1" }, L"", why);
    if (right) {
        for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) tracks_begin(&tracks[i][o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
        bool *is_free = free_frames(all.text, (int)all.dancers[0].dances[0].clip.frames);
        right = before_put_back(&all, tracks, p, is_free, why);
        free(is_free);
        for (int i = 0; i < all.text->dancer_count; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_settle(&tracks[i][o]);
        right = right && anew_keep(&all, why);
        for (int i = 0; i < all.text->dancer_count; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_end(&tracks[i][o]);
    }
    anew_close(&all);
    return right;
}

bool afresh_begin(struct afresh *f, struct work *w, enum comes_out what, char *why)
{
    wchar_t text[PATH_ROOM], to[PATH_ROOM];
    if (!work_folder(w, IT_IS_PASSED_ON, text, why) || !write_text(f, text, w, why)) return false;
    work_hand_on(w, IT_IS_PASSED_ON, text);
    if (!f->puts_back) return true;
    if (!work_folder(w, what, to, why)) return false;
    SetEnvironmentVariableW(PASSED_ON, what == IT_IS_PASSED_ON ? L"1" : NULL);
    if (!put_back(f, w, to, why)) return false;
    work_hand_on(w, what, to);
    return true;
}

void afresh_end(struct afresh *f)
{
    free(f->pieces.of);
    *f = (struct afresh){ 0 };
}
