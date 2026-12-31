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
#include "said_words.h"
#include "told.h"
#include "weights.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

static const wchar_t BEHIND[] = L", weighed";                /* what its folder has behind the name of the section */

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

static bool run(const struct anew_words *words, bool measures, char *why)
{
    struct dancing dancers[MOST_DANCERS];
    struct danced moves[MOST_DANCERS];
    struct known k;
    struct told before, after;
    if (!anew_open(&all, words, BEHIND, why) || !open_bodies(why)) return false;
    const int count = all.text->dancer_count, length = (int)all.dancers[0].dances[0].clip.frames, first = max(all.of.first - WEIGHED_BESIDE, 0), n = min(all.of.last + WEIGHED_BESIDE, length - 1) - first + 1;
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
    struct weights out;
    weights_work(&k, may, may, pulls, NULL, &out);
    if (!out.free_count) printf("  nothing is wrong: all stay as they are\n");
    else {
        tell_faults(&k, out.pulls, counts, all.text, first + all.begins, false, &after);
        printf("  %d frames of the dancers may change; %d rounds %s took %.1f s\n", out.free_count, out.rounds, out.by_card ? "on the graphics card" : "without the graphics card", out.took);
        tell_before_and_after(&before, &after);
        tell_faults(&k, out.pulls, counts, all.text, first + all.begins, true, &after);
        for (int i = 0; i < count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) {
            tracks_begin(&tracks[i][o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
        }
        for (int i = 0; i < count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) if (!put_on(&bodies[i][o], &k, i, out.is, first, &tracks[i][o], o > 0, why)) return false;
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
