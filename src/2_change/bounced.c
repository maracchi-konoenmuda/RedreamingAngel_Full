/* bounced.c: how somebody's hips go up and down on the beat.
 * In:     a change that is being made, with how she goes around it
 * Out:    of each frame how high her hips are against their own middle over a beat, and how far that goes as a rule
 * Test:   tests/2_change/test_change_bounce.c */
#include "bounced.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>

double *evened(const double *way, int count, int wide)    /* by a bell; beyond the ends it stays as it is there */
{
    double *to = room_for(count, sizeof *to);
    for (int f = 0; f < count; f++) {
        double sum = 0, all = 0;
        for (int k = -3 * wide; k <= 3 * wide; k++) { const double counts = exp(-0.5 * k * k / ((double)wide * wide)); all += counts; sum += counts * way[max(0, min(f + k, count - 1))]; }
        to[f] = sum / all;
    }
    return to;
}

double *hips_off(const struct change *c)
{
    const int all = c->count + 2 * SEEN_AROUND, hips = c->her->s.is[HIPS];
    double *high = room_for(all, sizeof *high), *off = room_for(c->count, sizeof *off);
    for (int f = 0; f < all; f++) {
        struct danced one;
        const bool is_own = change_frame(c, c->when.all.first + f - SEEN_AROUND, &one);
        high[f] = danced_is_at(&one, 0, hips).y;
        if (is_own) danced_free(&one);
    }
    double *middle = evened(high, all, A_BEAT);
    for (int f = 0; f < c->count; f++) off[f] = high[f + SEEN_AROUND] - middle[f + SEEN_AROUND];
    free(high);
    free(middle);
    return off;
}

double *as_a_rule(const double *off, int count)
{
    double *squares = room_for(count, sizeof *squares);
    for (int f = 0; f < count; f++) squares[f] = off[f] * off[f];
    double *rule = evened(squares, count, A_WHILE);
    for (int f = 0; f < count; f++) rule[f] = sqrt(2 * rule[f]);    /* of a way to and fro the highest point is so far off, against the middle of its squares */
    free(squares);
    return rule;
}
