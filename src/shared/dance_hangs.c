/* dance_hangs.c: takes the lines of a dance's text apart that say what of a dancer hangs how softly, on what of her it lies, what it is kept out of, and when it sways as in a clip.
 * In:     a line's word and what stands behind it, one line after another
 * Out:    what hangs, or in plain words what is wrong in a line
 * Test:   tests/3_swing/test_hang.c
 *         The lines sways are tested by tests/3_swing/test_sways.c, kept-off, goes-together and turns-at-most by tests/3_swing/test_kept_off.c.
 *         What cannot be taken apart goes on empty, and is refused by dance_fill_hangs.c like all else that cannot be. */
#include "dance_fill.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static const char *take_hangs(struct dance_text *t, int her, const char *said)
{
    static const char *const LIES[LIES_WORDS] = { "strand", "long", "ring", "tight", "on-her" };
    struct hangs_text h = { .dancer = her };
    char lies[16];
    int end = 0, word = 0;
    if (sscanf(said, "%63s %15s %lf %lf %lf %lf %lf %n", h.settings, lies, &h.back, &h.calmed, &h.air, &h.down, &h.off, &end) != 7 || !end || said[end]) return fill_hangs(t, &(struct hangs_text){ 0 });
    while (word < LIES_WORDS && strcmp(lies, LIES[word])) word++;
    h.lies = (enum lies)word;
    return fill_hangs(t, &h);
}

static const char *take_hangs_too(struct dance_text *t, int her, const char *said)
{
    struct hangs_too_text h = { .dancer = her };
    int end = 0;
    const int words = sscanf(said, "%63s %63s %n%63s %n", h.bones, h.like, &end, h.bodies, &end);
    return fill_hangs_too(t, words < 2 || !end || said[end] ? &(struct hangs_too_text){ 0 } : &h);
}

static const char *take_turns_with(struct dance_text *t, int her, const char *said)
{
    struct turns_with_text w = { .dancer = her };
    int end = 0;
    return fill_turns_with(t, sscanf(said, "%63s %63s %n", w.bone, w.with, &end) == 2 && end && !said[end] ? &w : &(struct turns_with_text){ 0 });
}

static const char *take_lies_on(struct dance_text *t, int her, const char *said) { return fill_lies_on(t, her, false, said); }
static const char *take_lies_on_back(struct dance_text *t, int her, const char *said) { return fill_lies_on(t, her, true, said); }

static const char *take_sways(struct dance_text *t, int her, const char *said)
{
    struct sways_text w = { .dancer = her };
    int end = 0;
    const bool right = sscanf(said, "%63s %d %d-%d by %lf comes %d goes %d %n", w.clip, &w.begins, &w.frames.first, &w.frames.last, &w.by, &w.comes, &w.goes, &end) == 7 && end && !said[end];
    return fill_sways(t, right ? &w : &(struct sways_text){ 0 });
}

static const char *take_kept_off(struct dance_text *t, int her, const char *said)
{
    struct kept_off_text k = { .dancer = her };
    int end = 0;
    const bool right = sscanf(said, "%63s %63s %lf %lf %lf %lf %lf %lf %lf %lf %n", k.settings, k.bone, &k.from[0], &k.from[1], &k.from[2], &k.to[0], &k.to[1], &k.to[2], &k.from_thick, &k.to_thick, &end) == 10 && end && !said[end];
    return fill_kept_off(t, right ? &k : &(struct kept_off_text){ 0 });
}

static const char *take_goes_together(struct dance_text *t, int her, const char *said)
{
    struct goes_together_text g = { .dancer = her };
    int end = 0;
    return fill_goes_together(t, sscanf(said, "%63s %lf %n", g.settings, &g.shares, &end) == 2 && end && !said[end] ? &g : &(struct goes_together_text){ 0 });
}

static const char *take_turns_at_most(struct dance_text *t, int her, const char *said)
{
    char bones[TEXT_ROOM];
    double degrees = 0;
    int end = 0;
    const bool right = sscanf(said, "%63s %lf %n", bones, &degrees, &end) == 2 && end && !said[end];
    return fill_turns_at_most(t, her, right ? bones : "", degrees);
}

bool dance_hangs_take(struct dance_text *t, const char *word, const char *said, const char **fault)
{
    static const struct { const char *word; const char *(*take)(struct dance_text *t, int her, const char *said); } WORDS[] = {
        { "hangs", take_hangs }, { "hangs-too", take_hangs_too }, { "turns-with", take_turns_with }, { "lies-on", take_lies_on }, { "lies-on-back-of", take_lies_on_back }, { "sways", take_sways },
        { "kept-off", take_kept_off }, { "goes-together", take_goes_together }, { "turns-at-most", take_turns_at_most },
    };
    int which = 0;
    *fault = NULL;
    while (which < sizeof WORDS / sizeof WORDS[0] && strcmp(word, WORDS[which].word)) which++;
    if (which == sizeof WORDS / sizeof WORDS[0]) return false;
    *fault = !*said ? "nothing stands after this word." : !t->dancer_count ? "a line \"dancer\" with a name has to come before this one." : WORDS[which].take(t, t->dancer_count - 1, said);
    return true;
}
