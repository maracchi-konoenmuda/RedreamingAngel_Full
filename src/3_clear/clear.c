/* clear.c: keeps the dancers' arms out of their clothes and bodies in a section of a dance: where one is too deep, shoulder, elbow and wrist give way.
 *          If it is asked for, their chests go along with the dance too.
 * In:     the name of a section; a dance's text, and in data/ what it names: characters and dances
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them
 * Test:   tests/3_clear/test_clear.c
 *         What only the chest needs is tested by tests/3_clear/test_chest.c. */
#include "arms.h"
#include "even.h"
#include "goes_along.h"
#include "keep.h"
#include "memory.h"
#include "place.h"
#include "result.h"
#include <windows.h>
#include <limits.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { AT_THE_EDGE = 24 };                       /* frames; so near to where the section begins or ends an arm can give way in part only */
static const wchar_t FOLDER[] = L"8_carried_over", CLEARED[] = L", cleared";
static const char *const SIDE[SIDES] = { "left", "right" }, *const OUTFIT[OUTFITS] = { "default outfit", "Moonlit" };

struct dancer {
    const struct dancer_text *text;
    int outfits;
    struct character characters[OUTFITS];
    struct dance dances[OUTFITS];
    struct worn worn[OUTFITS];
};
static struct dancer dancers[MOST_DANCERS];

/* ---- What it begins with ---- */

static bool open_one(const wchar_t *data, const wchar_t *file, const wchar_t *dance, struct dancer *d, int outfit, char *why)
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM];
    struct character *her = &d->characters[outfit];
    swprintf_s(path, PATH_ROOM, L"%s/%s", data, file);
    if (!(outfit ? character_open_outfit(path, &d->characters[0], her, because) : character_open(path, her, because))) return refuse(why, "%ls: %s", path, because);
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
static bool wear_all(struct dancer *d, struct frames of, char *why)
{
    char because[REASON_ROOM];
    for (int o = 0; o < d->outfits; o++) {
        struct dance *borrows = o + 1 < d->outfits ? &d->dances[o + 1] : NULL;
        if (!worn_begin(&d->worn[o], &d->characters[o], &d->dances[o], borrows, (struct spot){ d->text->mark_x, d->text->mark_z, 0 }, of, because)) return refuse(why, "%s, %s: %s", d->text->name, OUTFIT[o], because);
    }
    return true;
}
static void close_dancer(struct dancer *d)
{
    for (int o = d->outfits - 1; o >= 0; o--) { worn_end(&d->worn[o]); dance_file_close(&d->dances[o]); character_close(&d->characters[o]); }
}

/* ---- What an arm is to keep to ---- */

static struct arm_asked ask_begin(int count) { return (struct arm_asked){ room_for(count, sizeof(double)), room_for(count, sizeof(struct vec)), room_for(count, sizeof(bool)) }; }
static void ask_end(struct arm_asked *a) { free(a->held); free(a->free); free(a->alone); }

/* One frame before the section and one behind it are looked at too, but left alone. Where two hold hands, both arms would have to give way together; so they are left as they are. */
static struct frames looked_at(struct frames of, int frames) { return (struct frames){ max(of.first - 1, 0), min(of.last + 1, frames - 1) }; }
static void ask(const struct dance_text *t, int dancer, int side, struct frames section, int begins, struct arm_asked *a)    /* section: in frames of the dance */
{
    const struct worn *w = &dancers[dancer].worn[0];
    struct pose built;
    static const struct clip NOTHING_MOVES = { .rate = 1, .length = 1 };
    if (!pose_create(w->her, &built)) stop_for_memory();
    pose_take(w->her, &NOTHING_MOVES, 0, &built);
    struct quat as_built = back(worn_round(w->her, &built, w->pelvis));
    pose_free(&built);
    for (int i = 0; i < w->count; i++) {
        int f = w->first + i + begins;
        a->alone[i] = w->first + i < section.first || w->first + i > section.last;
        for (int k = 0; k < t->hold_count; k++) if (f >= t->holds[k].first && f <= t->holds[k].last) a->alone[i] = true;
        for (int k = 0; k < t->reach_count; k++) {
            const struct reach_text *r = &t->reaches[k];
            double there = touch_there(r->frames, f);
            if (r->dancer == dancer && r->side == side && r->what == REACHES_HAND && there > 0) a->alone[i] = true;
            if (r->what == REACHES_HAND && r->other == dancer && r->other_side == side && there > 0) a->alone[i] = true;
            if (r->what == REACHES_HAND || r->dancer != dancer || r->side != side || there <= a->held[i]) continue;
            a->held[i] = there;
            a->free[i] = r->what == REACHES_HIP ? turn_vec(as_built, touch_out(REACHES_HIP, side)) : (struct vec){ 0 };
        }
    }
}

/* ---- What it says ---- */

static void tell_gave(const char *who, int side, const struct gave *g, int begins)
{
    printf("  %s's %s arm gives way from %d to %d: %.1f cm deep before and %.1f now; the shoulder turns by up to %.0f degrees, the elbow by %.0f, the wrist by %.0f, and at most by %.1f from one frame to the next", who, SIDE[side],
           g->of.first + begins, g->of.last + begins, g->was_deep * 100, g->is_deep * 100, g->shoulder * DEGREES, g->elbow * DEGREES, g->wrist * DEGREES, g->quickest * DEGREES);
    if (g->palm_off > 0) printf("; the hand stays within %.2f mm of what it touches", g->palm_off * 1000);
    printf("\n");
}

static int tell_left(const struct dancer *d, int side, const struct arm_asked *a, struct frames of, int begins)    /* how many runs of frames are too deep still */
{
    int runs = 0, count = d->worn[0].count;
    bool *there = room_for(count, sizeof *there);
    for (int o = 0; o < d->outfits; o++) {
        struct run run = { 0 };
        const double *deep = d->worn[o].deep[side];
        for (int f = 0; f < count; f++) there[f] = deep[f] > ARM_MAY_BE_IN / 1000.0 && f + d->worn[0].first >= of.first && f + d->worn[0].first <= of.last;
        while (next_run(there, count, &run)) {
            double most = 0;
            bool alone = false;
            for (int f = run.first; f < run.after; f++) { most = fmax(most, deep[f]); alone |= a->alone[f]; }
            printf("  STILL TOO DEEP: %s's %s arm, %s, is up to %.1f cm deep from %d to %d%s\n", d->text->name, SIDE[side], OUTFIT[o], most * 100, run.first + begins, run.after - 1 + begins,
                   alone ? ": that hand is in another's" : run.first < AT_THE_EDGE || run.after > count - AT_THE_EDGE ? ": it goes on so beyond the section, and would have to jump; say --frames, with frames on both sides of there" : "");
            runs++;
        }
    }
    free(there);
    return runs;
}

/* ---- A section ---- */

static void clear(const struct dance_text *text, struct frames of, int begins)    /* of: in frames of the dance; begins: which of the timeline its first is */
{
    int gave_way = 0, left = 0;
    for (int i = 0; i < text->dancer_count; i++) for (int side = 0; side < SIDES; side++) {
        struct dancer *d = &dancers[i];
        int from = d->worn[0].first + begins;
        struct arm_asked asked = ask_begin(d->worn[0].count);
        struct gave *gave;
        ask(text, i, side, of, begins, &asked);
        int count = arms_clear(d->worn, d->outfits, side, &asked, &gave);
        for (int k = 0; k < count; k++) tell_gave(d->text->name, side, &gave[k], from);
        gave_way += count;
        left += tell_left(d, side, &asked, of, from);
        free(gave);
        ask_end(&asked);
    }
    if (!gave_way) printf(left ? "  no arm is changed\n" : "  no arm is too deep in clothes or body, and none is changed\n");
}

/* ---- Her chest ---- */

static void tell_chest(const char *who, const char *outfit, const struct went_along *w)
{
    printf("  %s's chest, %s, lags behind and gives way: set back by up to %.1f cm, turned inwards by up to %.0f degrees on the left and %.0f on the right; the elbows go out by up to %.0f and %.0f degrees\n",
           who, outfit, w->set_back * 100, w->turned[LEFT] * DEGREES, w->turned[RIGHT] * DEGREES, w->elbow[LEFT] * DEGREES, w->elbow[RIGHT] * DEGREES);
}

static bool open_clips(const wchar_t *data, const wchar_t *file, const struct own_clips *defaults, struct own_clips *own, char *why)
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM];
    swprintf_s(path, PATH_ROOM, L"%s/%s", data, file);
    return own_clips_open(path, defaults, own, because) || refuse(why, "%ls: %s", path, because);
}

/* Of each who says where her own clips are. Her elbows may go out, so all is measured anew afterwards. */
static bool chests_go_along(const wchar_t *data, const struct dance_text *text, struct frames of, int begins, char *why)
{
    bool any = false, right = true;
    for (int i = 0; right && i < text->dancer_count; i++) {
        struct dancer *d = &dancers[i];
        struct own_clips own[OUTFITS] = { 0 };
        if (!d->text->clips[OUTFIT_DEFAULT][0]) continue;
        for (int o = 0; right && o < d->outfits; o++) {
            struct worn *w = &d->worn[o];
            struct went_along went;
            char because[REASON_ROOM];
            if (!d->text->clips[o][0]) break;
            right = open_clips(data, d->text->clips[o], o ? &own[0] : NULL, &own[o], why);
            if (!right) break;
            if (!chest_goes_along(w, &own[o], of.first - w->first, of.last - of.first + 1, &went, because)) { right = refuse(why, "%s, %s: %s", d->text->name, OUTFIT[o], because); break; }
            tell_chest(d->text->name, OUTFIT[o], &went);
            any = true;
        }
        for (int o = OUTFITS - 1; o >= 0; o--) own_clips_close(&own[o]);
        for (int side = 0; right && side < SIDES; side++) {
            struct arm_asked asked = ask_begin(d->worn[0].count);
            ask(text, i, side, of, begins, &asked);
            for (int o = 0; o < d->outfits; o++) worn_measure(&d->worn[o], side, 0, d->worn[o].count, NULL);
            tell_left(d, side, &asked, of, d->worn[0].first + begins);
            ask_end(&asked);
        }
    }
    return right && (any || refuse(why, "the dance's text has no line \"clips\" for any dancer, and --chest needs one."));
}

static bool keep_dances(const wchar_t *folder, const struct dance_text *text, char *why)
{
    for (int i = 0; i < text->dancer_count; i++) for (int o = dancers[i].outfits - 1; o >= 0; o--) tracks_settle(&dancers[i].worn[o].tracks);
    for (int i = 0; i < text->dancer_count; i++) for (int o = 0; o < dancers[i].outfits; o++) {
        wchar_t path[PATH_ROOM], name[NAME_OF_DANCE];
        keep_name(name, dancers[i].text->name, o);
        swprintf_s(path, PATH_ROOM, L"%s\\%s", folder, name);
        if (!keep_dance(path, &dancers[i].characters[o], &dancers[i].dances[o], NULL, why)) return false;
    }
    return true;
}

/* The movement as it is stored goes along as it is, so that the folder holds all of this dance. */
static bool keep_movement(const wchar_t *data, const wchar_t *folder, const struct dance_text *text, char *why)
{
    for (int i = 0; i < text->dancer_count && text->movement[0]; i++) {
        wchar_t from[PATH_ROOM], to[PATH_ROOM];
        swprintf_s(from, PATH_ROOM, L"%s\\%s\\%hs.motion", data, text->movement, text->dancers[i].name);
        swprintf_s(to, PATH_ROOM, L"%s\\%hs.motion", folder, text->dancers[i].name);
        if (!CopyFileW(from, to, TRUE)) return refuse(why, "%ls cannot be copied (error %lu).", from, GetLastError());
    }
    return true;
}

struct words { const wchar_t *data, *dance, *into, *frames, *section; bool chest; };

static bool run(const struct words *w, char *why)
{
    wchar_t data[MAX_PATH], dance[MAX_PATH], into[MAX_PATH], part[PATH_ROOM], named[PATH_ROOM], path[PATH_ROOM], asked_into[PATH_ROOM];
    char section[4 * TEXT_ROOM], because[REASON_ROOM];
    struct frames of;
    if (!(w->data ? result_path(w->data, data, why) : place_beside(L"data", data, why)) || !(w->dance ? result_path(w->dance, dance, why) : place_of_dance(dance, why))) return false;
    const struct dance_text *text = dance_text_open(dance, because);
    if (!text) return refuse(why, "%ls: %s", dance, because);
    if (!WideCharToMultiByte(CP_UTF8, 0, w->section, -1, section, sizeof section, NULL, NULL)) return refuse(why, "the name of the section is too long.");
    if (!result_frames(text, section, w->frames, &of, why)) return false;
    int nth = dance_text_section(text, section), begins = dance_text_frame(text->begins);
    const char *name = nth < 0 ? section : text->sections[nth].name;
    swprintf_s(asked_into, PATH_ROOM, L"%s\\%s\\%hs%s", data, FOLDER, name, CLEARED);
    if (!result_path(w->into ? w->into : asked_into, into, why) || !result_named(data, into, named, why)) return false;
    if (result_is_there(into)) return refuse(why, "%ls is there already, and nothing is written over. Choose another folder by --into.", into);

    bool right = true;
    for (int i = 0; right && i < text->dancer_count; i++) {
        dancers[i].text = &text->dancers[i];
        right = open_dancer(data, &dancers[i], why);
        if (right && !i) {    /* how long the dance is only its files say */
            int last = (int)dancers[i].dances[0].clip.frames - 1;
            of = (struct frames){ max(of.first - begins, 0), of.last == INT_MAX ? last : min(of.last - begins, last) };
            if (of.first > of.last) right = refuse(why, "the dance is over before these frames.");
        }
        right = right && ((int)dancers[i].dances[0].clip.frames > of.last || refuse(why, "the dance of %s is shorter than that of the others.", text->dancers[i].name)) && wear_all(&dancers[i], looked_at(of, (int)dancers[i].dances[0].clip.frames), why);
    }
    if (right) {
        printf("%s: frames %d to %d\n", name, of.first + begins, of.last + begins);
        clear(text, of, begins);
        right = !w->chest || chests_go_along(data, text, of, begins, why);
    }
    if (right) {
        const wchar_t *file = wcsrchr(dance, L'\\');
        swprintf_s(part, PATH_ROOM, L"%s.part", into);
        swprintf_s(path, PATH_ROOM, L"%s%s", part, file ? file : dance);
        right = result_begin(into, part, why) && keep_dances(part, text, why) && keep_movement(data, part, text, why) && keep_text(path, dance, text, named, text->movement[0] != 0, why) && file_name_it(part, into, why);
        if (right) printf("It is in %ls\nTo see it: build\\RedreamingAngel.exe --dance \"%ls%ls\"\n", into, into, file ? file : dance);
    }
    for (int i = 0; i < text->dancer_count; i++) close_dancer(&dancers[i]);
    return right;
}

int wmain(int count, wchar_t **word)
{
    struct words w = { 0 };
    char why[REASON_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--data") ? &w.data : !wcscmp(word[i], L"--dance") ? &w.dance : !wcscmp(word[i], L"--into") ? &w.into : !wcscmp(word[i], L"--frames") ? &w.frames : NULL;
        if (!wcscmp(word[i], L"--chest")) w.chest = true;
        else if (option) { if (i + 1 < count) *option = word[++i]; else right = false; }
        else if (!w.section && wcsncmp(word[i], L"--", 2)) w.section = word[i];
        else right = false;
    }
    if (!right || !w.section) {
        printf("clear [--chest] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\nWhat is not said is put into data\\8_carried_over\\<section>, cleared\n");
        return 1;
    }
    right = run(&w, why);
    printf("%s\n", right ? "The section is cleared." : why);
    return !right;
}
