/* anew.c: what the steps share that work out some of a dance's section anew: the command, the dancers with their dances, and the folder of its own for what comes out.
 * In:     the words of the command; a dance's text, and in data/ what it names: characters, dances, the movement as it is stored
 * Out:    all of that opened, and which frames are asked for; the dances as they were changed, the movement as it was, and a dance's text that names them
 * Test:   tests/3_clear/test_clear.c */
#include "anew.h"
#include "dance_folder.h"
#include "even.h"
#include "in_memory.h"
#include "memory.h"
#include "place.h"
#include "written_lines.h"
#include <windows.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


bool anew_take_word(struct anew_words *w, int count, wchar_t **word, int *i)
{
    const wchar_t *said = word[*i], **option = !wcscmp(said, L"--data") ? &w->data : !wcscmp(said, L"--dance") ? &w->dance : !wcscmp(said, L"--into") ? &w->into : !wcscmp(said, L"--frames") ? &w->frames : NULL;
    if (option) { if (*i + 1 == count) return false; *option = word[++*i]; return true; }
    if (w->section || !wcsncmp(said, L"--", 2)) return false;
    w->section = said;
    return true;
}

/* ---- What it begins with ---- */

static bool open_one(const wchar_t *data, const wchar_t *file, const wchar_t *dance, struct dancer *d, int outfit, char *why)
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM];
    struct character *her = &d->characters[outfit];
    swprintf_s(path, PATH_ROOM, L"%s/%s", data, file);
    if (!(outfit ? character_open_outfit(path, &d->characters[0], her, because) : character_open_without(path, d->text->takes_off, her, because))) return refuse(why, "%ls: %s", path, because);
    d->outfits = outfit + 1;
    swprintf_s(path, PATH_ROOM, L"%s/%s", data, dance);
    if (!dance_file_open(path, her, outfit ? &d->dances[0] : NULL, &d->dances[outfit], because)) return refuse(why, "%ls: %s", path, because);
    return d->dances[outfit].clip.rate == FRAMES_A_SECOND || refuse(why, "%ls: it has %g frames a second, and %d are needed.", path, d->dances[outfit].clip.rate, FRAMES_A_SECOND);
}
static bool open_dancer(const wchar_t *data, struct dancer *d, char *why)
{
    const struct dancer_text *t = d->text;
    return open_one(data, t->file, t->dance, d, OUTFIT_DEFAULT, why) && (!t->outfit || open_one(data, t->outfit, t->outfit_dance, d, OUTFIT_MOONLIT, why));
}

bool anew_open(struct anew *a, const struct anew_words *w, const wchar_t *behind, char *why)
{
    static char section[4 * TEXT_ROOM];
    wchar_t asked_into[PATH_ROOM];
    char because[REASON_ROOM];
    if (!(w->data ? result_path(w->data, a->data, why) : place_beside(L"data", a->data, why)) || !(w->dance ? result_path(w->dance, a->dance, why) : place_of_dance(a->dance, why))) return false;
    const struct dance_text *text = dance_text_open(a->dance, because);
    if (!text) return refuse(why, "%ls: %s", a->dance, because);
    a->text = text;
    if (!WideCharToMultiByte(CP_UTF8, 0, w->section, -1, section, sizeof section, NULL, NULL)) return refuse(why, "the name of the section is too long.");
    if (!result_frames(text, section, w->frames, &a->of, why)) return false;
    int nth = dance_text_section(text, section);
    a->begins = dance_text_frame(text->begins);
    a->section = nth < 0 ? section : text->sections[nth].name;
    swprintf_s(asked_into, PATH_ROOM, L"%s\\%s\\%hs%s", a->data, RESULTS, a->section, behind);
    if (!result_path(w->into ? w->into : asked_into, a->into, why) || !result_named(a->data, a->into, a->named, why)) return false;
    if (result_is_there(a->into)) return refuse(why, "%ls is there already, and nothing is written over. Choose another folder by --into.", a->into);

    for (int i = 0; i < text->dancer_count; i++) {
        struct dancer *d = &a->dancers[i];
        d->text = &text->dancers[i];
        if (!open_dancer(a->data, d, why)) return false;
        int last = (int)d->dances[0].clip.frames - 1;
        if (!i) {    /* how long the dance is only its files say */
            a->of = (struct frames){ max(a->of.first - a->begins, 0), a->of.last == INT_MAX ? last : min(a->of.last - a->begins, last) };
            if (a->of.first > a->of.last) return refuse(why, "the dance is over before these frames.");
        }
        if (!i) {
            a->chest_done = room_for(last + 1, sizeof *a->chest_done);
            for (int k = 0; k < text->chest_done_count; k++) for (int f = max(text->chest_done[k].first - a->begins, 0); f <= min(text->chest_done[k].last - a->begins, last); f++) a->chest_done[f] = true;
        }
        if (last < a->of.last) return refuse(why, "the dance of %s is shorter than that of the others.", d->text->name);
    }
    return true;
}

void anew_close(struct anew *a)
{
    for (int i = 0; i < MOST_DANCERS; i++) for (int o = a->dancers[i].outfits - 1; o >= 0; o--) { dance_file_close(&a->dancers[i].dances[o]); character_close(&a->dancers[i].characters[o]); }
    for (int i = 0; i < MOST_DANCERS; i++) if (a->movements[i].bytes) movement_close(&a->movements[i]);
    free(a->chest_done);
    a->chest_done = NULL;
}

/* ---- What comes out ---- */

static bool keep_dances(const wchar_t *folder, const struct anew *a, char *why)
{
    for (int i = 0; i < a->text->dancer_count; i++) for (int o = 0; o < a->dancers[i].outfits; o++) {
        wchar_t path[PATH_ROOM], name[NAME_OF_DANCE];
        keep_name(name, a->dancers[i].text->name, o);
        swprintf_s(path, PATH_ROOM, L"%s\\%s", folder, name);
        if (!keep_dance(path, &a->dancers[i].characters[o], &a->dancers[i].dances[o], NULL, why)) return false;
    }
    return true;
}

/* As the step before handed it on, or as it lies on the disk. */
static bool copy_movement(const wchar_t *from, const wchar_t *to, char *why)
{
    size_t size;
    const uint8_t *here = in_memory_open(from, &size);
    if (here) {
        bool right = bytes_hand_on(&(struct bytes){ (uint8_t *)here, size, size }, to, why);
        file_close(here);
        return right;
    }
    if (is_passed_on() && CreateHardLinkW(to, from, NULL)) return true;    /* the same file under a second name; nobody writes into one that is there */
    return CopyFileW(from, to, TRUE) || refuse(why, "%ls cannot be copied (error %lu).", from, GetLastError());
}

/* The movement as it is stored goes along as it is, unless somebody has opened it here to change it, so that the folder holds all of this dance. */
static bool keep_movement(const wchar_t *folder, const struct anew *a, char *why)
{
    for (int i = 0; i < a->text->dancer_count && a->text->movement[0]; i++) {
        wchar_t from[PATH_ROOM], to[PATH_ROOM];
        swprintf_s(from, PATH_ROOM, L"%s\\%s\\%hs.motion", a->data, a->text->movement, a->text->dancers[i].name);
        swprintf_s(to, PATH_ROOM, L"%s\\%hs.motion", folder, a->text->dancers[i].name);
        const struct movement *m = &a->movements[i];
        if (m->bytes) { if (!bytes_hand_on(&(struct bytes){ m->bytes, m->size, m->size }, to, why)) return false; }
        else if (!copy_movement(from, to, why)) return false;
    }
    return true;
}

/* Which frames have a chest that goes along may be others by now. */
static bool keep_chests(const wchar_t *path, const struct anew *a, char *why)
{
    static char lines[MOST_CHANGES * 32];
    int count = (int)a->dancers[0].dances[0].clip.frames, was = 0;
    bool same = true;
    lines[0] = 0;
    for (struct run r = { 0 }; next_run(a->chest_done, count, &r);) {
        const struct frames f = { r.first + a->begins, r.after - 1 + a->begins };
        same = same && was < a->text->chest_done_count && a->text->chest_done[was].first == f.first && a->text->chest_done[was].last == f.last;
        was++;
        if (!written_chest_done(lines, sizeof lines, f)) return refuse(why, "there are too many stretches of frames for a dance's text.");
    }
    return (same && was == a->text->chest_done_count) || written_put(path, (struct frames){ 0, INT_MAX }, WRITES_CHEST_DONE, lines, why);
}

bool anew_keep(const struct anew *a, char *why)
{
    wchar_t part[PATH_ROOM], path[PATH_ROOM], record[MAX_PATH];
    dance_record_name(a->dance, record);
    swprintf_s(part, PATH_ROOM, L"%s.part", a->into);
    swprintf_s(path, PATH_ROOM, L"%s\\%s", part, record);
    struct frames of = { a->of.first + a->begins, a->of.last + a->begins };
    if (!result_begin(a->into, part, why) || !keep_dances(part, a, why) || !keep_movement(part, a, why) || !keep_text(path, a->dance, a->text, a->named, a->text->movement[0] != 0, why)
        || (a->changed && !written_put(path, of, WRITES_CHANGED | WRITES_CHANGED_BY, a->changed, why)) || !keep_chests(path, a, why) || !file_name_it(part, a->into, why)) return false;
    if (!a->says_nothing) printf("It is in %ls\nTo see it: build\\RedreamingAngel.exe --dance \"%ls\\%ls\"\n", a->into, a->into, record);
    return true;
}
