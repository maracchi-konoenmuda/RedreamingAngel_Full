/* steady.c: makes one reading of the three ways, by how steady each of them is.
 * In:     a dancer as each of the three ways has them, picture by picture, and where the hips of all three made one are
 * Out:    where the joints are and how they are turned, those made one, in which a way counts the less the more it shakes round that picture
 * Test:   tests/2_carry/test_carry.c
 *
 * One way may lose a head or a foot for a picture, again and again, while the others see well. By the mean of all three a dancer who stands still would twitch by a third
 * of that. Where all three are as steady, as mostly, it is their mean. How far away somebody is one camera sees worst: there two of the three may well shake, and the steadiest
 * may be the one that has her 10 cm too near. So where her hips are is said by the middle one of the three, over some time; and how they go from picture to picture by how steady
 * each way is there. */
#include "steady.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

enum { STEADY_EVENED = 15, SURER = 2 };               /* pictures: over so many it is seen how steady a way is; and a way that shakes twice as much counts a quarter, and that by this power */
static const double LEAST_SHAKE = 0.0005;             /* m, from one picture to the next: below that all are alike */
static const double TIME_EVENED = 30;                 /* pictures, the sigma of a bell curve: over so many it is seen by how much a way has her too near or too far away */

/* How much each way shakes round a picture: how far its joints change their way, against her hips, from one picture to the next; or the hips themselves. Dancing does so too, but in all
 * three alike. */
static double *way_shakes(const struct seen *s, const struct seen_way *w, bool of_hips)
{
    const int from = of_hips ? 0 : 1, after = of_hips ? 1 : s->joints;
    double *raw = room_for(s->pictures, sizeof *raw), *even = room_for(s->pictures, sizeof *even);
    for (int p = 1; p + 1 < s->pictures; p++) for (int i = from; i < after; i++) {
        double sum = 0;
        for (int k = 0; k < 3; k++) {
            double at[3];
            for (int d = -1; d <= 1; d++) { const double (*row)[3] = (const double (*)[3])w->places + (size_t)(p + d) * s->joints; at[d + 1] = row[i][k] - (of_hips ? 0 : row[0][k]); }
            sum += (at[2] - 2 * at[1] + at[0]) * (at[2] - 2 * at[1] + at[0]);
        }
        raw[p] += sqrt(sum) / (after - from);
    }
    even_softly(raw, s->pictures, STEADY_EVENED, even);
    free(raw);
    return even;
}

/* By how much each way has her hips further away than the middle one of the three, over some time. */
static double *way_is_off(const struct seen *s, const struct seen_way *w)
{
    double *raw = room_for(s->pictures, sizeof *raw), *even = room_for(s->pictures, sizeof *even);
    for (int p = 0; p < s->pictures; p++) raw[p] = w->places[(size_t)p * s->joints][2] - s->one.places[(size_t)p * s->joints][2];
    even_softly(raw, s->pictures, TIME_EVENED, even);
    free(raw);
    return even;
}

static void shares_of(double *const shakes[WAYS_SEEN], int p, double shares[WAYS_SEEN])    /* of 1 */
{
    double all = 0;
    for (int way = 0; way < WAYS_SEEN; way++) { double x = fmax(shakes[way][p], LEAST_SHAKE); shares[way] = 1 / pow(x * x, SURER); all += shares[way]; }
    for (int way = 0; way < WAYS_SEEN; way++) shares[way] /= all;
}

/* Where she is in the picture, and how far away, each by itself. */
static void make_hips(const struct seen *s, double *const shakes[WAYS_SEEN], double *const off[WAYS_SEEN], int p, double hips[3])
{
    double shares[WAYS_SEEN], made[3] = { 0 };
    shares_of(shakes, p, shares);
    for (int way = 0; way < WAYS_SEEN; way++) {
        const double *of = s->ways[way].places[(size_t)p * s->joints];
        made[0] += of[0] / of[2] * shares[way]; made[1] += of[1] / of[2] * shares[way]; made[2] += (of[2] - off[way][p]) * shares[way];
    }
    hips[0] = made[0] * made[2];
    hips[1] = made[1] * made[2];
    hips[2] = made[2];
}

void steady_make_one(struct seen *s)
{
    double *shakes[WAYS_SEEN], *hips_shake[WAYS_SEEN], *off[WAYS_SEEN];
    for (int way = 0; way < WAYS_SEEN; way++) { shakes[way] = way_shakes(s, &s->ways[way], false); hips_shake[way] = way_shakes(s, &s->ways[way], true); off[way] = way_is_off(s, &s->ways[way]); }
    for (int p = 0; p < s->pictures; p++) {
        const size_t at = (size_t)p * s->joints;
        double shares[WAYS_SEEN], *hips = s->one.places[at];
        make_hips(s, hips_shake, off, p, hips);
        shares_of(shakes, p, shares);
        for (int i = 0; i < s->joints; i++) {
            double place[3] = { hips[0], hips[1], hips[2] }, turn[4] = { 0 }, length = 0;
            const double *first = s->ways[0].turns[at + i];
            for (int way = 0; way < WAYS_SEEN; way++) {
                const double *own = s->ways[way].places[at + i], *root = s->ways[way].places[at], *t = s->ways[way].turns[at + i];
                double same = first[0] * t[0] + first[1] * t[1] + first[2] * t[2] + first[3] * t[3] < 0 ? -1 : 1;    /* a turn has two quaternions */
                for (int k = 0; k < 3; k++) place[k] += (own[k] - root[k]) * shares[way];
                for (int k = 0; k < 4; k++) turn[k] += same * t[k] * shares[way];
            }
            for (int k = 0; k < 4; k++) length += turn[k] * turn[k];
            for (int k = 0; k < 3; k++) s->one.places[at + i][k] = place[k];
            for (int k = 0; k < 4; k++) s->one.turns[at + i][k] = turn[k] / sqrt(length);
        }
    }
    for (int way = 0; way < WAYS_SEEN; way++) { free(shakes[way]); free(hips_shake[way]); free(off[way]); }
}
