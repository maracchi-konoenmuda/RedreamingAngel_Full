/* dance_fill_hangs.c: puts what a dance says of all that hangs on a dancer into the structure that all programs go by, and refuses what cannot be: how softly it hangs, on what of her it lies, what it is kept out of, and when it sways as in a clip.
 * In:     one thing that is said of it, already taken apart
 * Out:    what hangs, or in plain words what is wrong with what was said
 * Test:   tests/shared/test_whole_dance.c
 *         What a text may say of it is tested by tests/3_swing/test_hang.c, test_sways.c and test_kept_off.c. */
#include "dance_fill.h"
#include "exact.h"
#include <string.h>

static const double MOST_LONG = 1, MOST_THICK = 0.3;                      /* m; no limb or horn is that long or thick */
static const double MOST_BACK = 200, MOST_DOWN = 100, MOST_OFF = 0.2;    /* 1/s, m/s2 and m; far beyond anything that hangs on somebody */
static const char TOO_MANY[] = "there are too many such lines; 256 are the most.";

static bool is_one_name(const char *name) { return *name && !strpbrk(name, " \t"); }    /* with a blank in it nothing in a file is called so */

const char *fill_hangs(struct dance_text *t, const struct hangs_text *h)
{
    if (t->hangs_count == MOST_LOOKED_UP) return TOO_MANY;
    if (!is_one_name(h->settings) || h->lies < 0 || h->lies >= LIES_WORDS || !(h->back > 0 && h->back <= MOST_BACK && h->calmed >= 0 && h->calmed <= 1 && h->air >= 0 && h->air <= MOST_BACK && h->down >= 0 && h->down <= MOST_DOWN && h->off >= 0 && h->off <= MOST_OFF))
        return "hangs needs the name of settings, strand, long, ring, tight or on-her, and five numbers, as in: hangs Her_Skirt ring 15 0.95 0.3 21 0.012";
    t->hangs[t->hangs_count++] = *h;
    return NULL;
}

const char *fill_hangs_too(struct dance_text *t, const struct hangs_too_text *h)
{
    int line = 0;
    if (t->hangs_too_count == MOST_LOOKED_UP) return TOO_MANY;
    while (line < t->hangs_count && (t->hangs[line].dancer != h->dancer || strcmp(t->hangs[line].settings, h->like))) line++;
    if (!is_one_name(h->bones) || line == t->hangs_count || strpbrk(h->bodies, " \t"))
        return "hangs-too needs a bone, the settings of a line \"hangs\" above it, and, if it keeps out of any bodies, the settings that name them, as in: hangs-too *_Ribbon_* Her_Hair Her_Skirt";
    t->hangs_too[t->hangs_too_count++] = *h;
    return NULL;
}

const char *fill_turns_with(struct dance_text *t, const struct turns_with_text *w)
{
    if (t->turns_with_count == MOST_LOOKED_UP) return TOO_MANY;
    if (!is_one_name(w->bone) || !is_one_name(w->with)) return "turns-with needs a bone, and the one that it lies on, as in: turns-with Her_Belt_01 Her_Skirt_F_01";
    t->turns_with[t->turns_with_count++] = *w;
    return NULL;
}

const char *fill_lies_on(struct dance_text *t, int her, bool only_behind, const char *bones)
{
    struct lies_on_text *l = &t->lies_on[t->lies_on_count];
    if (t->lies_on_count == MOST_LOOKED_UP) return TOO_MANY;
    if (!*bones || strlen(bones) >= sizeof l->bones) return "lies-on and lies-on-back-of need the bones that carry what hair lies on, up to 255 letters in a line, as in: lies-on *Spine* *Hand";
    strcpy_s(l->bones, sizeof l->bones, bones);
    l->only_behind = only_behind;
    l->dancer = her;
    t->lies_on_count++;
    return NULL;
}

const char *fill_sways(struct dance_text *t, const struct sways_text *w)
{
    if (t->sways_count == MOST_LOOKED_UP) return TOO_MANY;
    if (!is_one_name(w->clip) || !(w->begins >= 0 && w->frames.first >= 0 && w->frames.first <= w->frames.last && w->by > 0 && w->by <= 1 && w->comes >= 0 && w->comes <= LONGEST_WAY && w->goes >= 0 && w->goes <= LONGEST_WAY))
        return "sways needs the end of a clip's name, the frame of it that she is in as the dance begins, from when until when, by which share up to 1, and in how many frames it comes and goes, 600 at most, "
               "as in: sways Stand_Loop 80 570-1255 by 0.7 comes 40 goes 30";
    t->sways[t->sways_count++] = *w;
    return NULL;
}

const char *fill_kept_off(struct dance_text *t, const struct kept_off_text *k)
{
    if (t->kept_off_count == MOST_LOOKED_UP) return TOO_MANY;
    bool right = is_one_name(k->settings) && is_one_name(k->bone) && k->from_thick > 0 && k->from_thick <= MOST_THICK && k->to_thick > 0 && k->to_thick <= MOST_THICK;
    for (int i = 0; i < 3; i++) right = right && k->from[i] >= -MOST_LONG && k->from[i] <= MOST_LONG && k->to[i] >= -MOST_LONG && k->to[i] <= MOST_LONG;
    if (!right) return "kept-off needs the name of settings, a bone, from where to where as that bone sees it, and how thick it is at each, all in metres, as in: kept-off Her_Hair Bip*L?Forearm 0 0 0 -0.2 0 0 0.045 0.03";
    t->kept_off[t->kept_off_count++] = *k;
    return NULL;
}

const char *fill_goes_together(struct dance_text *t, const struct goes_together_text *g)
{
    if (t->goes_together_count == MOST_LOOKED_UP) return TOO_MANY;
    if (!is_one_name(g->settings) || !(g->shares > 0 && g->shares <= MOST_BACK)) return "goes-together needs the name of settings, and how fast one takes on the speed of the next, as in: goes-together Her_Hair 8";
    t->goes_together[t->goes_together_count++] = *g;
    return NULL;
}

const char *fill_turns_at_most(struct dance_text *t, int her, const char *bones, double degrees)
{
    static const double DEGREES_ROUND = 180;          /* half a round */
    struct turns_at_most_text *m = &t->turns_at_most[t->turns_at_most_count];
    if (t->turns_at_most_count == MOST_LOOKED_UP) return TOO_MANY;
    if (!is_one_name(bones) || strlen(bones) >= sizeof m->bones || !(degrees > 0 && degrees <= DEGREES_ROUND))
        return "turns-at-most needs the name of bones, and how many degrees each may turn from how it is drawn to hang, up to 180, as in: turns-at-most *_Hair_01 20";
    strcpy_s(m->bones, sizeof m->bones, bones);
    m->dancer = her;
    m->most = degrees / DEGREES_ROUND * HALF_ROUND;
    t->turns_at_most_count++;
    return NULL;
}
