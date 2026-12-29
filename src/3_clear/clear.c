/* clear.c: keeps the dancers' arms out of their clothes and bodies in a section of a dance: where one is too deep, shoulder, elbow and wrist give way.
 *          If it is asked for, their chests go along with the dance too.
 * In:     the name of a section; a dance's text, and in data/ what it names: characters and dances
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them
 * Test:   tests/3_clear/test_clear.c
 *         What only the chest needs is tested by tests/3_clear/test_chest.c. */
#include "agreed.h"
#include "anew.h"
#include "arms.h"
#include "even.h"
#include "goes_along.h"
#include "memory.h"
#include "said_words.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const wchar_t CLEARED[] = L", cleared";                /* what its folder has behind the name of the section */
static const char *const SIDE[SIDES] = { "left", "right" };

static struct anew all;
static struct worn worns[MOST_DANCERS][OUTFITS];

static bool wear_all(int dancer, struct frames of, char *why)
{
    char because[REASON_ROOM];
    struct dancer *d = &all.dancers[dancer];
    for (int o = 0; o < d->outfits; o++) {
        struct dance *borrows = o + 1 < d->outfits ? &d->dances[o + 1] : NULL;
        if (!worn_begin(&worns[dancer][o], &d->characters[o], &d->dances[o], borrows, (struct spot){ d->text->mark_x, d->text->mark_z, 0 }, of, because)) return refuse(why, "%s, %s: %s", d->text->name, OUTFIT_NAMES[o], because);
    }
    for (int o = 0; o < d->outfits; o++) worns[dancer][o].chest_gives = d->text->chest_gives;
    return true;
}

/* ---- What an arm is to keep to ---- */

static struct arm_asked ask_begin(int count) { return (struct arm_asked){ room_for(count, sizeof(double)), room_for(count, sizeof(struct vec)), room_for(count, sizeof(bool)) }; }
static void ask_end(struct arm_asked *a) { free(a->held); free(a->free); free(a->alone); }

/* One frame before the section and one behind it are looked at too, but left alone. Where two hold hands, both arms would have to give way together; so they are left as they are. On its way to that hand and back an arm goes by itself. */
static struct frames looked_at(struct frames of, int frames) { return (struct frames){ max(of.first - 1, 0), min(of.last + 1, frames - 1) }; }
/* Whether lines "reach" say whose hands they are that are held in a frame: then the other arms are free. They have to name all that are held then. */
static bool says_which(const struct dance_text *t, int f)
{
    for (int i = 0; i < t->reach_count; i++) if (t->reaches[i].what == REACHES_HAND && touch_there(t->reaches[i].frames, f) > 0) return true;
    return false;
}

static void ask(const struct dance_text *t, int dancer, int side, struct frames section, int begins, struct arm_asked *a)    /* section: in frames of the dance */
{
    const struct worn *w = &worns[dancer][0];
    struct pose built;
    if (!pose_create(w->her, &built)) stop_for_memory();
    pose_take(w->her, &NOTHING_MOVES, 0, &built);
    struct quat as_built = back(worn_round(w->her, &built, w->pelvis));
    pose_free(&built);
    for (int i = 0; i < w->count; i++) {
        int f = w->first + i + begins;
        a->alone[i] = w->first + i < section.first || w->first + i > section.last;
        for (int k = 0; k < t->hold_count; k++) if (f >= t->holds[k].first && f <= t->holds[k].last && !says_which(t, f)) a->alone[i] = true;
        for (int k = 0; k < t->reach_count; k++) {
            const struct reach_text *r = &t->reaches[k];
            double there = touch_there(r->frames, f);
            if (r->dancer == dancer && r->side == side && r->what == REACHES_HAND && there >= 1) a->alone[i] = true;
            if (r->what == REACHES_HAND && r->other == dancer && r->other_side == side && there >= 1) a->alone[i] = true;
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

static int tell_left(int dancer, int side, const struct arm_asked *a, struct frames of, int begins)    /* how many runs of frames are too deep still */
{
    const struct dancer *d = &all.dancers[dancer];
    const struct worn *worn = worns[dancer];
    int runs = 0, count = worn[0].count;
    bool *there = room_for(count, sizeof *there);
    for (int o = 0; o < d->outfits; o++) {
        struct run run = { 0 };
        const double *deep = worn[o].deep[side];
        for (int f = 0; f < count; f++) there[f] = deep[f] > ARM_MAY_BE_IN / 1000.0 && f + worn[0].first >= of.first && f + worn[0].first <= of.last;
        while (next_run(there, count, &run)) {
            double most = 0;
            bool alone = false;
            for (int f = run.first; f < run.after; f++) { most = fmax(most, deep[f]); alone |= a->alone[f]; }
            printf("  " SAYS_STILL " TOO DEEP: %s's %s arm, %s, is up to %.1f cm deep from %d to %d%s\n", d->text->name, SIDE[side], OUTFIT_NAMES[o], most * 100, run.first + begins, run.after - 1 + begins,
                   alone ? ": that hand is in another's" : run.first < ARM_GIVES_WAY || run.after > count - ARM_GIVES_WAY ? ": it goes on so beyond the section, and would have to jump; say --frames, with frames on both sides of there" : "");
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
        const char *who = text->dancers[i].name;
        int from = worns[i][0].first + begins;
        struct arm_asked asked = ask_begin(worns[i][0].count);
        struct gave *gave;
        ask(text, i, side, of, begins, &asked);
        int count = arms_clear(worns[i], all.dancers[i].outfits, side, &asked, &gave);
        for (int k = 0; k < count; k++) tell_gave(who, side, &gave[k], from);
        gave_way += count;
        left += tell_left(i, side, &asked, of, from);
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
static void tell_hands(const char *who, const struct went_along *w)
{
    if (fmax(fmax(w->ahead[LEFT], w->up[LEFT]), fmax(w->ahead[RIGHT], w->up[RIGHT])) <= 0) return;
    printf("  %s's hands come out of her clothes: on the left by up to %.1f cm ahead and %.1f up, on the right by %.1f and %.1f; the wrists bend otherwise by up to %.0f and %.0f degrees\n", who, w->ahead[LEFT] * 100, w->up[LEFT] * 100, w->ahead[RIGHT] * 100, w->up[RIGHT] * 100,
           w->wrist[LEFT] * DEGREES, w->wrist[RIGHT] * DEGREES);
}

static double deepest(const struct went_along *w, int f) { return fmax(w->is_in[f][LEFT], w->is_in[f][RIGHT]); }
/* How deep forearms and hands were in her as she is drawn, and where one still is; and whether that is because the section ends there, or because the hand is held. */
static void tell_in(const struct dancer *d, int outfit, const struct went_along *w, const struct arm_asked asked[SIDES], struct frames of, int begins)
{
    static const double IS_SEEN = 0.005;                     /* m; less is not told from a hand that lies on cloth */
    const char *who = d->text->name;
    double most = 0;
    int count = of.last - of.first + 1, before = of.first - looked_at(of, (int)d->dances[0].clip.frames).first;    /* before: frames that asked has before the section */
    bool goes_on[] = { of.first > 0, of.last < (int)d->dances[0].clip.frames - 1 }, any_end = false;
    bool *there = room_for(count, sizeof *there), *at_end = room_for(count, sizeof *at_end), *held = room_for(count, sizeof *held);
    struct run run = { 0 };
    for (int f = 0; f < count; f++) {
        there[f] = deepest(w, f) > IS_SEEN;
        for (int side = 0; side < SIDES; side++) held[f] |= w->is_in[f][side] > IS_SEEN && (asked[side].held[before + f] > 0 || asked[side].alone[before + f]);
        at_end[f] = there[f] && !held[f] && ((goes_on[0] && f < ARM_GIVES_WAY) || (goes_on[1] && f >= count - ARM_GIVES_WAY));    /* so near to an end an arm may not go as far as it has to, or it would jump there */
        any_end |= at_end[f];
        if (!at_end[f]) most = fmax(most, deepest(w, f));
    }
    printf("  %s, %s: a forearm or hand was up to %.1f mm deep in her as she is drawn, and is %.1f now%s", who, OUTFIT_NAMES[outfit], w->was_in * 1000, most * 1000, any_end ? ", but for where the section begins or ends" : "");
    if (d->text->chest_gives > 0) printf("; besides the %.0f mm that her chest gives", d->text->chest_gives * 1000);
    printf("\n");
    while (next_run(there, count, &run)) {
        double deep = 0;
        bool all_at_end = true, any_held = false;
        for (int f = run.first; f < run.after; f++) { deep = fmax(deep, deepest(w, f)); all_at_end &= at_end[f]; any_held |= held[f]; }
        printf("  " SAYS_STILL " IN HER: %s, %s, by up to %.1f mm from %d to %d%s\n", who, OUTFIT_NAMES[outfit], deep * 1000, run.first + of.first + begins, run.after - 1 + of.first + begins,
               any_held ? ": the hand is held there, so it does not come out" : all_at_end ? ": there it goes over into the dance beyond the section, and could go further with that in --frames too" : "");
    }
    free(held);
    free(there);
    free(at_end);
}

static bool open_clips(const wchar_t *data, const wchar_t *file, const struct own_clips *defaults, struct own_clips *own, char *why)
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM];
    swprintf_s(path, PATH_ROOM, L"%s/%s", data, file);
    return own_clips_open(path, defaults, own, because) || refuse(why, "%ls: %s", path, because);
}

/* Of each who says where her own clips are. Whoever does not has no chest that gives way, only her arms keep clear. Arms may change, so all is measured anew afterwards. */
static bool chests_go_along(const wchar_t *data, const struct dance_text *text, struct frames of, int begins, char *why)
{
    bool any = false, right = true;
    for (int i = 0; i < text->dancer_count; i++) any = any || all.dancers[i].text->clips[OUTFIT_DEFAULT][0];
    if (!any) return refuse(why, "the dance's text has no line \"clips\" for any dancer, and --chest needs one.");
    for (int i = 0; right && i < text->dancer_count; i++) {
        struct dancer *d = &all.dancers[i];
        struct own_clips own[OUTFITS] = { 0 };
        struct went_along went[OUTFITS] = { 0 };
        struct arm_asked asked[SIDES];
        char because[REASON_ROOM];
        bool has_chest = d->text->clips[OUTFIT_DEFAULT][0];
        for (int side = 0; side < SIDES; side++) { asked[side] = ask_begin(worns[i][0].count); ask(text, i, side, of, begins, &asked[side]); }
        for (int o = 0; right && has_chest && o < d->outfits; o++) right = open_clips(data, d->text->clips[o], o ? &own[0] : NULL, &own[o], why);
        if (right && !chest_goes_along(worns[i], d->outfits, has_chest ? own : NULL, asked, of.first - worns[i][0].first, of.last - of.first + 1, went, because)) right = refuse(why, "%s: %s", d->text->name, because);
        for (int o = 0; right && has_chest && o < d->outfits; o++) tell_chest(d->text->name, OUTFIT_NAMES[o], &went[o]);
        if (right) tell_hands(d->text->name, &went[0]);
        for (int o = 0; right && o < d->outfits; o++) tell_in(d, o, &went[o], asked, of, begins);
        for (int o = 0; o < d->outfits; o++) free(went[o].is_in);
        for (int o = OUTFITS - 1; o >= 0; o--) own_clips_close(&own[o]);
        for (int side = 0; side < SIDES; side++) {
            for (int o = 0; right && o < d->outfits; o++) worn_measure(&worns[i][o], side, 0, worns[i][o].count, NULL);
            if (right) tell_left(i, side, &asked[side], of, worns[i][0].first + begins);
            ask_end(&asked[side]);
        }
    }
    return right;
}

/* Nothing tells an elbow that went out for the chest from one that the dancer has there: a second time it would go out further. */
static bool is_first_time(char *why)
{
    for (int f = all.of.first; f <= all.of.last; f++) {
        if (!all.chest_done[f]) continue;
        int last = f;
        while (last < all.of.last && all.chest_done[last + 1]) last++;
        return refuse(why, "from %d to %d the chest goes along already, as the line \"chest-done\" of the dance's text says, and elbows would go out twice for it. Begin with the dance as it was before that, or leave --chest out.", f + all.begins, last + all.begins);
    }
    return true;
}

static bool run(const struct anew_words *words, bool chest, char *why)
{
    if (!anew_open(&all, words, CLEARED, why) || (chest && !is_first_time(why))) return false;
    for (int i = 0; i < all.text->dancer_count; i++) if (!wear_all(i, looked_at(all.of, (int)all.dancers[i].dances[0].clip.frames), why)) return false;
    printf(SAYS_WHICH_FRAMES "\n", all.section, all.of.first + all.begins, all.of.last + all.begins);
    clear(all.text, all.of, all.begins);
    if (chest && !chests_go_along(all.data, all.text, all.of, all.begins, why)) return false;
    for (int f = all.of.first; chest && f <= all.of.last; f++) all.chest_done[f] = true;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_settle(&worns[i][o].tracks);
    return anew_keep(&all, why);
}

int wmain(int count, wchar_t **word)
{
    struct anew_words w = { 0 };
    char why[REASON_ROOM];
    bool right = true, chest = false;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        if (!wcscmp(word[i], L"--chest")) chest = true;
        else right = anew_take_word(&w, count, word, &i);
    }
    if (!right || !w.section) {
        printf("clear [--chest] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\nWhat is not said is put into data\\8_carried_over\\<section>, cleared\n");
        return 1;
    }
    right = run(&w, chest, why);
    for (int i = 0; i < MOST_DANCERS; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) worn_end(&worns[i][o]);
    anew_close(&all);
    printf("%s\n", right ? "The section is cleared." : why);
    return !right;
}
