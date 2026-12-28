/* before.c: the dance as it was before any change: the changes that are in it already are taken out, so that every change is worked out from there, and never from a changed dance.
 * In:     a dance that is open, and the lines "changed" of its text, which name the folder of the dance before
 * Out:    the same dance without these changes in the frames that are asked for; and the lines for the text of what comes out
 * Test:   tests/2_change/test_change.c */
#include "before.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

/* One number that is another as soon as any of these dances is. */
static uint32_t checksum_of(const struct anew *a, struct dance dances[MOST_DANCERS][OUTFITS])
{
    uint32_t sum = 2166136261u;                      /* as Fowler, Noll and Vo begin, and go on */
    for (int i = 0; i < a->text->dancer_count; i++) for (int o = 0; o < a->dancers[i].outfits; o++) {
        uint32_t own = checksum_in_head(dances[i][o].file);
        for (int k = 0; k < 4; k++) sum = (sum ^ (own >> 8 * k & 255)) * 16777619u;
    }
    return sum;
}

static bool open_dances(const struct anew *a, const wchar_t *folder, struct dance dances[MOST_DANCERS][OUTFITS], char *why)
{
    for (int i = 0; i < a->text->dancer_count; i++) for (int o = 0; o < a->dancers[i].outfits; o++) {
        wchar_t path[PATH_ROOM], name[NAME_OF_DANCE];
        char because[REASON_ROOM];
        keep_name(name, a->text->dancers[i].name, o);
        swprintf_s(path, PATH_ROOM, L"%s/%s/%s", a->data, folder, name);
        if (!dance_file_open(path, &a->dancers[i].characters[o], o ? &dances[i][0] : NULL, &dances[i][o], because))
            return refuse(why, "the dance before the changes that are in this one cannot be used: %ls: %s Begin with the dance as it was before them.", path, because);
        if (dances[i][o].clip.frames != a->dancers[i].dances[o].clip.frames) return refuse(why, "%ls is not as long as the dance that is to be changed.", path);
    }
    return true;
}
static void close_dances(const struct anew *a, struct dance dances[MOST_DANCERS][OUTFITS])
{
    for (int i = 0; i < a->text->dancer_count; i++) for (int o = OUTFITS - 1; o >= 0; o--) if (dances[i][o].file) dance_file_close(&dances[i][o]);
}

/* first, last: in frames of the dance. */
static void put_back(struct tracks *t, const struct clip *was, int first, int last)
{
    const struct clip *now = &t->dance->clip;
    for (uint32_t i = was->borrowed; i < was->track_count; i++) {
        const struct track *from = &was->tracks[i];
        size_t each = track_numbers(from->head.moves);
        for (uint32_t k = now->borrowed; k < now->track_count; k++) {
            const struct track *to = &now->tracks[k];
            bool differs = false;
            if (to->head.moves != from->head.moves || to->head.target != from->head.target || from->head.moves > TRACK_SHAPE) continue;
            for (int f = first; f <= last && !differs; f++) differs = memcmp(from->keys + (from->head.keys == 1 ? 0 : f * each), to->keys + (to->head.keys == 1 ? 0 : f * each), each * sizeof *from->keys) != 0;
            const bool stood = from->head.keys == 1 && to->head.keys != 1;
            if (stood) tracks_stood(t, (int)to->head.target, to->head.moves, from->keys);
            if (!differs) break;
            float *keys = tracks_keys(t, (int)to->head.target, to->head.moves);
            for (int f = first; f <= last; f++) memcpy(keys + f * each, from->keys + (from->head.keys == 1 ? 0 : f * each), each * sizeof *keys);
            break;
        }
    }
}

bool before_put_back(struct anew *a, struct tracks tracks[MOST_DANCERS][OUTFITS], char *why)
{
    const struct frames of = { a->of.first + a->begins, a->of.last + a->begins };
    bool right = true;
    for (int k = 0; right && k < a->text->changed_count; k++) {
        const struct changed_text *c = &a->text->changed[k];
        struct dance dances[MOST_DANCERS][OUTFITS] = { 0 };
        if (c->frames.last < of.first || c->frames.first > of.last) continue;
        if (c->frames.first < of.first || c->frames.last > of.last)
            return refuse(why, "frames %d to %d hold changes already, and these can only be made anew together: ask for the section, or by --frames for %d-%d or more.", c->frames.first, c->frames.last, min(c->frames.first, of.first), max(c->frames.last, of.last));
        right = open_dances(a, c->folder, dances, why);
        if (right && checksum_of(a, dances) != c->checksum) right = refuse(why, "the dance in %ls is no longer the one that these changes were made from, and a change is never laid on a changed dance. Begin with the dance as it was before them.", c->folder);
        for (int i = 0; right && i < a->text->dancer_count; i++) for (int o = 0; o < a->dancers[i].outfits; o++) put_back(&tracks[i][o], &dances[i][o].clip, c->frames.first - a->begins, c->frames.last - a->begins);
        close_dances(a, dances);
    }
    return right;
}

/* The one folder in which all of these dances lie, by the names that every step gives them; so another folder with the same names can be said in its place. */
static bool own_folder(const struct anew *a, wchar_t folder[FILE_ROOM], char *why)
{
    folder[0] = 0;
    for (int i = 0; i < a->text->dancer_count; i++) for (int o = 0; o < a->dancers[i].outfits; o++) {
        const struct dancer_text *d = &a->text->dancers[i];
        const wchar_t *file = o ? d->outfit_dance : d->dance, *name = max(wcsrchr(file, L'/'), wcsrchr(file, L'\\'));
        wchar_t needed[NAME_OF_DANCE], in[FILE_ROOM];
        keep_name(needed, d->name, o);
        wcsncpy_s(in, FILE_ROOM, file, name ? name - file : 0);
        if (!name || _wcsicmp(name + 1, needed) || (folder[0] && wcscmp(folder, in))) return refuse(why, "the dances have to lie in one folder and be called as every step calls them, %ls and so on, so that the dance before a change can be found again.", needed);
        wcscpy_s(folder, FILE_ROOM, in);
    }
    return true;
}

static bool put_line(char *lines, size_t room, struct frames f, uint32_t checksum, const wchar_t *folder, char *why)
{
    char named[4 * FILE_ROOM];
    size_t has = strlen(lines);
    if (f.last < f.first) return true;
    WideCharToMultiByte(CP_UTF8, 0, folder, -1, named, sizeof named, NULL, NULL);
    return _snprintf_s(lines + has, room - has, _TRUNCATE, "changed    %d-%d %08x %s\n", f.first, f.last, checksum, named) > 0 || refuse(why, "there are too many changes for a dance's text.");
}

bool before_lines(const struct anew *a, char *lines, size_t room, char *why)
{
    const struct dance_text *t = a->text;
    const struct frames of = { a->of.first + a->begins, a->of.last + a->begins };
    struct dance dances[MOST_DANCERS][OUTFITS] = { 0 };
    wchar_t folder[FILE_ROOM];
    if (!own_folder(a, folder, why)) return false;
    for (int i = 0; i < t->dancer_count; i++) for (int o = 0; o < a->dancers[i].outfits; o++) dances[i][o].file = a->dancers[i].dances[o].file;
    uint32_t checksum = checksum_of(a, dances);
    for (int at = of.first; at <= of.last;) {        /* what was changed before comes from where it came then, and all between from this dance */
        const struct changed_text *next = NULL;
        for (int k = 0; k < t->changed_count; k++) if (t->changed[k].frames.first >= at && t->changed[k].frames.last <= of.last && (!next || t->changed[k].frames.first < next->frames.first)) next = &t->changed[k];
        if (!put_line(lines, room, (struct frames){ at, next ? next->frames.first - 1 : of.last }, checksum, folder, why)) return false;
        if (next && !put_line(lines, room, next->frames, next->checksum, next->folder, why)) return false;
        at = next ? next->frames.last + 1 : of.last + 1;
    }
    return true;
}
