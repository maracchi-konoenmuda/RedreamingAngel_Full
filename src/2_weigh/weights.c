/* weights.c: puts right what is wrong with how the dancers carry their weight, around each fault; and does the same again for some frames of a dance that was weighed as a whole.
 * In:     what is known of the dancers, and which of their frames may change
 * Out:    the numbers that put it right, and what is still wrong then
 * Test:   tests/2_weigh/test_weigh.c
 *
 * All frames hang together, as what is put right in one has to be even with those beside it. So some frames of a dance alone would come out otherwise at their ends, by centimetres.
 * But once the whole dance was weighed, the frames beside them are known: they are held as they are, and the work begins where it ended then. */
#include "weights.h"
#include "body_limits.h"
#include "memory.h"
#include "weighed_solve.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

void weighed_times_begin(struct weighed_times *t, int all) { for (int k = 0; k < WEIGHED_TIMES; k++) t->is[k] = room_for((size_t)all * NUMBERS, sizeof **t->is), t->spots[k] = room_for((size_t)all * SIDES, sizeof **t->spots); }
void weighed_times_leave(struct weighed_times *t) { for (int k = 0; k < WEIGHED_TIMES; k++) { free(t->is[k]); free(t->spots[k]); } *t = (struct weighed_times){ 0 }; }

/* Around each fault; and if one touches another, both. */
static int free_around(struct known *k, const struct w_pulls *pulls, const bool *counts, const bool *may)
{
    const int n = k->w.frames;
    int count = 0;
    for (int i = 0; i < k->w.dancers * n; i++) {
        bool wrong = false, touches[MOST_DANCERS] = { false };
        if (!counts[i]) continue;
        for (int f = 0; f < W_FAULTS; f++) wrong |= pulls[i].wrong[f] > 0;
        for (int p = 0; p < pulls[i].push_count; p++) if (pulls[i].pushes[p].other_her >= 0 && pulls[i].wrong[W_THROUGH] > 0) touches[pulls[i].pushes[p].other_her] = true;
        for (int her = 0; her < k->w.dancers; her++) if (wrong && (her == i / n || touches[her])) for (int f = max(i % n - WEIGHED_AROUND, 0); f <= min(i % n + WEIGHED_AROUND, n - 1); f++) k->given[her * n + f].is_free = may[her * n + f];
    }
    for (int i = 0; i < k->w.dancers * n; i++) count += k->given[i].is_free;
    return count;
}

/* A stand that goes on where nobody may change keeps the spot that it had come to: so its ball belongs there. */
static void keep_spots(struct known *k, const struct vec *spots)
{
    const int n = k->w.frames;
    for (int s = 0; s < k->w.stand_count; s++) {
        const struct w_stand *stand = &k->stands[s];
        int stays = -1;
        for (int f = stand->first; f < stand->after; f++) if (!k->given[stand->her * n + f].is_free) stays = f;
        if (stays < 0) continue;
        const struct vec by = spots[(stand->her * n + stays) * SIDES + stand->side];
        for (int f = stand->first; f < stand->after; f++) { struct vec *ball = &k->given[stand->her * n + f].ball[stand->side]; *ball = plus(*ball, by); }
    }
}

/* What is taken over for the next time: the numbers, and where each stand that could move as a whole has come to. */
static void note(const struct known *k, const double *is, struct weighed_times *times, int t)
{
    const int n = k->w.frames, all = w_all(&k->w);
    struct vec *was = room_for((size_t)all * SIDES, sizeof *was), *to = times->spots[t];
    struct vec *spots = rounds_spots(k, is);
    memcpy(times->is[t], is, (size_t)all * NUMBERS * sizeof *is);
    memcpy(was, to, (size_t)all * SIDES * sizeof *was);
    for (int i = 0; i < all; i++) for (int side = 0; k->given[i].is_free && side < SIDES; side++) to[i * SIDES + side] = (struct vec){ 0 };
    for (int s = 0; s < k->w.stand_count; s++) {
        const struct w_stand *stand = &k->stands[s];
        int stays = -1;
        for (int f = stand->first; f < stand->after; f++) if (!k->given[stand->her * n + f].is_free) stays = f;
        const struct vec by = stays < 0 ? spots[s] : was[(stand->her * n + stays) * SIDES + stand->side];
        for (int f = stand->first; f < stand->after; f++) to[(stand->her * n + f) * SIDES + stand->side] = by;
    }
    free(spots);
    free(was);
}

void weights_work(struct known *k, const bool *counts, const bool *may, struct w_pulls *pulls, struct weighed_times *times, struct weights *out)
{
    const int all = w_all(&k->w);
    *out = (struct weights){ .pulls = pulls, .by_card = true };
    for (int t = 0; t < WEIGHED_TIMES; t++) {
        const int count = free_around(k, out->pulls, counts, may);
        struct worked_out now = { 0 };
        if (!count && !times) break;
        if (times) {                                         /* where she may change and nothing is wrong any more, nothing is put right */
            for (int i = 0; i < all; i++) if (may[i] && !k->given[i].is_free) memset(times->is[t] + (size_t)i * NUMBERS, 0, NUMBERS * sizeof *times->is[t]);
            keep_spots(k, times->spots[t]);
        }
        rounds_work(k, times ? times->is[t] : NULL, times && times->by_cores, &now);
        if (!t) out->free_count = count;
        out->rounds += now.rounds;
        out->took += now.took;
        out->by_card &= now.by_card;
        if (times) note(k, now.is, times, t);
        known_again(k, now.is);
        out->is = rounds_together(k, out->is, now.is);
        free(out->pulls);
        out->pulls = rounds_look(k, &SEEN, NULL);
    }
}
