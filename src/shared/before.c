/* before.c: the dance as it was before some frames of it were changed or made anew, so that whatever is done to them begins there, and is never laid on itself.
 * In:     a dance's text, whose lines "changed" and "made" name the folders of the dance before; a dance that is open
 * Out:    from which dance each frame comes; the same dance with the frames of that before; and the lines for the text of what comes out
 * Test:   tests/2_change/test_change.c
 *         What goes by the lines "made" is tested by tests/8_make/test_make_again.c. */
#include "before.h"
#include "dance_folder.h"
#include "memory.h"
#include "written_lines.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Where a dance lies, and which one it is ---- */

/* One number that is another as soon as any of the files is, as Fowler, Noll and Vo have it. */
static const uint32_t SUM_BEGINS = 2166136261u;
static uint32_t sum_with(uint32_t sum, uint32_t own)
{
    for (int k = 0; k < 4; k++) sum = (sum ^ (own >> 8 * k & 255)) * 16777619u;
    return sum;
}

static int outfits_of(const struct dancer_text *d) { return d->outfit ? OUTFITS : 1; }

/* The checksum of a dance is that of what its files say in their heads; whoever opens them sees whether they are right. */
static bool sum_dances(const struct dance_text *t, const wchar_t *data, const wchar_t *folder, uint32_t *sum, char *why)
{
    *sum = SUM_BEGINS;
    for (int i = 0; i < t->dancer_count; i++) for (int o = 0; o < outfits_of(&t->dancers[i]); o++) {
        struct file_head head = { 0 };
        wchar_t path[PATH_ROOM], name[NAME_OF_DANCE];
        keep_name(name, t->dancers[i].name, o);
        swprintf_s(path, PATH_ROOM, L"%s/%s/%s", data, folder, name);
        if (!file_begins(path, &head, sizeof head)) return refuse(why, "%ls is not there, or cannot be read.", path);
        *sum = sum_with(*sum, head.checksum);
    }
    return true;
}

static bool sum_movement(const struct dance_text *t, const wchar_t *data, const wchar_t *folder, uint32_t *sum, char *why)
{
    *sum = SUM_BEGINS;
    for (int i = 0; i < t->dancer_count && folder[0]; i++) {
        struct movement m;
        wchar_t path[PATH_ROOM];
        char because[REASON_ROOM];
        swprintf_s(path, PATH_ROOM, L"%s/%s/%hs.motion", data, folder, t->dancers[i].name);
        if (!movement_read(path, &m, because)) return refuse(why, "%ls: %s", path, because);
        *sum = sum_with(*sum, file_checksum(m.bytes, m.size));
        movement_close(&m);
    }
    return true;
}

/* The one folder in which all of these dances lie, by the names that every step gives them; so another folder with the same names can be said in its place. */
static bool own_folder(const struct dance_text *t, wchar_t folder[FILE_ROOM], char *why)
{
    folder[0] = 0;
    for (int i = 0; i < t->dancer_count; i++) for (int o = 0; o < outfits_of(&t->dancers[i]); o++) {
        const struct dancer_text *d = &t->dancers[i];
        const wchar_t *file = o ? d->outfit_dance : d->dance, *name = max(wcsrchr(file, L'/'), wcsrchr(file, L'\\'));
        wchar_t needed[NAME_OF_DANCE], in[FILE_ROOM];
        keep_name(needed, d->name, o);
        wcsncpy_s(in, FILE_ROOM, file, name ? name - file : 0);
        if (!name || _wcsicmp(name + 1, needed) || (folder[0] && wcscmp(folder, in))) return refuse(why, "the dances have to lie in one folder and be called as every step calls them, %ls and so on, so that the dance as it is now can be found again.", needed);
        wcscpy_s(folder, FILE_ROOM, in);
    }
    return true;
}

static bool same_place(const struct lies_at *a, const struct lies_at *b) { return a->checksum == b->checksum && !wcscmp(a->folder, b->folder); }

/* ---- Where each frame comes from ---- */

static bool meet(struct frames a, struct frames b) { return a.first <= b.last && a.last >= b.first; }

/* The piece that begins at a frame. What was made anew comes from where it came then, whatever was done to it since; what was only changed, from the dance before the changes. */
static struct piece piece_at(const struct dance_text *t, const struct piece *there, int at, int last, enum before_what what)
{
    struct piece p = *there;
    p.frames = (struct frames){ at, last };
    for (int k = 0; what == BEFORE_MAKING && k < t->made_count; k++) {
        struct frames f = t->made[k].frames;
        if (f.first <= at && f.last >= at) return (struct piece){ { at, min(last, f.last) }, false, t->made[k].dance, t->made[k].movement };
        if (f.first > at) p.frames.last = min(p.frames.last, f.first - 1);
    }
    for (int k = 0; k < t->changed_count; k++) {
        struct frames f = t->changed[k].frames;
        if (f.first <= at && f.last >= at) { p.frames.last = min(p.frames.last, f.last); p.is_there = false; p.dance = t->changed[k].dance; return p; }
        if (f.first > at) p.frames.last = min(p.frames.last, f.first - 1);
    }
    return p;
}

bool before_find(const struct dance_text *t, const wchar_t *data, struct frames of, enum before_what what, struct pieces *pieces, char *why)
{
    struct piece there = { .is_there = true };
    int first = pieces->count;
    bool asks_there = false;
    for (int k = 0; k < t->changed_count; k++) {
        struct frames f = t->changed[k].frames;
        if (meet(f, of) && (f.first < of.first || f.last > of.last))
            return refuse(why, "frames %d to %d hold changes already, and these can only be made anew together: ask for the section, or by --frames for %d-%d or more.", f.first, f.last, min(f.first, of.first), max(f.last, of.last));
    }
    for (int at = of.first; at <= of.last; at = pieces->of[pieces->count - 1].frames.last + 1) {
        pieces->of = more_room(pieces->of, pieces->count, sizeof *pieces->of);
        pieces->of[pieces->count++] = piece_at(t, &there, at, of.last, what);
        asks_there |= pieces->of[pieces->count - 1].is_there || what == BEFORE_MAKING;    /* a change leaves the movement as it is, so that this always counts */
    }
    if (!asks_there) return true;
    if (!own_folder(t, there.dance.folder, why) || !sum_dances(t, data, there.dance.folder, &there.dance.checksum, why)) return false;
    wcscpy_s(there.movement.folder, FILE_ROOM, t->movement);
    if (what == BEFORE_MAKING && !sum_movement(t, data, t->movement, &there.movement.checksum, why)) return false;
    for (int i = first; i < pieces->count; i++) {
        struct piece *p = &pieces->of[i];
        if (p->is_there) p->dance = there.dance;
        bool made = false;
        for (int k = 0; what == BEFORE_MAKING && k < t->made_count; k++) made |= meet(t->made[k].frames, p->frames);
        if (!made) p->movement = there.movement;
    }
    return true;
}

/* ---- Put back ---- */

static const char TAKE_IT_AS_IT_IS[] = "Begin with a dance as it was before them; or, if this one as it is counts as the beginning from now on, take the line that names that folder out of its text.";

static bool open_before(const struct anew *a, const struct lies_at *from, struct dance dances[MOST_DANCERS][OUTFITS], char *why)
{
    uint32_t sum;
    char because[REASON_ROOM];
    if (!sum_dances(a->text, a->data, from->folder, &sum, because)) return refuse(why, "the dance before these frames were changed or made anew is gone, and nothing is ever laid on itself: %s %s", because, TAKE_IT_AS_IT_IS);
    if (sum != from->checksum) return refuse(why, "the dance in %ls is no longer the one that these frames were made from, and nothing is ever laid on itself. %s", from->folder, TAKE_IT_AS_IT_IS);
    for (int i = 0; i < a->text->dancer_count; i++) for (int o = 0; o < a->dancers[i].outfits; o++) {
        wchar_t path[PATH_ROOM], name[NAME_OF_DANCE];
        keep_name(name, a->text->dancers[i].name, o);
        swprintf_s(path, PATH_ROOM, L"%s/%s/%s", a->data, from->folder, name);
        if (!dance_file_open(path, &a->dancers[i].characters[o], o ? &dances[i][0] : NULL, &dances[i][o], because)) return refuse(why, "the dance before cannot be used: %ls: %s", path, because);
        if (dances[i][o].clip.frames != a->dancers[i].dances[o].clip.frames) return refuse(why, "%ls is not as long as the dance that is to be made anew.", path);
    }
    return true;
}
static void close_dances(const struct anew *a, struct dance dances[MOST_DANCERS][OUTFITS])
{
    for (int i = 0; i < a->text->dancer_count; i++) for (int o = OUTFITS - 1; o >= 0; o--) if (dances[i][o].file) dance_file_close(&dances[i][o]);
}

static const float *key_at(const struct track *t, int f) { return t->keys + (t->head.keys == 1 ? 0 : f * (size_t)track_numbers(t->head.moves)); }

/* The first frame that nobody may touch and that would be another one; -1 if there is none. A shape that a face does not have is nothing there. */
static int accepted_and_other(const struct clip *now, const struct clip *was, struct frames of, const bool *is_free)
{
    static const float NOTHING[4] = { 0 };
    for (int f = of.first; is_free && f <= of.last; f++) {
        if (is_free[f]) continue;
        for (int back = 0; back < 2; back++) {               /* all that was, and then what is and was not */
            const struct clip *a = back ? now : was, *b = back ? was : now;
            for (uint32_t i = a->borrowed; i < a->track_count; i++) {
                const struct track *one = &a->tracks[i];
                uint32_t k = track_of(b, (int)one->head.target, one->head.moves);
                const float *other = k < b->track_count ? key_at(&b->tracks[k], f) : one->head.moves == TRACK_SHAPE ? NOTHING : NULL;
                if (other && memcmp(key_at(one, f), other, track_numbers(one->head.moves) * sizeof *other)) return f;
            }
        }
    }
    return -1;
}

static void put_back(struct tracks *t, const struct clip *was, struct frames of)    /* in frames of the dance */
{
    const struct clip *now = &t->dance->clip;
    tracks_shapes_of(t, was, of.first, of.last);
    for (uint32_t i = was->borrowed; i < was->track_count; i++) {
        const struct track *from = &was->tracks[i];
        const int target = (int)from->head.target;
        const size_t each = track_numbers(from->head.moves);
        uint32_t k = track_of(now, target, from->head.moves);
        if (k == now->track_count) continue;
        const struct track *to = &now->tracks[k];
        bool differs = false;
        for (int f = of.first; f <= of.last && !differs; f++) differs = memcmp(key_at(from, f), key_at(to, f), each * sizeof *from->keys) != 0;
        if (from->head.keys == 1 && to->head.keys != 1) tracks_stood(t, target, from->head.moves, from->keys);
        if (!differs) continue;
        float *keys = tracks_keys(t, target, from->head.moves);
        for (int f = of.first; f <= of.last; f++) memcpy(keys + f * each, key_at(from, f), each * sizeof *keys);
    }
}

/* The movement as it is stored is changed by carrying over alone. */
static bool put_movement_back(struct anew *a, const struct pieces *pieces, const struct lies_at *from, char *why)
{
    uint32_t sum;
    char because[REASON_ROOM];
    if (!sum_movement(a->text, a->data, from->folder, &sum, because)) return refuse(why, "the movement before these frames were made anew is gone, and nothing is ever laid on itself: %s %s", because, TAKE_IT_AS_IT_IS);
    if (sum != from->checksum) return refuse(why, "the movement in %ls is no longer the one that these frames were made from, and nothing is ever laid on itself. %s", from->folder, TAKE_IT_AS_IT_IS);
    for (int i = 0; i < a->text->dancer_count; i++) {
        struct movement was;
        wchar_t path[PATH_ROOM];
        swprintf_s(path, PATH_ROOM, L"%s/%s/%hs.motion", a->data, a->text->movement, a->text->dancers[i].name);
        if (!a->movements[i].bytes && !movement_read(path, &a->movements[i], because)) return refuse(why, "%ls: %s", path, because);
        swprintf_s(path, PATH_ROOM, L"%s/%s/%hs.motion", a->data, from->folder, a->text->dancers[i].name);
        if (!movement_read(path, &was, because)) return refuse(why, "%ls: %s", path, because);
        bool right = movement_is_like(&was, &a->movements[i]) || refuse(why, "%ls has other bones or another length than the movement that is to be made anew.", path);
        for (int k = 0; right && k < pieces->count; k++) if (!pieces->of[k].is_there && same_place(&pieces->of[k].movement, from)) movement_copy(&a->movements[i], &was, pieces->of[k].frames.first - a->begins, pieces->of[k].frames.last - a->begins);
        movement_close(&was);
        if (!right) return false;
    }
    return true;
}

bool before_put_back(struct anew *a, struct tracks tracks[MOST_DANCERS][OUTFITS], const struct pieces *pieces, const bool *is_free, char *why)
{
    bool right = true;
    for (int k = 0; right && k < pieces->count; k++) {
        const struct piece *p = &pieces->of[k];
        struct dance dances[MOST_DANCERS][OUTFITS] = { 0 };
        bool dance_done = false, movement_done = !wcscmp(p->movement.folder, a->text->movement);
        for (int j = 0; j < k; j++) if (!pieces->of[j].is_there) { dance_done |= same_place(&pieces->of[j].dance, &p->dance); movement_done |= same_place(&pieces->of[j].movement, &p->movement); }
        if (p->is_there) continue;
        right = dance_done || open_before(a, &p->dance, dances, why);
        for (int n = k; right && !dance_done && n < pieces->count; n++) {    /* all that come from there at once */
            const struct piece *other = &pieces->of[n];
            const struct frames f = { other->frames.first - a->begins, other->frames.last - a->begins };
            wchar_t text[PATH_ROOM], named[PATH_ROOM], record[MAX_PATH];
            if (other->is_there || !same_place(&other->dance, &p->dance)) continue;
            for (int i = 0; i < a->text->dancer_count; i++) for (int o = 0; right && o < a->dancers[i].outfits; o++) {
                int kept = accepted_and_other(&a->dancers[i].dances[o].clip, &dances[i][o].clip, f, is_free);
                if (kept < 0) put_back(&tracks[i][o], &dances[i][o].clip, f);
                else right = refuse(why, "frames %d to %d were changed or made anew, and frame %d is accepted by now: they stay as they are, unless --also-accepted is said to change.exe.", other->frames.first, other->frames.last, kept + a->begins);
            }
            dance_record_name(a->dance, record);
            swprintf_s(named, PATH_ROOM, L"%s\\%s\\%s", a->data, p->dance.folder, record);
            if (result_is_there(named)) wcscpy_s(text, PATH_ROOM, named); else result_beside(text, named, L".txt");    /* a dance that was made before they were code */
            written_chests_in(text, other->frames.first, f.last - f.first + 1, a->chest_done + f.first);
        }
        close_dances(a, dances);
        right = right && (movement_done || !p->movement.folder[0] || put_movement_back(a, pieces, &p->movement, why));
    }
    return right;
}

bool before_lines(const struct pieces *pieces, enum before_what what, char *lines, size_t room, char *why)
{
    for (int i = 0; i < pieces->count; i++) {
        const struct piece *p = &pieces->of[i];
        if (!(what == BEFORE_CHANGES ? written_changed(lines, room, p->frames, &p->dance) : written_made(lines, room, p->frames, &p->dance, &p->movement)))
            return refuse(why, "there are too many stretches of frames for a dance's text.");
    }
    return true;
}
