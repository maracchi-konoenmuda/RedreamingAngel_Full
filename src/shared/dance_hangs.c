/* dance_hangs.c: reads the lines of a dance's text that say what of a dancer hangs how softly, on what of her it lies, what it is kept out of, and when it sways as in a clip.
 * In:     a line's word and what stands behind it, one line after another
 * Out:    what hangs, or in plain words what is wrong in a line
 * Test:   tests/3_swing/test_hang.c
 *         The lines sways are tested by tests/3_swing/test_sways.c, kept-off, goes-together and turns-at-most by tests/3_swing/test_kept_off.c. */
#include "dance_text.h"
#include <stdio.h>
#include <string.h>

static const double MOST_LONG = 1, MOST_THICK = 0.3;                      /* m; no limb or horn is that long or thick */
static const double MOST_BACK = 200, MOST_DOWN = 100, MOST_OFF = 0.2;    /* 1/s, m/s2 and m; far beyond anything that hangs on somebody */

static const char *take_hangs(struct dance_text *t, const char *said)
{
    static const char *const LIES[LIES_WORDS] = { "strand", "long", "ring", "tight", "on-her" };
    static const char HANGS[] = "hangs needs the name of settings, strand, long, ring, tight or on-her, and five numbers, as in: hangs Her_Skirt ring 15 0.95 0.3 21 0.012";
    struct hangs_text *h = &t->hangs[t->hangs_count - 1];
    char lies[16];
    int end = 0, word = 0;
    if (sscanf(said, "%63s %15s %lf %lf %lf %lf %lf %n", h->settings, lies, &h->back, &h->calmed, &h->air, &h->down, &h->off, &end) != 7 || !end || said[end]) return HANGS;
    while (word < LIES_WORDS && strcmp(lies, LIES[word])) word++;
    h->lies = (enum lies)word;
    bool right = word < LIES_WORDS && h->back > 0 && h->back <= MOST_BACK && h->calmed >= 0 && h->calmed <= 1 && h->air >= 0 && h->air <= MOST_BACK && h->down >= 0 && h->down <= MOST_DOWN && h->off >= 0 && h->off <= MOST_OFF;
    h->dancer = t->dancer_count - 1;
    return right ? NULL : HANGS;
}

static const char *take_hangs_too(struct dance_text *t, const char *said)
{
    static const char HANGS_TOO[] = "hangs-too needs a bone, the settings of a line \"hangs\" above it, and, if it keeps out of any bodies, the settings that name them, as in: hangs-too *_Ribbon_* Her_Hair Her_Skirt";
    struct hangs_too_text *h = &t->hangs_too[t->hangs_too_count - 1];
    int end = 0, line = 0, words = sscanf(said, "%63s %63s %n%63s %n", h->bones, h->like, &end, h->bodies, &end);
    if (words < 2 || !end || said[end]) return HANGS_TOO;
    h->dancer = t->dancer_count - 1;
    while (line < t->hangs_count && (t->hangs[line].dancer != h->dancer || strcmp(t->hangs[line].settings, h->like))) line++;
    return line < t->hangs_count ? NULL : HANGS_TOO;
}

static const char *take_turns_with(struct dance_text *t, const char *said)
{
    struct turns_with_text *w = &t->turns_with[t->turns_with_count - 1];
    int end = 0;
    w->dancer = t->dancer_count - 1;
    return sscanf(said, "%63s %63s %n", w->bone, w->with, &end) == 2 && end && !said[end] ? NULL : "turns-with needs a bone, and the one that it lies on, as in: turns-with Her_Belt_01 Her_Skirt_F_01";
}

static const char *take_lies_on(struct dance_text *t, const char *said, bool only_behind)
{
    struct lies_on_text *l = &t->lies_on[t->lies_on_count - 1];
    if (strlen(said) >= sizeof l->bones) return "lies-on and lies-on-back-of need the bones that carry what hair lies on, up to 255 letters in a line, as in: lies-on *Spine* *Hand";
    strcpy_s(l->bones, sizeof l->bones, said);
    l->only_behind = only_behind;
    l->dancer = t->dancer_count - 1;
    return NULL;
}

static const char *take_sways(struct dance_text *t, const char *said)
{
    struct sways_text *w = &t->sways[t->sways_count - 1];
    int end = 0;
    w->dancer = t->dancer_count - 1;
    bool right = sscanf(said, "%63s %d %d-%d by %lf comes %d goes %d %n", w->clip, &w->begins, &w->frames.first, &w->frames.last, &w->by, &w->comes, &w->goes, &end) == 7 && end && !said[end];
    right = right && w->begins >= 0 && w->frames.first >= 0 && w->frames.first <= w->frames.last && w->by > 0 && w->by <= 1 && w->comes >= 0 && w->comes <= LONGEST_WAY && w->goes >= 0 && w->goes <= LONGEST_WAY;
    return right ? NULL : "sways needs the end of a clip's name, the frame of it that she is in as the dance begins, from when until when, by which share up to 1, and in how many frames it comes and goes, 600 at most, "
                          "as in: sways Stand_Loop 80 570-1255 by 0.7 comes 40 goes 30";
}

static const char *take_kept_off(struct dance_text *t, const char *said)
{
    struct kept_off_text *k = &t->kept_off[t->kept_off_count - 1];
    double *n[] = { &k->from[0], &k->from[1], &k->from[2], &k->to[0], &k->to[1], &k->to[2], &k->from_thick, &k->to_thick };
    int end = 0;
    bool right = sscanf(said, "%63s %63s %lf %lf %lf %lf %lf %lf %lf %lf %n", k->settings, k->bone, n[0], n[1], n[2], n[3], n[4], n[5], n[6], n[7], &end) == 10 && end && !said[end];
    for (int i = 0; i < 6 && right; i++) right = *n[i] >= -MOST_LONG && *n[i] <= MOST_LONG;
    for (int i = 6; i < 8 && right; i++) right = *n[i] > 0 && *n[i] <= MOST_THICK;
    k->dancer = t->dancer_count - 1;
    return right ? NULL : "kept-off needs the name of settings, a bone, from where to where as that bone sees it, and how thick it is at each, all in metres, as in: kept-off Her_Hair Bip*L?Forearm 0 0 0 -0.2 0 0 0.045 0.03";
}

static const char *take_goes_together(struct dance_text *t, const char *said)
{
    struct goes_together_text *g = &t->goes_together[t->goes_together_count - 1];
    int end = 0;
    g->dancer = t->dancer_count - 1;
    return sscanf(said, "%63s %lf %n", g->settings, &g->shares, &end) == 2 && end && !said[end] && g->shares > 0 && g->shares <= MOST_BACK ? NULL : "goes-together needs the name of settings, and how fast one takes on the speed of the next, as in: goes-together Her_Hair 8";
}

static const char *take_turns_at_most(struct dance_text *t, const char *said)
{
    static const double DEGREES_ROUND = 180, HALF_ROUND_IS = 3.14159265358979323846;
    struct turns_at_most_text *m = &t->turns_at_most[t->turns_at_most_count - 1];
    double degrees = 0;
    int end = 0;
    bool right = sscanf(said, "%63s %lf %n", m->bones, &degrees, &end) == 2 && end && !said[end] && degrees > 0 && degrees <= DEGREES_ROUND;
    m->dancer = t->dancer_count - 1;
    m->most = degrees / DEGREES_ROUND * HALF_ROUND_IS;
    return right ? NULL : "turns-at-most needs the name of bones, and how many degrees each may turn from how it is drawn to hang, up to 180, as in: turns-at-most *_Hair_01 20";
}

bool dance_hangs_take(struct dance_text *t, const char *word, const char *said, const char **fault)
{
    static const char *const WORDS[] = { "hangs", "hangs-too", "turns-with", "lies-on", "lies-on-back-of", "sways", "kept-off", "goes-together", "turns-at-most" };
    enum { HANGS, HANGS_TOO, TURNS_WITH, LIES_ON, LIES_ON_BACK, SWAYS, KEPT_OFF, GOES_TOGETHER, TURNS_AT_MOST, ALL };
    int *const COUNTS[ALL] = { &t->hangs_count, &t->hangs_too_count, &t->turns_with_count, &t->lies_on_count, &t->lies_on_count, &t->sways_count, &t->kept_off_count, &t->goes_together_count, &t->turns_at_most_count }, which = 0;
    *fault = NULL;
    while (which < ALL && strcmp(word, WORDS[which])) which++;
    if (which == ALL) return false;
    if (!*said) *fault = "nothing stands after this word.";
    else if (!t->dancer_count) *fault = "a line \"dancer\" with a name has to come before this one.";
    else if (*COUNTS[which] == MOST_LOOKED_UP) *fault = "there are too many such lines; 256 are the most.";
    if (*fault) return true;
    ++*COUNTS[which];
    *fault = which == HANGS ? take_hangs(t, said) : which == HANGS_TOO ? take_hangs_too(t, said) : which == TURNS_WITH ? take_turns_with(t, said) : which == SWAYS ? take_sways(t, said) : which == KEPT_OFF ? take_kept_off(t, said) : which == GOES_TOGETHER ? take_goes_together(t, said) : which == TURNS_AT_MOST ? take_turns_at_most(t, said) : take_lies_on(t, said, which == LIES_ON_BACK);
    return true;
}
