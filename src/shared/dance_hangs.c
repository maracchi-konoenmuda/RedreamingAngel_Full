/* dance_hangs.c: reads the lines of a dance's text that say what of a dancer hangs how softly, on what of her it lies, and when it sways as in a clip.
 * In:     a line's word and what stands behind it, one line after another
 * Out:    what hangs, or in plain words what is wrong in a line
 * Test:   tests/3_swing/test_hang.c
 *         The lines sways are tested by tests/3_swing/test_sways.c. */
#include "dance_text.h"
#include <stdio.h>
#include <string.h>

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

bool dance_hangs_take(struct dance_text *t, const char *word, const char *said, const char **fault)
{
    static const char *const WORDS[] = { "hangs", "hangs-too", "turns-with", "lies-on", "lies-on-back-of", "sways" };
    enum { HANGS, HANGS_TOO, TURNS_WITH, LIES_ON, LIES_ON_BACK, SWAYS, ALL };
    int *const COUNTS[ALL] = { &t->hangs_count, &t->hangs_too_count, &t->turns_with_count, &t->lies_on_count, &t->lies_on_count, &t->sways_count }, which = 0;
    *fault = NULL;
    while (which < ALL && strcmp(word, WORDS[which])) which++;
    if (which == ALL) return false;
    if (!*said) *fault = "nothing stands after this word.";
    else if (!t->dancer_count) *fault = "a line \"dancer\" with a name has to come before this one.";
    else if (*COUNTS[which] == MOST_LOOKED_UP) *fault = "there are too many such lines; 256 are the most.";
    if (*fault) return true;
    ++*COUNTS[which];
    *fault = which == HANGS ? take_hangs(t, said) : which == HANGS_TOO ? take_hangs_too(t, said) : which == TURNS_WITH ? take_turns_with(t, said) : which == SWAYS ? take_sways(t, said) : take_lies_on(t, said, which == LIES_ON_BACK);
    return true;
}
