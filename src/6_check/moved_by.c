/* moved_by.c: which lines "change" of the dance's text move a part of a dancer in some frames.
 * In:     the scene, the dancer, the parts of the body on which it hangs, and frames of the dance
 * Out:    the numbers of these lines, for a person
 * Test:   tests/6_check/test_steadiness.c */
#include "moved_by.h"
#include <stdio.h>
#include <string.h>

enum { MOST_NAMED = 4 };                  /* lines; whoever mends has to look at them all, and of more than so many the rest is only counted */

static unsigned parts_of(enum limb limb, int side)
{
    const unsigned hips = 1u << CHANGES_HIPS, chest = 1u << CHANGES_CHEST, legs = 1u << CHANGES_LEFT_LEG | 1u << CHANGES_RIGHT_LEG | 1u << CHANGES_LEFT_FOOT | 1u << CHANGES_RIGHT_FOOT;
    switch (limb) {
    case LIMB_LEG: return 1u << (CHANGES_LEFT_LEG + side) | 1u << (CHANGES_LEFT_FOOT + side) | hips;
    case LIMB_ARM: return 1u << (CHANGES_LEFT_ARM + side) | 1u << (CHANGES_LEFT_HAND + side) | chest;
    case LIMB_LEGS: case LIMB_HIPS: return legs | hips;
    case LIMB_CHEST: return chest | hips;
    default: return 1u << CHANGES_HEAD | chest;
    }
}
static bool lies_in(int frame, struct frames f) { return frame >= f.first && frame <= f.last; }

void moved_by_lines(const struct scene *s, int dancer, enum limb limb, int side, struct frames frames, char what[WHO_ROOM])
{
    const struct dance_text *t = s->text;
    const int begins = dance_text_frame(t->begins);
    const struct frames there = { frames.first + begins, frames.last + begins };
    const unsigned parts = parts_of(limb, side);
    int count = 0, named = 0;
    for (int turns = 1; turns >= 0; turns--) for (int i = 0; i < t->change_count; i++) {    /* first those that come or go there */
        const struct change_text *c = &t->changes[i];
        const bool touches = c->frames.first <= there.last && c->frames.last >= there.first, comes_or_goes = lies_in(c->frames.first, there) || lies_in(c->frames.last, there);
        if (!(c->who & 1u << dancer) || !(c->parts & parts) || !touches || comes_or_goes != (bool)turns) continue;
        if (count++ >= MOST_NAMED) continue;
        const size_t length = strlen(what);
        if (_snprintf_s(what + length, WHO_ROOM - length, _TRUNCATE, "%s%d%s%s", named ? ", " : "; moved by line ", c->line, c->file[0] ? " of " : "", c->file) > 0) named++;
    }
    const size_t length = strlen(what);
    if (count > named) _snprintf_s(what + length, WHO_ROOM - length, _TRUNCATE, " and %d more", count - named);
    if (!count) _snprintf_s(what + length, WHO_ROOM - length, _TRUNCATE, "; no line moves it");
}
