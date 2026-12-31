/* differs.c: finds the stretches in which ours is too far off what the maps have, and tells them.
 * In:     the numbers of each picture, or why there are none
 * Out:    a list of places, those that the owner asked for apart, and what was not looked at
 * Test:   tests/6_check/test_maps_told.c */
#include "differs.h"
#include "memory.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ONE_PLACE = 20, NOT_ASKED = -1 };         /* frames, a third of a second: with no more between them two stretches are one place to look at */

/* Which line owner-asked holds for most of these frames; it has to hold for half of them. */
static int asked_there(const struct scene *s, int dancer, unsigned parts, struct frames frames)
{
    int best = NOT_ASKED, most = 0;
    for (int i = 0; i < s->text->asked_count; i++) {
        const struct asked_text *a = &s->text->asked[i];
        const struct frames there = scene_frames(s, a->frames);
        const int both = min(there.last, frames.last) - max(there.first, frames.first) + 1;
        if (a->who & 1u << dancer && a->parts & parts && both > most) { most = both; best = i; }
    }
    return 2 * most >= frames.last - frames.first + 1 ? best : NOT_ASKED;
}

void differs_add(struct told *t, const struct scene *s, int dancer, unsigned parts, const char *who, int first, const struct differs_at *row, int count)
{
    int began = -1, places_before = t->count;
    for (int i = 0; i < count; i++) if (row[i].why) t->not_looked[row[i].why]++; else t->looked++;
    for (int i = 0; i <= count; i++) {
        const bool too_far = i < count && !row[i].why && fabs(row[i].off) > t->use->most;
        if (began >= 0 && (!too_far || row[i].off * row[began].off < 0)) {
            if (i - began >= t->use->least) {
                struct place_told place = { dancer, parts, "", { first + began * t->use->each, first + (i - 1) * t->use->each } };
                strcpy_s(place.who, WHO_ROOM, who);
                for (int k = began; k < i; k++) if (fabs(row[k].off) >= fabs(place.worst.off)) { place.worst = row[k]; place.at = first + k * t->use->each; }
                struct place_told *last = t->count > places_before ? &t->places[t->count - 1] : NULL;
                if (last && place.frames.first - last->frames.last <= ONE_PLACE && last->worst.off * place.worst.off > 0) {
                    last->frames.last = place.frames.last;
                    if (fabs(place.worst.off) > fabs(last->worst.off)) { last->worst = place.worst; last->at = place.at; }
                } else {
                    t->places = more_room(t->places, t->count, sizeof *t->places);
                    t->places[t->count++] = place;
                }
            }
            began = -1;
        }
        if (too_far && began < 0) began = i;
    }
    for (int i = places_before; i < t->count; i++) t->places[i].asked = asked_there(s, dancer, parts, t->places[i].frames);
}

static int by_moment(const void *a, const void *b)
{
    const struct place_told *p = a, *q = b;
    return p->frames.first != q->frames.first ? p->frames.first - q->frames.first : p->dancer != q->dancer ? p->dancer - q->dancer : strcmp(p->who, q->who);
}
static int count_asked(const struct told *t)
{
    int count = 0;
    for (int i = 0; i < t->count; i++) count += t->places[i].asked != NOT_ASKED;
    return count;
}
static void say_places(const struct told *t, const struct dance_text *text, says_place says, bool asked)
{
    for (int i = 0; i < t->count; i++) {
        const struct place_told *p = &t->places[i];
        char what[PLACE_ROOM] = "";
        if ((p->asked != NOT_ASKED) != asked) continue;
        says(p, what);
        printf("      ");
        say_moment(p->frames, text, true);
        printf(", most in %d: %.0f %s  %s%s", p->at + dance_text_frame(text->begins), fabs(p->worst.off) * t->use->units, t->use->unit, p->who, what);
        if (asked) {
            const struct asked_text *a = &text->asked[p->asked];
            printf("; line %d%s%s: %s", a->line, a->file[0] ? " of " : "", a->file, a->what);
        }
        printf("\n");
    }
}

void differs_say(struct told *t, const struct dance_text *text, says_place says)
{
    long long all = t->looked;
    for (int w = 0; w < WHY_NOTS; w++) all += t->not_looked[w];
    const int asked = count_asked(t);
    if (t->count) qsort(t->places, t->count, sizeof *t->places, by_moment);
    printf("  %s, by more than %.0f %s: ", t->use->what, t->use->most * t->use->units, t->use->unit);
    if (!t->looked) printf("NOTHING could be looked at\n");
    else printf("%d place%s to look at; %lld of %lld could be looked at, %.0f %%\n", t->count - asked, t->count - asked == 1 ? "" : "s", t->looked, all, 100.0 * t->looked / all);
    printf("    how far to trust it: %s\n", t->use->trust);
    say_places(t, text, says, false);
    if (asked) { printf("    otherwise than the video as the owner asked for it:\n"); say_places(t, text, says, true); }
    for (int w = 1; w < WHY_NOTS; w++) if (t->not_looked[w]) printf("    not looked at, %s: %lld\n", why_not_said(w), t->not_looked[w]);
}

void told_free(struct told *t)
{
    free(t->places);
    *t = (struct told){ 0 };
}
