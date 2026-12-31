/* accepted.c: whether a dance still is, bit by bit, what the owner has accepted: every frame that the accepted dance itself says is so.
 * In:     two dances side by side, the accepted one first
 * Out:    of each stretch of accepted frames which sections it is of, and what in it is another; in the end whether nothing is
 * Test:   tests/6_same/test_same.c
 *
 * Nothing is allowed here, not even what nobody could see: an accepted section is copied and never worked out anew, so a last bit that differs says that somebody touched it. Which frames these are
 * is asked of free_frames.c, by which every step knows what it has to leave alone. */
#include "accepted.h"
#include "even.h"
#include "exact.h"
#include "free_frames.h"
#include <stdio.h>
#include <stdlib.h>
#undef far                                   /* a word of 16-bit Windows */

static void name_sections(const struct dance_text *t, int first, int last)
{
    int count = 0;
    for (int i = 0; i < t->section_count; i++) {
        const int from = dance_text_first_frame(t, t->sections[i].first), until = i + 1 < t->section_count ? dance_text_first_frame(t, t->sections[i].last + 1) - 1 : last;
        if (from <= last && until >= first) printf("%s%s", count++ ? ", " : "", t->sections[i].name);
    }
}

/* One dancer in one outfit in a stretch. False if anything of hers is another. */
static bool say_hers(const struct dances *d, const struct side_by_side *s, int frames, int timeline)
{
    long long others = 0;
    int count = 0, first = -1, furthest = 0;
    for (int f = 0; f < frames; f++) {
        if (s->apart[f].others && first < 0) first = f;
        if (!(s->apart[f].off <= s->apart[furthest].off)) furthest = f;
        count += s->apart[f].others != 0;
        others += s->apart[f].others;
    }
    if (!others && !s->faces) return true;
    printf("    %s, %s: %lld numbers of her bones are others", d->texts[ONE]->dancers[s->dancer].name, OUTFIT_NAMES[s->outfit], others);
    if (count) printf(", in %d frames from %d on", count, timeline + first);
    if (s->apart[furthest].off > 0) printf(", up to %.3g mm at %s in frame %d", s->apart[furthest].off * 1000, s->character.bones[s->apart[furthest].off_bone].name, timeline + furthest);
    printf("; and %d of her face\n", s->faces);
    return false;
}

static bool say_stretch(struct dances *d, int first, int last, int begins)    /* first, last: frames of the dance */
{
    bool kept = true;
    dances_hold(d, first, last);
    printf("  %d-%d, ", first + begins, last + begins);
    name_sections(d->texts[ONE], first + begins, last + begins);
    printf("\n");
    for (int i = 0; i < d->count; i++) {
        kept &= say_hers(d, &d->those[i], last - first + 1, first + begins);
        free(d->those[i].apart);
        d->those[i].apart = NULL;
    }
    return kept;
}

/* Her files know nothing of where she stands. */
static bool say_marks(const struct dances *d)
{
    bool kept = true;
    for (int i = 0; i < d->texts[ONE]->dancer_count; i++) {
        const struct dancer_text *was = &d->texts[ONE]->dancers[i], *is = &d->texts[OTHER]->dancers[i];
        if (was->mark_x == is->mark_x && was->mark_z == is->mark_z) continue;
        printf("    %s stands elsewhere: her mark is %g %g, and was %g %g\n", was->name, is->mark_x, is->mark_z, was->mark_x, was->mark_z);
        kept = false;
    }
    return kept;
}

enum accepted_is accepted_say(struct dances *d, int begins)
{
    int frames = 0, stretches = 0;
    for (int i = 0; i < d->count; i++) if (d->those[i].dances[ONE].clip.frames != d->those[i].dances[OTHER].clip.frames) {
        printf("THE DANCES ARE NOT EQUALLY LONG: %u frames, and %u were accepted\n", d->those[i].dances[OTHER].clip.frames, d->those[i].dances[ONE].clip.frames);
        return NOT_KEPT;
    }
    bool *is_free = free_frames(d->texts[ONE], d->frames), *is_accepted = is_free, kept = say_marks(d);
    for (int f = 0; f < d->frames; f++) is_accepted[f] = !is_free[f];
    for (struct run r = { 0 }; next_run(is_accepted, d->frames, &r); stretches++) {
        kept &= say_stretch(d, r.first, r.after - 1, begins);
        frames += r.after - r.first;
    }
    free(is_accepted);
    if (!stretches) { printf("The dance that this one is held against has nothing that is accepted.\n"); return NOTHING_ACCEPTED; }
    printf(kept ? "What was accepted is as it was, bit by bit: %d frames in %d stretches, all dancers in both outfits, with their faces and marks.\n" : "WHAT WAS ACCEPTED IS ANOTHER NOW, somewhere in these %d frames in %d stretches.\n", frames, stretches);
    return kept ? ALL_KEPT : NOT_KEPT;
}
