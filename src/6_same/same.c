/* same.c: says whether two made dances are the same: bit by bit, or as far as anybody could see, with 99.5 % confidence.
 * In:     a section or a stretch of frames, or all that is accepted; the texts of both dances, and the private files that they name
 * Out:    how many stored numbers differ, how far any bone is from where the other dance has it, and what two tests say of it. It ends with 0 only if all of them pass, see README.md
 * Test:   tests/6_same/test_same.c */
#include "accepted.h"
#include "agreed.h"
#include "dances.h"
#include "exact.h"
#include "memory.h"
#include "p_test.h"
#include "place.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef far                                   /* a word of 16-bit Windows */

enum ends { SAME = 0, NOT_THE_SAME = 1, TOO_SHORT = 2, CANNOT = NO_MEMORY };    /* TOO_SHORT: nothing speaks against it, but there are too few pieces to be sure */

/* What nobody could see: a tenth of a pixel, when a dancer of 1.8 m fills a 4K picture of 2160 lines: a pixel is 0.8 mm there. A bone that is turned by a hundredth of a degree takes
 * what is 50 cm further along by 0.09 mm with it. */
static const double PLACE_BOUND = 0.1, TURN_BOUND = 0.01;    /* mm; degrees */
enum { PIECE = 30 };                         /* frames, half a second: the largest of any bone in it is one sample, so that a fault of one frame counts wholly */

struct asked { const wchar_t *section, *dance, *against, *data; };

static int stop(const char *why) { printf("%s\n", why); return CANNOT; }

static bool take_words(int count, wchar_t **word, struct asked *asked)
{
    const struct { const wchar_t *word; const wchar_t **to; } OPTIONS[] = { { L"--dance", &asked->dance }, { L"--against", &asked->against }, { L"--data", &asked->data } };
    for (int i = 1; i < count; i++) {
        int k = 0;
        while (k < _countof(OPTIONS) && wcscmp(word[i], OPTIONS[k].word)) k++;
        if (k < _countof(OPTIONS) && i + 1 < count) *OPTIONS[k].to = word[++i];
        else if (!asked->section && wcsncmp(word[i], L"--", 2)) asked->section = word[i];
        else { printf("It does not know what to do with \"%ls\".\n", word[i]); return false; }
    }
    return true;
}

static const struct dance_text *open_text(const wchar_t *path)
{
    char why[REASON_ROOM];
    const struct dance_text *text = dance_text_open(path, why);
    if (!text) printf("The dance's text file: %s (%ls)\n", why, path);
    return text;
}

/* In frames of the timeline. */
static bool find_stretch(const struct dance_text *t, const wchar_t *asked, struct frames dance, struct frames *f, char *why)
{
    char name[4 * TEXT_ROOM];
    wchar_t rest;
    *f = dance;
    if (!_wcsicmp(asked, L"all")) return true;
    if (swscanf(asked, L"%d-%d%lc", &f->first, &f->last, &rest) != 2) {
        const int section = WideCharToMultiByte(CP_UTF8, 0, asked, -1, name, sizeof name, NULL, NULL) ? dance_text_section(t, name) : -1;
        if (section < 0) return refuse(why, "there is no section \"%ls\", and it is no stretch of frames such as 2961-4437.", asked);
        *f = (struct frames){ dance_text_first_frame(t, t->sections[section].first), dance_text_first_frame(t, t->sections[section].last + 1) - 1 };
    }
    f->first = max(f->first, dance.first);
    f->last = min(f->last, dance.last);
    return f->first <= f->last || refuse(why, "the dance has no such frames.");
}

/* ---- What it says ---- */

static double in_mm(double metres) { return metres * 1000; }
static double in_degrees(double ends) { return 4 * asin(limit(ends / 2, 0, 1)) * DEGREES; }    /* of what ends_apart gives back */

struct sums { long long bones, others, faces; double far, turned; };
static void name_bone(const struct dances *d, const struct side_by_side *s, int bone, int frame)
{
    printf("%s of %s, %s, in frame %d\n", s->character.bones[bone].name, d->texts[ONE]->dancers[s->dancer].name, OUTFIT_NAMES[s->outfit], frame);
}

static void say_numbers(const struct dances *d, int frames, int timeline)
{
    struct sums all = { 0 };
    double far = 0, turned = 0;
    const struct side_by_side *far_of = &d->those[0], *turned_of = far_of;
    int far_at = 0, turned_at = 0;
    printf("  %-26s %6s %16s %14s %14s %14s %14s\n", "", "bones", "numbers differ", "furthest, mm", "mean, mm", "most, degrees", "mean, degrees");
    for (int i = 0; i < d->count; i++) {
        const struct side_by_side *s = &d->those[i];
        struct sums her = { .faces = s->faces };
        int far_in = 0, turned_in = 0;
        char who[TEXT_ROOM + 32];
        for (int f = 0; f < frames; f++) {
            const struct frame_apart *a = &s->apart[f];
            if (!(a->off <= s->apart[far_in].off)) far_in = f;
            if (!(a->askew <= s->apart[turned_in].askew)) turned_in = f;
            her.bones += a->bones;
            her.others += a->others;
            her.far += a->off_sum;
            her.turned += a->askew_sum;
        }
        sprintf_s(who, sizeof who, "%s, %s", d->texts[ONE]->dancers[s->dancer].name, OUTFIT_NAMES[s->outfit]);
        printf("  %-26s %6u %16lld %14.3g %14.3g %14.3g %14.3g\n", who, s->character.bone_count, her.others + her.faces, in_mm(s->apart[far_in].off), in_mm(her.far / her.bones), in_degrees(s->apart[turned_in].askew), in_degrees(her.turned / her.bones));
        if (!(s->apart[far_in].off <= far)) { far = s->apart[far_in].off; far_of = s; far_at = far_in; }
        if (!(s->apart[turned_in].askew <= turned)) { turned = s->apart[turned_in].askew; turned_of = s; turned_at = turned_in; }
        all.bones += her.bones; all.others += her.others; all.faces += her.faces; all.far += her.far; all.turned += her.turned;
    }
    if (!all.others && !all.faces) printf("They are the same BIT BY BIT: all %lld numbers of %lld bones in their frames, and all faces.\n", all.bones * NUMBERS_OF_A_BONE, all.bones);
    else printf("They are NOT the same bit by bit: %lld of %lld numbers of the bones differ, and %lld of the faces.\n", all.others, all.bones * NUMBERS_OF_A_BONE, all.faces);
    printf("The largest distance between a bone's two places is %.3g mm, the mean of all %.3g mm", in_mm(far), in_mm(all.far / all.bones));
    if (far == 0) printf(".\n"); else { printf(": "); name_bone(d, far_of, far_of->apart[far_at].off_bone, timeline + far_at); }
    printf("The largest angle between its two turns is %.3g degrees, the mean of all %.3g", in_degrees(turned), in_degrees(all.turned / all.bones));
    if (turned == 0) printf(".\n"); else { printf(": "); name_bone(d, turned_of, turned_of->apart[turned_at].askew_bone, timeline + turned_at); }
}

static struct p_test ask(const struct dances *d, int frames, bool turns)
{
    const int pieces = (frames + PIECE - 1) / PIECE;
    double *samples = room_for((size_t)pieces * d->count, sizeof *samples);
    for (int i = 0; i < d->count; i++) for (int f = 0; f < frames; f++) {
        const struct frame_apart *a = &d->those[i].apart[f];
        const double is = turns ? in_degrees(a->askew) : in_mm(a->off);
        double *most = &samples[i * pieces + f / PIECE];
        if (!(is <= *most)) *most = is;
    }
    struct p_test r = p_test_of(samples, pieces * d->count, turns ? TURN_BOUND : PLACE_BOUND);
    free(samples);
    return r;
}
static const char *verdict(bool passes) { return passes ? "PASSES" : "FAILS"; }
static void say_test(const struct p_test *r, const char *what, const char *unit, double bound)
{
    printf("%s, against %g %s: %d samples, mean %.3g, spread %.3g, largest %.3g, %d at the bound or above\n", what, bound, unit, r->count, r->mean, r->spread, r->largest, r->above);
    printf("  %-7s the t-test: t = %g with %d degrees of freedom, p = %.3g that the mean lies at the bound or above; below %.3g is asked for\n", verdict(r->mean_passes), r->t, r->count - 1, r->p, 1 - CONFIDENCE);
    if (r->above) printf("  %-7s without any distribution: %d pieces are above the bound, and none may be\n", verdict(false), r->above);
    else printf("  %-7s without any distribution: with %.1f %% confidence at most %.2f %% of all such pieces lie above the bound; %.0f %% may\n", r->share_passes ? "PASSES" : "TOO FEW", CONFIDENCE * 100, r->share * 100, MOST_ABOVE * 100);
}

static int say(const struct dances *d, int frames, int timeline)
{
    say_numbers(d, frames, timeline);
    printf("The test at %.1f %%: of each dancer in each outfit the largest of any bone in each %d frames is a sample.\n", CONFIDENCE * 100, PIECE);
    const struct p_test places = ask(d, frames, false), turns = ask(d, frames, true);
    say_test(&places, "Places", "mm", PLACE_BOUND);
    say_test(&turns, "Turns", "degrees", TURN_BOUND);
    if (!places.mean_passes || !turns.mean_passes || places.above || turns.above) { printf("THEY ARE NOT THE SAME.\n"); return NOT_THE_SAME; }
    if (places.share_passes && turns.share_passes) { printf("They are the same as far as anybody could see: all four pass.\n"); return SAME; }
    printf("IT CANNOT BE SAID WITH THAT CONFIDENCE: nothing speaks against it, but %d pieces are too few, however alike they are; it takes %d. Ask for a longer stretch.\n", places.count, p_test_needs());
    return TOO_SHORT;
}

int wmain(int count, wchar_t **word)
{
    static struct dances dances;
    struct asked asked = { 0 };
    struct frames stretch;
    wchar_t own_dance[MAX_PATH], own_data[MAX_PATH];
    char why[REASON_ROOM];
    setlocale(LC_CTYPE, ".UTF8");
    if (!take_words(count, word, &asked)) return CANNOT;
    const bool of_accepted = asked.section && !_wcsicmp(asked.section, L"accepted");
    if (!asked.section || !(of_accepted ? asked.dance : asked.against)) return stop("same <section>|all|<first>-<last> --against <dance text> [--dance <file>] [--data <folder>]\nsame accepted --dance <dance text> [--against <the accepted one>] [--data <folder>]");
    if (!asked.dance || !asked.against) { if (!place_of_dance(own_dance, why)) return stop(why); *(asked.dance ? &asked.against : &asked.dance) = own_dance; }
    if (!asked.data) { if (!place_beside(L"data", own_data, why)) return stop(why); asked.data = own_data; }
    const struct dance_text *one = open_text(asked.against), *other = one ? open_text(asked.dance) : NULL;
    if (!other) return CANNOT;
    if (!dances_open(&dances, one, other, asked.data, why)) return stop(why);
    const int begins = dance_text_frame(one->begins);
    if (begins != dance_text_frame(other->begins)) return stop("The two dances do not begin at the same moment of the song.");
    if (of_accepted) {
        printf("What is accepted in %ls, in %ls:\n", asked.against, asked.dance);
        const enum accepted_is is = accepted_say(&dances, begins);
        return is == ALL_KEPT ? SAME : is == NOT_KEPT ? NOT_THE_SAME : CANNOT;
    }
    if (!find_stretch(one, asked.section, (struct frames){ begins, begins + dances.frames - 1 }, &stretch, why)) return stop(why);
    dances_hold(&dances, stretch.first - begins, stretch.last - begins);
    printf("Frames %d to %d: %ls against %ls\n", stretch.first, stretch.last, asked.dance, asked.against);
    return say(&dances, stretch.last - stretch.first + 1, stretch.first);    /* what is open goes with the program */
}
