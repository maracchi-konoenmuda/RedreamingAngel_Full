/* change.c: carries out the changes that a dance's text asks for: a move earlier or later, elsewhere, turned, larger or smaller, mirrored, or taken from elsewhere.
 * In:     the name of a section; a dance's text with lines "change", and in data/ what it names: characters and dances
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them and says which changes are in it
 * Test:   tests/2_change/test_change.c
 *         The lines themselves are tested by tests/2_change/test_change_lines.c. */
#include "agreed.h"
#include "anew.h"
#include "before.h"
#include "free_frames.h"
#include "lines.h"
#include "written_lines.h"
#include "said_words.h"
#include <windows.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LINES = 2 * MOST_CHANGES * CHANGE_ROOM };     /* letters: for each change its own line, and one for its frames */
static const wchar_t BEHIND[] = L", changed";        /* what its folder has behind the name of the section */

static struct anew all;
static struct lines lines;
static struct pieces before;                         /* where the frames that are asked for come from */

/* ---- What it says ---- */

static void tell_touched(int dancer, const struct frames *f)    /* what a line reach or hold-hands has in these frames, a change does not know of */
{
    static const char *const SIDE[SIDES] = { "left", "right" }, *const AT[REACHES_WORDS] = { "at her cheek", "at her hip", "in another's hand" };
    const struct dance_text *t = all.text;
    for (int i = 0; i < t->reach_count; i++) {
        const struct reach_text *r = &t->reaches[i];
        if (r->dancer == dancer && r->frames.first < f->last && r->frames.last > f->first) printf("    look at her %s hand: a line \"reach\" has it %s from %d to %d\n", SIDE[r->side], AT[r->what], r->frames.first, r->frames.last);
    }
    for (int i = 0; i < t->hold_count; i++) if (t->holds[i].first < f->last && t->holds[i].last > f->first) printf("    look at her hands: they hold hands from %d to %d\n", t->holds[i].first, t->holds[i].last);
}

/* Which lines move a leg or a foot in a frame. */
static void name_lines(int dancer, int side, int frame)
{
    int count = 0;
    for (int k = 0; k < lines.asked_count; k++) {
        const struct asked *a = &lines.asked[k];
        const bool moves_it = (a->line.parts >> (CHANGES_LEFT_LEG + side) | a->line.parts >> (CHANGES_LEFT_FOOT + side)) & 1;
        if (moves_it && a->line.by != 0 && (a->line.who >> dancer & 1) && a->when.all.first < frame && frame < a->when.all.last) printf("%s %s", count++ ? "," : "; moved there by", dance_changes_named(&a->line));
    }
    printf(count ? "\n" : "; no line moves it there, it was read so\n");
}

static double most_bent(int dancer, int side, int frame)    /* in whichever outfit */
{
    double most = 0;
    for (int o = 0; o < all.dancers[dancer].outfits; o++) most = fmax(most, lines_bend(&lines, dancer, o, side, frame));
    return most;
}

/* Of how she goes after all lines, as one may take back what another did. Each place by itself, so that an old one does not hide a new one. */
static void tell_bent(int dancer)
{
    for (int side = 0; side < SIDES; side++) for (int f = lines.hull.first; f <= lines.hull.last; f++) {
        int worst = f;
        for (; f <= lines.hull.last && most_bent(dancer, side, f) > FOOT_MAY_BEND; f++) if (most_bent(dancer, side, f) > most_bent(dancer, side, worst)) worst = f;
        if (f == worst) continue;                    /* nothing is wrong here */
        printf("    %s: HER %s FOOT " SAYS_BENT " by %.0f degrees on her shin at frame %d, further than feet go (%d)", all.text->dancers[dancer].name, side ? "RIGHT" : "LEFT", most_bent(dancer, side, worst), worst, FOOT_MAY_BEND);
        name_lines(dancer, side, worst);
    }
}

static void tell(void)
{
    for (int k = 0; k < lines.asked_count; k++) {
        const struct asked *a = &lines.asked[k];
        printf("  %d. %s: %s\n", k + 1, dance_changes_named(&a->line), a->line.said);
        if (a->line.by == 0) { printf("    none of it, as its share is 0\n"); continue; }
        if (a->kind->comes == BY_ITSELF) printf("    frames %d to %d, which stay themselves\n", a->when.all.first, a->when.all.last);
        else if (when_from_the_start(&a->when)) printf("    from the dance's first frame to %d it is wholly there, and until %d it goes\n", a->when.whole.last, a->when.all.last);
        else printf("    from frame %d on it comes, from %d to %d it is wholly there, and until %d it goes\n", a->when.all.first, a->when.whole.first, a->when.whole.last, a->when.all.last);
        for (int i = 0; i < all.text->dancer_count; i++) {
            if (!(a->line.who >> i & 1)) continue;
            for (int o = 0; o < all.dancers[i].outfits; o++) {    /* Moonlit only if it has something else to say */
                const char *told = lines_told(&lines, k, i, o);
                size_t ends = strlen(told);
                if (o && !strcmp(told, lines_told(&lines, k, i, 0))) continue;
                if (ends > 2) printf("    %s%s: %.*s\n", all.text->dancers[i].name, o ? ", Moonlit" : "", (int)ends - 2, told);
            }
            tell_touched(i, &a->when.all);
        }
    }
    for (int i = 0; i < all.text->dancer_count; i++) tell_bent(i);
}

/* So that who reads the text knows what is in it, whatever is asked for by then. In frames, as a written move may be changed too. */
static bool say_what_is_in(char *said_in, char *why)
{
    bool any = false;
    for (int k = 0; k < lines.asked_count; k++) any |= lines.asked[k].line.by != 0;
    if (!any) return true;
    if (!before_lines(&before, BEFORE_CHANGES, said_in, LINES, why)) return false;
    for (int k = 0; k < lines.asked_count; k++) {
        const char *said = lines.asked[k].line.said;
        if (lines.asked[k].line.move == NO_MOVE) said += strcspn(said, " ") + 1;    /* the frames stand there already */
        if (lines.asked[k].line.by != 0 && !written_changed_by(said_in, LINES, lines.asked[k].when.all, said)) return refuse(why, "there are too many changes for a dance's text.");
    }
    return true;
}

static bool run(const struct anew_words *words, bool also_accepted, char *why)
{
    static struct tracks tracks[MOST_DANCERS][OUTFITS];
    static char said_in[LINES];
    if (!anew_open(&all, words, BEHIND, why)) return false;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) tracks_begin(&tracks[i][o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
    bool had = false, *is_free = also_accepted ? NULL : free_frames(all.text, (int)all.dancers[0].dances[0].clip.frames);
    lines_begin(&lines, all.text, all.data, all.dancers, all.begins, (struct frames){ all.of.first + all.begins, all.of.last + all.begins }, false);
    if (!lines_find(&lines, is_free, why)) return false;
    if (!before_find(all.text, all.data, (struct frames){ all.of.first + all.begins, all.of.last + all.begins }, BEFORE_CHANGES, &before, why)) return false;
    for (int k = 0; k < before.count; k++) had |= !before.of[k].is_there;
    if (!lines.asked_count && !had) return refuse(why, "no line \"change\" of the dance's text lies in these frames, and none is in the dance.");
    if (!before_put_back(&all, tracks, &before, is_free, why)) return false;
    if (!lines_work(&lines, why) || !say_what_is_in(said_in, why)) return false;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) if (!lines_store(&lines, i, o, &tracks[i][o], why)) return false;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_settle(&tracks[i][o]);
    printf(SAYS_WHICH_FRAMES "%s\n", all.section, all.of.first + all.begins, all.of.last + all.begins, had ? "; the changes that were in it are taken out first, and with them all that was done to these frames afterwards" : "");
    if (!lines.asked_count) printf("  no change is asked for: they are as before any\n");
    tell();
    all.changed = said_in;
    return anew_keep(&all, why);
}

int wmain(int count, wchar_t **word)
{
    struct anew_words words = { 0 };
    char why[REASON_ROOM];
    bool right = true, also_accepted = false;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        if (!wcscmp(word[i], L"--also-accepted")) also_accepted = true;
        else right = anew_take_word(&words, count, word, &i);
    }
    if (!right || !words.section) {
        printf("change [--also-accepted] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\nWhat is not said is put into data\\8_carried_over\\<section>, changed\n");
        return 1;
    }
    right = run(&words, also_accepted, why);
    printf("%s\n", right ? "The section is changed." : why);
    return !right;                                   /* what is open goes with the program */
}
