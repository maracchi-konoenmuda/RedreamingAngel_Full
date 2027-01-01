/* swinging.c: has the hair and clothes of the dancers swing by a section of the dance, and stores that with it.
 * In:     the name of a section; a dance's text, and in data/ what it names: characters and dances
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them
 * Test:   tests/3_swing/test_hang.c */
#include "anew.h"
#include "bone_name.h"
#include "section.h"
#include "said_words.h"
#include <windows.h>
#include <locale.h>
#include <omp.h>
#include <stdio.h>
#include <string.h>

static const wchar_t SWUNG[] = L", swung";           /* what its folder has behind the name of the section */

static struct anew all;
struct of_her { bool asked, right; struct tracks tracks[OUTFITS]; struct swung swung[OUTFITS][WHAT_HANGS]; double seconds, seconds_hair; int failed_in; char why[REASON_ROOM]; };
static struct of_her hers[MOST_DANCERS];
static bool used[MOST_LOOKED_UP];                    /* of each line "hangs" */
static const char *only;                             /* NULL, or the bones that alone are changed */

static double now(void)                              /* s */
{
    LARGE_INTEGER ticks, each;
    QueryPerformanceCounter(&ticks);
    QueryPerformanceFrequency(&each);
    return (double)ticks.QuadPart / each.QuadPart;
}

static struct frames whole_of(const struct dancer *d, int outfit) { return (struct frames){ 0, (int)d->dances[outfit].clip.frames - 1 }; }

/* Clothes and short hair. The default outfit first: Moonlit has from there all that both have. */
static void swing_one(int i)
{
    struct of_her *she = &hers[i];
    struct dancer *d = &all.dancers[i];
    double begins = now();
    for (int o = 0; o < d->outfits && she->right; o++) {
        struct swinging s;
        she->right = section_begin(&s, &d->characters[o], &she->tracks[o], all.text, i, all.of, whole_of(d, o), ALL_BUT_HAIR_ON_HER, only, used, she->why) && section_work_out(&s, &she->swung[o][0], she->why) && section_lay(&s, &she->swung[o][0], she->why);
        section_end(&s);
        if (!she->right) she->failed_in = o;
    }
    she->seconds = now() - begins;
}

/* Long hair that lies on all that, in both outfits at the same time: that takes longest by far. */
static void swing_hair(int i)
{
    struct of_her *she = &hers[i];
    struct dancer *d = &all.dancers[i];
    struct swinging s[OUTFITS] = { 0 };
    struct { bool right; char why[REASON_ROOM]; } is[OUTFITS] = { 0 };
    double begins = now();
    int o;
    for (o = 0; o < d->outfits; o++) is[o].right = section_begin(&s[o], &d->characters[o], &she->tracks[o], all.text, i, all.of, whole_of(d, o), HAIR_ON_HER, only, used, is[o].why);
#pragma omp parallel for schedule(static, 1) num_threads(min(OUTFITS, omp_get_max_threads()))
    for (o = 0; o < d->outfits; o++) if (is[o].right) is[o].right = section_work_out(&s[o], &she->swung[o][1], is[o].why);
    for (o = 0; o < d->outfits; o++) {
        if (is[o].right) is[o].right = section_lay(&s[o], &she->swung[o][1], is[o].why);
        if (!is[o].right && she->right) { she->right = false; she->failed_in = o; strcpy_s(she->why, REASON_ROOM, is[o].why); }
        section_end(&s[o]);
    }
    she->seconds_hair = now() - begins;
}

/* A line that names nothing is a slip of the pen, and what it was meant for would stay still without a word. */
static bool names_any(int i, const char *settings, const char *bones)    /* one of the two; the other is NULL */
{
    for (int o = 0; o < all.dancers[i].outfits; o++) {
        const struct character *her = &all.dancers[i].characters[o];
        if (settings && hanging_names(her, all.text, i, settings)) return true;
        for (uint32_t b = 0; bones && b < her->bone_count; b++) if (name_fits(her->bones[b].name, bones)) return true;
    }
    return false;
}
static bool all_lines_used(char *why)
{
    const struct dance_text *t = all.text;
    for (int i = 0; i < t->kept_off_count; i++) if (hers[t->kept_off[i].dancer].asked && !names_any(t->kept_off[i].dancer, t->kept_off[i].settings, NULL)) return refuse(why, "a line \"kept-off\" names the settings \"%s\", by which nothing hangs on %s.", t->kept_off[i].settings, t->dancers[t->kept_off[i].dancer].name);
    for (int i = 0; i < t->goes_together_count; i++) if (hers[t->goes_together[i].dancer].asked && !names_any(t->goes_together[i].dancer, t->goes_together[i].settings, NULL)) return refuse(why, "a line \"goes-together\" names the settings \"%s\", by which nothing hangs on %s.", t->goes_together[i].settings, t->dancers[t->goes_together[i].dancer].name);
    for (int i = 0; i < t->turns_at_most_count; i++) if (hers[t->turns_at_most[i].dancer].asked && !names_any(t->turns_at_most[i].dancer, NULL, t->turns_at_most[i].bones)) return refuse(why, "a line \"turns-at-most\" names the bones \"%s\", and %s has none.", t->turns_at_most[i].bones, t->dancers[t->turns_at_most[i].dancer].name);
    for (int i = 0; i < t->hangs_count; i++)
        if (hers[t->hangs[i].dancer].asked && !used[i]) return refuse(why, "nothing that the dance moves on %s hangs by the settings \"%s\", which a line \"hangs\" names.", t->dancers[t->hangs[i].dancer].name, t->hangs[i].settings);
    return true;
}

static void tell(int i)
{
    const struct of_her *she = &hers[i];
    const char *name = all.text->dancers[i].name;
    for (int o = 0; o < all.dancers[i].outfits; o++) {
        const struct swung *s = she->swung[o];
        int bones = s[0].pieces + s[1].pieces;
        double joins = fmax(s[0].joins, s[1].joins) * DEGREES;
        if (!bones) { printf("  %s, %s: %s\n", name, OUTFIT_NAMES[o], o && she->swung[0][0].pieces + she->swung[0][1].pieces ? "all that swings is that of the default outfit" : only ? "nothing of hers that swings is called so" : "the dance's text names nothing of hers that is worked out"); continue; }
        printf("  %s, %s: %d bone%s, up to %.0f degrees from how she stands", name, OUTFIT_NAMES[o], bones, bones == 1 ? " swings" : "s swing", fmax(s[0].furthest, s[1].furthest) * DEGREES);
        if (s[1].pieces) printf("; %d of them are hair that lies on her, moved off her at last by up to %.1f cm", s[1].pieces, 100 * s[1].moved);
        if (joins >= 1) printf("; where the section begins the dance has one %.0f degrees otherwise, which dies away", joins);
        printf("\n");
    }
    printf("  %s took %.1f s", name, she->seconds + she->seconds_hair);
    if (she->swung[0][1].pieces + she->swung[1][1].pieces) printf(", %.1f s of it for the hair that lies on her", she->seconds_hair);
    printf("\n");
}

static bool ask_for(const wchar_t *dancer, char *why)    /* NULL: for all */
{
    char name[4 * TEXT_ROOM] = "";
    bool any = false, hangs = false;
    if (dancer && !WideCharToMultiByte(CP_UTF8, 0, dancer, -1, name, sizeof name, NULL, NULL)) name[0] = 0;
    for (int i = 0; i < all.text->dancer_count; i++) any |= hers[i].asked = !dancer || !_stricmp(name, all.text->dancers[i].name);
    if (!any) return refuse(why, "the dance has no dancer \"%s\".", name);
    for (int i = 0; i < all.text->hangs_count; i++) hangs |= hers[all.text->hangs[i].dancer].asked;
    return hangs || refuse(why, "the dance's text has no line \"hangs\" for whom it is asked, so nothing is known of what swings.");
}

static bool any_changed(char *why)
{
    int bones = 0;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < OUTFITS; o++) bones += hers[i].swung[o][0].pieces + hers[i].swung[o][1].pieces;
    return bones || !only || refuse(why, "--bones names \"%s\", and no bone that swings in the dance is called so.", only);
}

static bool run(const struct anew_words *words, const wchar_t *dancer, char *why)
{
    double begins = now();
    int i, count;
    if (!anew_open(&all, words, SWUNG, why) || !ask_for(dancer, why)) return false;
    count = all.text->dancer_count;
    for (i = 0; i < count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) tracks_begin(&hers[i].tracks[o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
#pragma omp parallel for schedule(dynamic, 1)
    for (i = 0; i < count; i++) if (hers[i].asked) { hers[i].right = true; swing_one(i); }
    for (i = 0; i < count; i++) if (hers[i].asked && hers[i].right) swing_hair(i);
    for (i = 0; i < count; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_settle(&hers[i].tracks[o]);
    for (i = 0; i < count; i++) if (hers[i].asked && !hers[i].right) return refuse(why, "%s, %s: %s", all.text->dancers[i].name, OUTFIT_NAMES[hers[i].failed_in], hers[i].why);
    if (!all_lines_used(why) || !any_changed(why)) return false;
    printf(SAYS_WHICH_FRAMES "\n", all.section, all.of.first + all.begins, all.of.last + all.begins);
    for (i = 0; i < count; i++) if (hers[i].asked) tell(i);
    if (!anew_keep(&all, why)) return false;
    printf("It took %.1f s, for %.1f s of the dance\n", now() - begins, (all.of.last - all.of.first + 1) / (double)FRAMES_A_SECOND);
    return true;
}

int wmain(int count, wchar_t **word)
{
    struct anew_words w = { 0 };
    const wchar_t *dancer = NULL;
    char why[REASON_ROOM];
    static char bones[4 * TEXT_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    omp_set_nested(1);                               /* within one outfit the frames go side by side too */
    for (int i = 1; i < count && right; i++) {
        if (!wcscmp(word[i], L"--dancer") && i + 1 < count) dancer = word[++i];
        else if (!wcscmp(word[i], L"--bones") && i + 1 < count) { right = WideCharToMultiByte(CP_UTF8, 0, word[++i], -1, bones, sizeof bones, NULL, NULL) > 0; only = bones; }
        else right = anew_take_word(&w, count, word, &i);
    }
    if (!right || !w.section) {
        printf("swing [--dancer <name>] [--bones <names>] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\nWhat is not said is put into data\\8_carried_over\\<section>, swung\n");
        return 1;
    }
    right = run(&w, dancer, why);
    for (int i = 0; i < MOST_DANCERS; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_end(&hers[i].tracks[o]);
    anew_close(&all);
    printf("%s\n", right ? "Hair and clothes swing by the section." : why);
    return !right;
}
