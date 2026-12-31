/* rounds.c: works on the depth maps of all frames at once: asks the graphics card, or does it on some cores.
 * In:     of each frame the value of its map at each spot
 * Out:    lines, what most frames agree on, and how far the room moves; line_fit.h decides, for both
 * Test:   tests/1_maps/test_scale.c */
#include "rounds.h"
#include "card.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static struct {
    const float *seen;
    int frames, spots;
    float *agreed;                                           /* where the card does not do it */
    struct card_level *there;                                /* NULL: here */
} now;

static const float *row(int frame) { return now.seen + (size_t)frame * now.spots; }

/* The card has failed on the way: what it found so far is lost, so all of it is done here from the beginning of this question. */
static bool has_answered(bool did)
{
    card_has_answered();
    if (did) return true;
    card()->level_end(now.there);
    now.there = NULL;
    card_failed();
    return false;
}
#define ASK_CARD(question) (now.there && has_answered((card_is_asked(), card()->question)))

void rounds_begin(const float *seen, int frames, int spots)
{
    now.seen = seen;
    now.frames = frames;
    now.spots = spots;
    now.agreed = room_for(spots, sizeof *now.agreed);
    if (card() && !(now.there = card()->level_begin(seen, frames, spots))) card_failed();
}
void rounds_end(void)
{
    if (now.there) card()->level_end(now.there);
    free(now.agreed);
    memset(&now, 0, sizeof now);
}

static float middle_of_row(const float *values, int length, int count)    /* values: NAN for what does not count */
{
    struct middle m = middle_value(count);
    while (m.shift >= 0) {
        int heaps[MIDDLE_HEAPS] = { 0 };
        for (int n = 0; n < length; n++) {
            const int heap = is_number(values[n]) ? middle_heap(&m, values[n]) : -1;
            if (heap >= 0) heaps[heap]++;
        }
        middle_next(&m, heaps);
    }
    return from_ordered(m.found);
}

static struct line_fit fit_here(const float *v, const float *t, float *off)
{
    struct line_fit line = { 0 };
    for (int n = 0; n < now.spots; n++) line.spots += is_number(v[n]) && is_number(t[n]);
    for (int turn = 0; line.spots && turn < FIT_TURNS; turn++) {
        struct fit_sums lanes[FIT_LANES] = { 0 }, all = no_sums();
        for (int n = 0; n < now.spots; n++) if (is_number(v[n]) && is_number(t[n])) fit_add(&lanes[n % FIT_LANES], &line, turn, v[n], t[n]);
        for (int k = 0; k < FIT_LANES; k++) fit_add_sums(&all, &lanes[k]);
        fit_line(&line, &all);
        for (int n = 0; n < now.spots; n++) off[n] = is_number(v[n]) && is_number(t[n]) ? (float)fabs(off_line(&line, v[n], t[n])) : NAN;
        fit_off(&line, middle_of_row(off, now.spots, line.spots));
    }
    return line;
}
void rounds_fit(int first, int count, const float *targets, struct line_fit *to)
{
    if (ASK_CARD(level_fit(now.there, first, count, targets, to))) return;
    int i;
#pragma omp parallel for schedule(dynamic)
    for (i = 0; i < count; i++) {
        float *off = room_for(now.spots, sizeof *off);
        to[i] = fit_here(row(first + i), targets ? targets + (size_t)i * now.spots : now.agreed, off);
        free(off);
    }
}

void rounds_agree(const int *frames, int count, const struct line_fit *by, int least)
{
    if (now.there) {
        float *back = now.agreed;                            /* fetched too: if the card fails later, it is still known */
        if (ASK_CARD(level_agree(now.there, frames, count, by, least, back))) return;
    }
    int n;
#pragma omp parallel for schedule(static)
    for (n = 0; n < now.spots; n++) {
        float *values = room_for(count, sizeof *values);
        int there = 0;
        for (int k = 0; k < count; k++) {
            const float v = row(frames[k])[n];
            values[k] = is_number(v) ? (float)(by[k].a * v + by[k].b) : NAN;
            there += is_number(v);
        }
        now.agreed[n] = there >= least ? middle_of_row(values, count, there) : NAN;
        free(values);
    }
}

void rounds_apart(const struct line_fit *by, float *to)
{
    if (ASK_CARD(level_apart(now.there, by, to))) return;
    int i;
#pragma omp parallel for schedule(dynamic)
    for (i = 0; i < now.frames - 1; i++) {
        float *off = room_for(now.spots, sizeof *off);
        int there = 0;
        for (int n = 0; n < now.spots; n++) {
            off[n] = moved_at(&by[i], &by[i + 1], row(i)[n], row(i + 1)[n]);
            there += is_number(off[n]);
        }
        to[i] = there ? middle_of_row(off, now.spots, there) : NAN;
        free(off);
    }
}
