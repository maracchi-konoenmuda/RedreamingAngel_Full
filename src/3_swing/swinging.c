/* swinging.c: has the hair and clothes of the dancers swing by a section of the dance, and stores that with it.
 * In:     the name of a section; a dance's text, and in data/ what it names: characters and dances
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them
 * Test:   tests/3_swing/test_hang.c */
#include "anew.h"
#include "section.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>

static const wchar_t SWUNG[] = L", swung";           /* what its folder has behind the name of the section */
static const char *const OUTFIT[OUTFITS] = { "default outfit", "Moonlit" };

static struct anew all;
struct of_her { bool asked, right; struct tracks tracks[OUTFITS]; struct swung swung[OUTFITS]; double seconds; char why[REASON_ROOM]; };
static struct of_her hers[MOST_DANCERS];
static bool used[MOST_LOOKED_UP];                    /* of each line "hangs" */

static double now(void)                              /* s */
{
    LARGE_INTEGER ticks, each;
    QueryPerformanceCounter(&ticks);
    QueryPerformanceFrequency(&each);
    return (double)ticks.QuadPart / each.QuadPart;
}

/* The default outfit first: Moonlit has from there all that both have. */
static void swing_one(int i)
{
    struct of_her *she = &hers[i];
    struct dancer *d = &all.dancers[i];
    double begins = now();
    char because[REASON_ROOM];
    she->right = true;
    for (int o = 0; o < d->outfits && she->right; o++) {
        struct frames whole = { 0, (int)d->dances[o].clip.frames - 1 };
        she->right = section_swing(&d->characters[o], &she->tracks[o], all.text, i, all.of, whole, used, &she->swung[o], because) || refuse(she->why, "%s, %s: %s", d->text->name, OUTFIT[o], because);
    }
    for (int o = d->outfits - 1; o >= 0; o--) tracks_settle(&she->tracks[o]);
    she->seconds = now() - begins;
}

/* A line that names nothing is a slip of the pen, and what it was meant for would stay still without a word. */
static bool all_lines_used(char *why)
{
    const struct dance_text *t = all.text;
    for (int i = 0; i < t->hangs_count; i++)
        if (hers[t->hangs[i].dancer].asked && !used[i]) return refuse(why, "nothing that the dance moves on %s hangs by the settings \"%s\", which a line \"hangs\" names.", t->dancers[t->hangs[i].dancer].name, t->hangs[i].settings);
    return true;
}

static void tell(int i)
{
    const struct of_her *she = &hers[i];
    const char *name = all.text->dancers[i].name;
    for (int o = 0; o < all.dancers[i].outfits; o++) {
        const struct swung *s = &she->swung[o];
        if (!s->pieces) { printf("  %s, %s: %s\n", name, OUTFIT[o], o && she->swung[0].pieces ? "all that swings is that of the default outfit" : "the dance's text names nothing of hers that is worked out"); continue; }
        printf("  %s, %s: %d bone%s, up to %.0f degrees from how she stands", name, OUTFIT[o], s->pieces, s->pieces == 1 ? " swings" : "s swing", s->furthest * DEGREES);
        if (s->joins * DEGREES >= 1) printf("; where the section begins the dance has one %.0f degrees otherwise, which dies away", s->joins * DEGREES);
        printf("\n");
    }
    printf("  %s took %.1f s\n", name, she->seconds);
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

static bool run(const struct anew_words *words, const wchar_t *dancer, char *why)
{
    double begins = now();
    int i, count;
    if (!anew_open(&all, words, SWUNG, why) || !ask_for(dancer, why)) return false;
    count = all.text->dancer_count;
    for (i = 0; i < count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) tracks_begin(&hers[i].tracks[o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
#pragma omp parallel for schedule(dynamic, 1)
    for (i = 0; i < count; i++) if (hers[i].asked) swing_one(i);
    for (i = 0; i < count; i++) if (hers[i].asked && !hers[i].right) return refuse(why, "%s", hers[i].why);
    if (!all_lines_used(why)) return false;
    printf("%s: frames %d to %d\n", all.section, all.of.first + all.begins, all.of.last + all.begins);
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
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        if (!wcscmp(word[i], L"--dancer") && i + 1 < count) dancer = word[++i];
        else right = anew_take_word(&w, count, word, &i);
    }
    if (!right || !w.section) {
        printf("swing [--dancer <name>] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\nWhat is not said is put into data\\8_carried_over\\<section>, swung\n");
        return 1;
    }
    right = run(&w, dancer, why);
    for (int i = 0; i < MOST_DANCERS; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_end(&hers[i].tracks[o]);
    anew_close(&all);
    printf("%s\n", right ? "Hair and clothes swing by the section." : why);
    return !right;
}
