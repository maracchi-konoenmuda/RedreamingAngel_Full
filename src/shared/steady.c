/* steady.c: makes one reading of the three ways, by how steady each of them is.
 * In:     a dancer as each of the three ways has them, picture by picture
 * Out:    where the joints are and how they are turned, those made one, in which a way counts the less the more it shakes round that picture
 * Test:   tests/2_carry/test_carry.c
 *
 * One way may lose a head or a foot for a picture, again and again, while the others see well. By the mean of all three a dancer who stands still would twitch by a third
 * of that. Where all three are as steady, as mostly, it is their mean. */
#include "steady.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

enum { STEADY_EVENED = 15, SURER = 2 };               /* pictures: over so many it is seen how steady a way is; and a way that shakes twice as much counts a quarter, and that by this power */
static const double LEAST_SHAKE = 0.0005;             /* m, from one picture to the next: below that all are alike */

/* How much each way shakes round a picture: how far its joints change their way, against her hips, from one picture to the next. Dancing does so too, but in all three alike. */
static double *way_shakes(const struct seen *s, const struct seen_way *w)
{
    double *raw = room_for(s->pictures, sizeof *raw), *even = room_for(s->pictures, sizeof *even);
    for (int p = 1; p + 1 < s->pictures; p++) for (int i = 1; i < s->joints; i++) {
        double sum = 0;
        for (int k = 0; k < 3; k++) {
            double at[3];
            for (int d = -1; d <= 1; d++) { const double (*row)[3] = (const double (*)[3])w->places + (size_t)(p + d) * s->joints; at[d + 1] = row[i][k] - row[0][k]; }
            sum += (at[2] - 2 * at[1] + at[0]) * (at[2] - 2 * at[1] + at[0]);
        }
        raw[p] += sqrt(sum) / (s->joints - 1);
    }
    even_softly(raw, s->pictures, STEADY_EVENED, even);
    free(raw);
    return even;
}

void steady_make_one(struct seen *s)
{
    double *shakes[WAYS_SEEN];
    for (int way = 0; way < WAYS_SEEN; way++) shakes[way] = way_shakes(s, &s->ways[way]);
    for (int p = 0; p < s->pictures; p++) {
        double counts[WAYS_SEEN], all = 0, hips[3] = { 0 };
        const size_t at = (size_t)p * s->joints;
        for (int way = 0; way < WAYS_SEEN; way++) { double x = fmax(shakes[way][p], LEAST_SHAKE); counts[way] = 1 / pow(x * x, SURER); all += counts[way]; }
        for (int way = 0; way < WAYS_SEEN; way++) {               /* where she is in the picture, and how far away, each by itself */
            const double *of = s->ways[way].places[at];
            counts[way] /= all;
            hips[0] += of[0] / of[2] * counts[way]; hips[1] += of[1] / of[2] * counts[way]; hips[2] += of[2] * counts[way];
        }
        hips[0] *= hips[2];
        hips[1] *= hips[2];
        for (int i = 0; i < s->joints; i++) {
            double place[3] = { hips[0], hips[1], hips[2] }, turn[4] = { 0 }, length = 0;
            const double *first = s->ways[0].turns[at + i];
            for (int way = 0; way < WAYS_SEEN; way++) {
                const double *own = s->ways[way].places[at + i], *root = s->ways[way].places[at], *t = s->ways[way].turns[at + i];
                double same = first[0] * t[0] + first[1] * t[1] + first[2] * t[2] + first[3] * t[3] < 0 ? -1 : 1;    /* a turn has two quaternions */
                for (int k = 0; k < 3; k++) place[k] += (own[k] - root[k]) * counts[way];
                for (int k = 0; k < 4; k++) turn[k] += same * t[k] * counts[way];
            }
            for (int k = 0; k < 4; k++) length += turn[k] * turn[k];
            for (int k = 0; k < 3; k++) s->one.places[at + i][k] = place[k];
            for (int k = 0; k < 4; k++) s->one.turns[at + i][k] = turn[k] / sqrt(length);
        }
    }
    for (int way = 0; way < WAYS_SEEN; way++) free(shakes[way]);
}
