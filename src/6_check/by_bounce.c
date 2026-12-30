/* by_bounce.c: the check of how far her hips go up and down on the beat, held against her dancer's.
 * In:     the scene
 * Out:    who keeps too little of the dancer's bounce and in which frames, with the lines of the dance's text that move her there, and what it could not look at
 * Test:   tests/6_check/test_bounce.c
 *
 * Hips that go half as far as the dancer's are never far from where they should be, and in the right place on every second beat. Only over some beats together is it seen: what is left of
 * their height once its slow way is taken out, as a mean over all that is near. */
#include "all_held.h"
#include "checks.h"
#include "even.h"
#include "exact.h"
#include "limits.h"
#include "memory.h"
#include "moved_by.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static const double SLOW_WAY = 0.5, NEAR_BY = 1;     /* beats, the sigma of a bell curve: over the first a way down to a crouch is no bounce, and over the second one dip counts no more than what is round it */
static const double FAR_FOR_ONE = 2.8284;            /* so many times the spread of an even swing it goes from its lowest to its highest: 2 roots of 2 */
enum { GUESSED_BESIDE = FRAMES_A_SECOND / 10 };      /* frames; so far a guess goes over into what is seen as the reading is evened out */
static const double SEEN_ENOUGH = 0.5;               /* of what is near by, each frame by how near it is */
enum { FOR_BEATS = 2 };                              /* it has to last so long, or it is one move and no bounce */

struct bounces { const struct scene *scene; int dancer, first; const double *hers, *theirs; };
static void say_bounce(const void *of, int at, char what[WHO_ROOM])
{
    const struct bounces *b = of;
    sprintf_s(what, WHO_ROOM, "%.0f cm up and down, the dancer's %.0f", b->hers[at] * FAR_FOR_ONE * 100, b->theirs[at] * FAR_FOR_ONE * 100);
    moved_by_lines(b->scene, b->dancer, LIMB_HIPS, LEFT, (struct frames){ b->first + at, b->first + at }, what);
}

static double hips_high(const struct vec j[JOINTS]) { return (j[joint_of(THIGH, LEFT)].y + j[joint_of(THIGH, RIGHT)].y) / 2; }

/* Whether all frames round it are seen: where the dancer goes behind another or comes out, the reading is already or still a guess. */
static void take_sure(const bool *seen, int count, bool *sure)
{
    for (int i = 0; i < count; i++) {
        sure[i] = true;
        for (int k = max(i - GUESSED_BESIDE, 0); k <= min(i + GUESSED_BESIDE, count - 1); k++) sure[i] &= seen[k];
    }
}
/* What is no more than guessed goes on a straight line, or it would pull the slow way of what is beside it along. */
static void bridge(double *high, const bool *sure, int count)
{
    int last = -1;                                   /* that was seen */
    for (int i = 0; i < count; i++) {
        if (!sure[i]) continue;
        for (int k = last + 1; k < i; k++) high[k] = last < 0 ? high[i] : high[last] + (high[i] - high[last]) * (k - last) / (i - last);
        last = i;
    }
    if (last >= 0) for (int k = last + 1; k < count; k++) high[k] = high[last];
}

/* high: m, frame by frame; only sure frames count, for both alike, and shares says how much of what is near by they are.
 * spread: m; how far it is from its slow way, as the root of the mean of the squares near by. */
static void bounce_of(double *high, const bool *sure, const double *shares, int count, double beat, double *spread)
{
    double *slow = room_for(count, sizeof *slow);
    bridge(high, sure, count);
    even_softly(high, count, SLOW_WAY * beat, slow);
    for (int i = 0; i < count; i++) slow[i] = sure[i] ? (high[i] - slow[i]) * (high[i] - slow[i]) : 0;
    even_softly(slow, count, NEAR_BY * beat, spread);
    for (int i = 0; i < count; i++) spread[i] = shares[i] > 0 ? sqrt(spread[i] / shares[i]) : 0;
    free(slow);
}

static void compare_bounce(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    const int count = all.count;
    const double beat = 60 / s->text->tempo * FRAMES_A_SECOND;
    double *high[2], *spread[2], *even = room_for(count, sizeof *even), *counts = room_for(count, sizeof *counts), *shares = room_for(count, sizeof *shares);    /* hers, the dancer's */
    bool *shown = room_for(count, sizeof *shown), *sure = room_for(count, sizeof *sure), *judged = room_for(count, sizeof *judged), *bounces = room_for(count, sizeof *bounces), any = false;
    char who[WHO_ROOM];
    for (int k = 0; k < 2; k++) { high[k] = room_for(count, sizeof *high[k]); spread[k] = room_for(count, sizeof *spread[k]); }
    for (int i = 0; i < count; i++) {
        const struct held *h = &all.at[i];
        if (!h->laid) continue;
        high[0][i] = hips_high(h->hers) * h->as_long;        /* as if she were as large as the dancer */
        high[1][i] = hips_high(h->theirs);
        shown[i] = all.there[i] && (h->laid->shown[joint_of(THIGH, LEFT)][h->picture] || h->laid->shown[joint_of(THIGH, RIGHT)][h->picture]);    /* one of both is enough: they go up together */
    }
    take_sure(shown, count, sure);
    for (int i = 0; i < count; i++) counts[i] = sure[i];
    even_softly(counts, count, NEAR_BY * beat, shares);
    for (int i = 0; i < count; i++) { judged[i] = all.there[i] && shares[i] >= SEEN_ENOUGH; any |= judged[i] && in_section(s, t, i, i + 1); }
    for (int k = 0; k < 2; k++) all_held_whole(&all, t, 1, high[k]);
    even_softly(high[0], count, JOINTS_EVENED, even);        /* the dancer's are even already */
    bounce_of(even, sure, shares, count, beat, spread[0]);
    bounce_of(high[1], sure, shares, count, beat, spread[1]);
    for (int i = 0; i < count; i++) {
        bounces[i] = judged[i] && spread[1][i] > BOUNCES_FROM;
        all.much[i] = bounces[i] ? (float)(spread[0][i] / spread[1][i]) : 0;
    }
    sprintf_s(who, WHO_ROOM, "%.80s's hips", s->text->dancers[dancer].name);
    found_where(found, &(struct along){ .much = all.much, .there = bounces, .from = t->first, .count = count, .says = say_bounce, .of = &(struct bounces){ s, dancer, t->first, spread[0], spread[1] }, .short_is_nothing = true },
                (int)(FOR_BEATS * beat), outfit, who);
    if (!any) nothing_to_compare(t, found, outfit, who, "as the dancer is never seen there for long enough");
    else all_held_hidden(s, t, &all, judged, found, outfit, who);
    for (int k = 0; k < 2; k++) { free(high[k]); free(spread[k]); }
    free(even);
    free(counts);
    free(shares);
    free(shown);
    free(sure);
    free(judged);
    free(bounces);
    all_held_free(&all);
}
void look_for_little_bounce(const struct scene *s, struct found *found) { by_the_video(s, found, compare_bounce); }
