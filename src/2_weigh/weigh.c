/* weigh.c: gives every dancer their weight: who jumps flies as a stone does, who stands does so over their feet, feet stay where they stand, and nothing goes through anything.
 * In:     the name of a section, or some frames; a dance's text, and in data/ what it names: characters and dances
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them; with --measure only what is wrong
 * Test:   tests/2_weigh/test_weigh.c
 *
 * Only frames around a fault are touched, and none that is accepted. All others stay as they are to the last bit. */
#include "anew.h"
#include "body_limits.h"
#include "free_frames.h"
#include "memory.h"
#include "put_on.h"
#include "rounds.h"
#include "said_words.h"
#include "told.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

static const wchar_t BEHIND[] = L", weighed";                /* what its folder has behind the name of the section */
enum { TIMES = 2 };                                          /* what is still wrong once she goes otherwise, with feet, flights and reach seen anew, is worked at a second time */
enum { BESIDE = 90, AROUND = 40 };                           /* frames: so many before and after are looked at, and stay; and so many around a fault may change, in which a correction comes and goes */

static struct anew all;
static struct body bodies[MOST_DANCERS][OUTFITS];
static struct tracks tracks[MOST_DANCERS][OUTFITS];

static bool open_bodies(char *why)
{
    char because[REASON_ROOM];
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++)
        if (!body_open(&bodies[i][o], &all.dancers[i].characters[o], &all.dancers[i].dances[o].clip, i || o ? &bodies[0][0].s : NULL, because)) return refuse(why, "%s, %s: %s", all.text->dancers[i].name, OUTFIT_NAMES[o], because);
    return true;
}

/* Around each fault; and if one touches another, both. */
static int free_around(struct known *k, const struct w_pulls *pulls, const bool *may)
{
    const int n = k->w.frames;
    int count = 0;
    for (int i = 0; i < k->w.dancers * n; i++) {
        bool wrong = false, touches[MOST_DANCERS] = { false };
        if (!may[i]) continue;
        for (int f = 0; f < W_FAULTS; f++) wrong |= pulls[i].wrong[f] > 0;
        for (int p = 0; p < pulls[i].push_count; p++) if (pulls[i].pushes[p].other_her >= 0 && pulls[i].wrong[W_THROUGH] > 0) touches[pulls[i].pushes[p].other_her] = true;
        for (int her = 0; her < k->w.dancers; her++) if (wrong && (her == i / n || touches[her])) for (int f = max(i % n - AROUND, 0); f <= min(i % n + AROUND, n - 1); f++) k->given[her * n + f].is_free = may[her * n + f];
    }
    for (int i = 0; i < k->w.dancers * n; i++) count += k->given[i].is_free;
    return count;
}

static bool run(const struct anew_words *words, bool measures, char *why)
{
    struct dancing dancers[MOST_DANCERS];
    struct moves moves[MOST_DANCERS];
    struct known k;
    struct told before, after;
    if (!anew_open(&all, words, BEHIND, why) || !open_bodies(why)) return false;
    const int count = all.text->dancer_count, length = (int)all.dancers[0].dances[0].clip.frames, first = max(all.of.first - BESIDE, 0), n = min(all.of.last + BESIDE, length - 1) - first + 1;
    bool *accepted = free_frames(all.text, length), *counts = room_for((size_t)count * n, sizeof *counts), *may = room_for((size_t)count * n, sizeof *may);
    for (int f = 0; f < length; f++) accepted[f] = !accepted[f];
    for (int i = 0; i < count * n; i++) { const int f = i % n + first; counts[i] = f >= all.of.first && f <= all.of.last; may[i] = counts[i] && !accepted[f]; }
    for (int i = 0; i < count; i++) {
        body_take(&bodies[i][0], first, n, &moves[i]);
        dancers[i] = (struct dancing){ &bodies[i][0], all.dancers[i].outfits > 1 ? &bodies[i][1] : NULL, &moves[i], { all.text->dancers[i].mark_x, 0, all.text->dancers[i].mark_z }, accepted };
    }
    known_take(dancers, count, n, all.text, first + all.begins, &k);
    printf(SAYS_WHICH_FRAMES "\n", all.section, all.of.first + all.begins, all.of.last + all.begins);
    struct w_pulls *pulls = rounds_look(&k, &SEEN, NULL);
    tell_faults(&k, pulls, counts, all.text, first + all.begins, measures, &before);
    if (measures) return true;
    double *is = NULL, took = 0;                             /* all that was found, of all times together */
    int free_count = 0, rounds = 0;
    bool by_card = true;
    for (int t = 0, count_now; t < TIMES && (count_now = free_around(&k, pulls, may)) > 0; t++) {
        struct worked_out out;
        rounds_work(&k, &out);
        if (!t) free_count = count_now;
        rounds += out.rounds;
        took += out.took;
        by_card &= out.by_card;
        known_again(&k, out.is);
        is = rounds_together(&k, is, out.is);
        free(pulls);
        pulls = rounds_look(&k, &SEEN, NULL);
    }
    if (!free_count) printf("  nothing is wrong: all stay as they are\n");
    else {
        tell_faults(&k, pulls, counts, all.text, first + all.begins, false, &after);
        printf("  %d frames of the dancers may change; %d rounds %s took %.1f s\n", free_count, rounds, by_card ? "on the graphics card" : "without the graphics card", took);
        tell_before_and_after(&before, &after);
        tell_faults(&k, pulls, counts, all.text, first + all.begins, true, &after);
        for (int i = 0; i < count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) {
            tracks_begin(&tracks[i][o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
        }
        for (int i = 0; i < count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) if (!put_on(&bodies[i][o], &k, i, is, first, &tracks[i][o], o > 0, why)) return false;
        for (int i = 0; i < count; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_settle(&tracks[i][o]);
    }
    return anew_keep(&all, why);
}

int wmain(int count, wchar_t **word)
{
    struct anew_words words = { 0 };
    char why[REASON_ROOM];
    bool right = true, measures = false;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        if (!wcscmp(word[i], L"--measure")) measures = true;
        else right = anew_take_word(&words, count, word, &i);
    }
    if (!right || !words.section) {
        printf("weigh [--measure] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\nWhat is not said is put into data\\8_carried_over\\<section>, weighed\n--measure only says what is wrong, and changes nothing\n");
        return 1;
    }
    right = run(&words, measures, why);
    if (!right || !measures) printf("%s\n", right ? "The dancers have their weight." : why);
    return !right;                                           /* what is open goes with the program */
}
