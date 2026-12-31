/* bring.c: brings frames of a clip that was made elsewhere for the same characters into a dance, in both outfits and in the stored movement, and leads the bodies over at both ends.
 * In:     the name of a section, or frames; a dance's text, and in data/ what it names; for each dancer her file of the earlier project, which holds the clip, that of her other
 *         outfit, and her movement as it was stored for it; how the clip is called, and which frame of the timeline its first one is
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and the dance's record
 * Test:   tests/2_bring/test_bring.c */
#include "anew.h"
#include "brought.h"
#include "dance_folder.h"
#include "free_frames.h"
#include "in_the_room.h"
#include "memory.h"
#include "said_words.h"
#include "stored.h"
#include "written_lines.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const wchar_t BEHIND[] = L", brought";        /* what its folder has behind the name of the section */
enum { COMES = 30 };                                 /* frames in which it comes, and goes, if it is not said: half a second, in which no joint has to go faster than in either movement */
enum { WORD_ROOM = 256, MOST_LEFT = 64 };            /* letters; names of bones that stay */

struct whose { const wchar_t *dancer, *files[OUTFITS], *movement; };    /* files, movement: NULL for none */
struct words { struct anew_words of_all; const wchar_t *clip, *leave; int comes, goes, begins; bool says_begins, in_the_room; int count; struct whose whose[MOST_DANCERS]; };

static struct anew all;
static struct earlier earlier[OUTFITS];
static struct brought brought[OUTFITS];
static struct skeleton names;                        /* of the first dancer: by hers the same bone is called the same with all of them */

static const wchar_t *or_none(const wchar_t *word) { return wcscmp(word, L"-") ? word : NULL; }
static bool whole_number(const wchar_t *word, int *to) { wchar_t *end; *to = (int)wcstol(word, &end, 10); return end != word && !*end; }

static bool take_word(struct words *w, int count, wchar_t **word, int *i)
{
    const wchar_t *said = word[*i];
    const int left = count - *i - 1;
    if (!wcscmp(said, L"--chest-in-the-room")) return w->in_the_room = true;
    if (!wcscmp(said, L"--of")) {
        enum { OF_ONE = 4 };                         /* she, her file, that of her other outfit, and her movement */
        if (left < OF_ONE || w->count == MOST_DANCERS) return false;
        w->whose[w->count++] = (struct whose){ word[*i + 1], { word[*i + 2], or_none(word[*i + 3]) }, or_none(word[*i + 4]) };
        *i += OF_ONE;
        return true;
    }
    int *number = !wcscmp(said, L"--begins") ? &w->begins : !wcscmp(said, L"--comes") ? &w->comes : !wcscmp(said, L"--goes") ? &w->goes : NULL;
    const wchar_t **name = !wcscmp(said, L"--clip") ? &w->clip : !wcscmp(said, L"--leave") ? &w->leave : NULL;
    if (!number && !name) return anew_take_word(&w->of_all, count, word, i);
    if (!left) return false;
    w->says_begins |= number == &w->begins;
    ++*i;
    if (name) *name = word[*i]; else return whole_number(word[*i], number);
    return true;
}

static bool narrow(const wchar_t *from, char to[WORD_ROOM], char *why) { return WideCharToMultiByte(CP_UTF8, 0, from, -1, to, WORD_ROOM, NULL, NULL) || refuse(why, "%ls is too long.", from); }

static struct leaves what_stays(char *said)          /* said: names parted by commas; stays as long as they are asked for */
{
    static char *bones[MOST_LEFT];
    struct leaves l = { 0, bones };
    char *rest = NULL;
    for (char *name = strtok_s(said, ",", &rest); name && l.count < MOST_LEFT; name = strtok_s(NULL, ",", &rest)) bones[l.count++] = name;
    return l;
}

/* ---- One dancer ---- */

/* A stored movement as rows, bone beside bone. */
static void rows_of(const struct skeleton *s, const struct moves *m, struct danced *d)
{
    danced_begin(d, s, m->frames);
    for (int b = 0; b < s->count; b++) {
        d->turned[b] = m->turns[b] != NULL;
        d->placed[b] = m->places[b] != NULL;
        for (int f = 0; f < m->frames; f++) { danced_at(d, f)[b].turn = turn_in(s, m, b, f); danced_at(d, f)[b].place = place_of(s, m, b, f); }
    }
}

/* from: the movement of the clip, whose turns of the back become others for the hips that the dance has */
static bool set_back(const wchar_t *here, const wchar_t *path, struct movement *from, int before, char *why)
{
    char because[REASON_ROOM];
    wchar_t figure[PATH_ROOM];
    struct stored stored;                            /* on whose skeleton both are */
    struct movement hers, clips;
    struct moves was, clip;
    struct danced goes, to;                          /* as in the clip; on the hips of the dance */
    const int first = all.of.first, count = all.of.last - first + 1;
    if (!all.text->stored_on[0]) return refuse(why, "the dance's text has no line \"stored-on\", so nobody knows how the back of a movement bends.");
    swprintf_s(figure, PATH_ROOM, L"%s/%s", all.data, all.text->stored_on);
    if (!stored_open(figure, &stored, because)) return refuse(why, "%ls: %s", figure, because);
    const struct skeleton *s = &stored.skeleton;
    if (!movement_open(here, s, &hers, because)) return refuse(why, "%ls: %s", here, because);
    if (!movement_open(path, s, &clips, because)) return refuse(why, "%ls: %s", path, because);
    movement_take(&hers, s, first, count, &was);
    movement_take(&clips, s, first - before, count, &clip);
    rows_of(s, &clip, &goes);
    danced_copy(&to, &goes, 0, count);
    for (int b = s->is[SPINE]; (b = s->parent[b]) >= 0;) for (int f = 0; was.turns[b] && f < count; f++) danced_at(&to, f)[b].turn = was.turns[b][f];
    bool *is_set = room_for(s->count, sizeof *is_set);
    chest_in_the_room(&goes, &to, is_set);
    for (int b = 0; b < s->count; b++) if (is_set[b]) for (int f = 0; f < count; f++) moves_turn(&clip, s, b)[f] = danced_at(&to, f)[b].turn;
    movement_put(&clips, s, first - before, &clip, is_set);
    movement_close(from);
    *from = clips;
    movement_close(&hers);
    moves_free(&was);
    moves_free(&clip);
    danced_free(&goes);
    danced_free(&to);
    free(is_set);
    stored_close(&stored);
    return true;
}

static bool bring_movement(int i, const wchar_t *path, const struct leaves *leaves, bool in_the_room, const struct way *way, int before, char *why)
{
    char because[REASON_ROOM];
    wchar_t here[PATH_ROOM];
    struct movement from;
    swprintf_s(here, PATH_ROOM, L"%s/%s/%hs.motion", all.data, all.text->movement, all.text->dancers[i].name);
    if (!all.text->movement[0]) return refuse(why, "the dance's text has no line \"movement\", so none can be brought.");
    if (!movement_read(here, &all.movements[i], because)) return refuse(why, "%ls: %s", here, because);
    if (!movement_read(path, &from, because)) return refuse(why, "%ls: %s", path, because);
    bool right = movement_has_same_bones(&all.movements[i], &from) || refuse(why, "%ls: it moves other bones than the movement of the dance.", path);
    right = right && (all.of.last - before < from.frames || refuse(why, "%ls: it has %d frames, and its frames %d to %d are asked for.", path, from.frames, all.of.first - before, all.of.last - before));
    right = right && (!in_the_room || set_back(here, path, &from, before, why));
    for (int k = 0; right && k < from.bone_count; k++) if (!leaves_it(leaves, movement_bone(&from, k))) movement_go_over(&all.movements[i], &from, k, all.of, before, way->share + 1);
    movement_close(&from);
    return right;
}

static bool bring_one(int i, const struct whose *whose, const struct clip_names *clip, const struct leaves *leaves, bool in_the_room, const struct way *way, int before, char *why)
{
    static const char *const SIDE[SIDES] = { "left", "right" };
    static const double SHORT = 0.005;               /* m that a foot may fall short without a word */
    struct dancer *d = &all.dancers[i];
    struct tracks tracks[OUTFITS];
    char because[REASON_ROOM];
    bool right = true;
    if (d->outfits > 1 && !whose->files[OUTFIT_MOONLIT]) return refuse(why, "%s has a dance in %s too, and no file of hers in it is named.", d->text->name, OUTFIT_NAMES[OUTFIT_MOONLIT]);
    for (int o = 0; right && o < d->outfits; o++) {
        right = earlier_open(whose->files[o], clip, o ? &earlier[0] : NULL, &earlier[o], because)
             && brought_begin(&brought[o], &d->characters[o], &d->dances[o], &earlier[o], &names, all.of, before, leaves, in_the_room, because);
        if (!right) refuse(why, "%ls: %s", whose->files[o], because);
    }
    for (int o = 0; right && o < d->outfits; o++) {
        struct way_told told[SIDES];
        brought_lead(&brought[o], way, told);
        printf("  %s, %s: %d of what moves her stay%s\n", d->text->name, OUTFIT_NAMES[o], brought[o].left, brought[o].left == 1 ? "s" : "");
        for (int side = 0; side < SIDES; side++) {
            if (told[side].steps) printf("    her %s foot goes over by %d step%s of its own\n", SIDE[side], told[side].steps, told[side].steps == 1 ? "" : "s");
            if (told[side].short_by > SHORT) printf("    HER %s FOOT " SAYS_TOO_SHORT " by up to %.1f cm\n", side ? "RIGHT" : "LEFT", told[side].short_by * 100);
        }
    }
    for (int o = 0; right && o < d->outfits; o++) {
        tracks_begin(&tracks[o], &d->dances[o], o + 1 < d->outfits ? &d->dances[o + 1] : NULL);
        brought_store(&brought[o], way, &tracks[o]);
    }
    for (int o = d->outfits - 1; right && o >= 0; o--) tracks_settle(&tracks[o]);
    for (int o = d->outfits - 1; o >= 0; o--) earlier_close(&earlier[o]);
    return right && (!whose->movement || bring_movement(i, whose->movement, leaves, in_the_room, way, before, why));
}

/* ---- All of them ---- */

static bool are_free(char *why)
{
    bool *is_free = free_frames(all.text, (int)all.dancers[0].dances[0].clip.frames);
    int f = all.of.first;
    while (f <= all.of.last && is_free[f]) f++;
    free(is_free);
    return f > all.of.last || refuse(why, "frame %d is accepted, and stays as it is.", f + all.begins);
}

/* What was done to these frames before is gone from them, and so from the record. */
static bool forget_lines(char *why)
{
    wchar_t path[PATH_ROOM], record[MAX_PATH];
    dance_record_name(all.dance, record);
    swprintf_s(path, PATH_ROOM, L"%s\\%s", all.into, record);
    return written_put(path, (struct frames){ all.of.first + all.begins, all.of.last + all.begins }, WRITES_MADE, "", why);
}

static bool run(const struct words *w, char *why)
{
    static char clip[WORD_ROOM], stays[WORD_ROOM];
    struct way way;
    bool right = true;
    int who[MOST_DANCERS];
    if (!anew_open(&all, &w->of_all, BEHIND, why) || !are_free(why) || !narrow(w->clip, clip, why) || !narrow(w->leave ? w->leave : L"", stays, why)) return false;
    if (!skeleton_open(&all.dancers[0].characters[0], NULL, &names, why)) return false;
    const struct leaves leaves = what_stays(stays);
    const struct clip_names wanted = { clip, NULL };
    const int count = all.of.last - all.of.first + 1;
    if (w->comes < SHORTEST_WAY || w->goes < SHORTEST_WAY || w->comes + w->goes > count) return refuse(why, "it has to come and to go in %d frames or more each, and both ways have to fit into the %d that are asked for.", SHORTEST_WAY, count);
    for (int k = 0; k < w->count; k++) {
        char name[WORD_ROOM];
        if (!narrow(w->whose[k].dancer, name, why)) return false;
        if ((who[k] = dance_changes_dancer(all.text, name)) < 0) return refuse(why, "%s is no dancer of this dance.", name);
        for (int j = 0; j < k; j++) if (who[j] == who[k]) return refuse(why, "%s is named twice.", name);
    }
    way_begin(&way, count + 2, w->comes, w->goes);
    printf(SAYS_WHICH_FRAMES ", as frames %d to %d of the clip whose name ends in %s\n", all.section, all.of.first + all.begins, all.of.last + all.begins, all.of.first + all.begins - w->begins, all.of.last + all.begins - w->begins, clip);
    for (int k = 0; right && k < w->count; k++) right = bring_one(who[k], &w->whose[k], &wanted, &leaves, w->in_the_room, &way, w->begins - all.begins, why);
    way_end(&way);
    for (int f = all.of.first; f <= all.of.last; f++) all.chest_done[f] = false;    /* it has the chest of before, and elbows that may go out for it */
    all.changed = "";
    return right && anew_keep(&all, why) && forget_lines(why);
}

int wmain(int count, wchar_t **word)
{
    struct words w = { .comes = COMES, .goes = COMES };
    char why[REASON_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) right = take_word(&w, count, word, &i);
    if (!right || !w.of_all.section || !w.clip || !w.says_begins || !w.count) {
        printf("bring --clip <ending of its name> --begins <frame of the timeline that its first one is> --of <dancer> <her file of the earlier project> <that of her other outfit, or -> <her .motion for it, or -> [--of ...]\n"
               "      [--leave <bones that stay, with commas>] [--chest-in-the-room] [--comes %d] [--goes %d] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\n"
               "What is not said is put into data\\8_carried_over\\<section>, brought\n", COMES, COMES);
        return 1;
    }
    right = run(&w, why);
    printf("%s\n", right ? "The section is brought." : why);
    return !right;                                   /* what is open goes with the program */
}
