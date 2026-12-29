/* soft_lift.c: lifts the ends of the columns round a dancer's chest until nothing of her surface is over them, one spot after another, and passes over those that surely are not.
 * In:     where the columns end; spots of her surface, as the columns see them
 * Out:    where they end then: to the last digit as if each spot had been looked at each time
 * Test:   tests/shared/test_soft_lift.c
 *
 * That is done hundreds of times with some hundred thousand spots, and each time only some three in a hundred are lifted for. While spots are lifted columns only go up, so whoever is not over them at the
 * beginning is not later either. So all are looked at roughly first, four at once, cell by cell: a cell lies between four columns, and they are over each spot in it by two planes. And a cell of which
 * the columns have come down less since it was last looked at than its nearest spot was under them is passed over as a whole. Who may be over them is then looked at exactly, in the order of the spots. */
#include "soft_lift.h"
#include "memory.h"
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static const float ROUNDING = 1e-6f;                         /* m; a spot so little under them is looked at too: of numbers below 0.5 m the few sums here are off by a third of that at most */
enum { FOUR = 4 };                                           /* spots that are looked at at once */

struct above { struct spanned under_it; float out; };         /* what it takes to see whether a spot is over the columns, worked out once; out: m from the pillar, with OVER_HER */
struct shares { float of[4], squared; };                     /* how near it is to each of the four columns; and the sum of the squares of that */
struct cell { int from, to; float ends[4], under; };         /* its spots in those; where its four columns ended when it was last looked at, and how far under them the nearest spot was then */
struct lifts {
    int wide, count, cells;
    struct above *spots;
    struct shares *shares;
    struct cell *cell;
    int *those;                                              /* spots, cell by cell, each cell with room for a multiple of FOUR */
    float *aside, *up, *out;                                 /* of each of those: where in the cell, from 0 to 1, and how far out */
    uint8_t *asked;                                          /* of each spot: so they come in their order */
};

static struct shares shares_of(float a, float b)
{
    const float by[4] = { (1 - a) * (1 - b), a * (1 - b), (1 - a) * b, a * b };
    return (struct shares){ { by[0], by[1], by[2], by[3] }, by[0] * by[0] + by[1] * by[1] + by[2] * by[2] + by[3] * by[3] };
}

struct lifts *lifts_begin(const struct wrap *w, const struct overs *o)
{
    struct lifts *l = room_for(1, sizeof *l);
    *l = (struct lifts){ .wide = w->wide, .count = o->count, .cells = w->wide * w->high };
    l->spots = room_for(o->count, sizeof *l->spots), l->shares = room_for(o->count, sizeof *l->shares);
    l->asked = room_for((size_t)o->count + sizeof(uint64_t), sizeof *l->asked), l->cell = room_for(l->cells, sizeof *l->cell);
    for (int i = 0; i < o->count; i++) {
        l->spots[i] = (struct above){ spanned_of(w, o->of[i].x, o->of[i].y), o->of[i].out + OVER_HER };
        l->cell[l->spots[i].under_it.column].to++;
    }
    int room = 0;
    for (int c = 0; c < l->cells; c++) {
        const int count = l->cell[c].to;
        l->cell[c] = (struct cell){ room, room, { INFINITY } };    /* as if its columns had come down from far: so it is looked at first */
        room += (count + FOUR - 1) / FOUR * FOUR;
    }
    l->those = room_for(room, sizeof *l->those), l->aside = room_for(room, sizeof *l->aside), l->up = room_for(room, sizeof *l->up), l->out = room_for(room, sizeof *l->out);
    for (int i = 0; i < room; i++) l->those[i] = o->count, l->out[i] = -INFINITY;    /* where there is none, one behind the last is meant, which is never over them */
    for (int i = 0; i < o->count; i++) {
        const int column = l->spots[i].under_it.column, n = l->cell[column].to++;
        l->those[n] = i, l->aside[n] = o->of[i].x - (float)(column % w->wide), l->up[n] = o->of[i].y - (float)(column / w->wide), l->out[n] = l->spots[i].out;
        l->shares[i] = shares_of(l->aside[n], l->up[n]);
    }
    return l;
}
void lifts_end(struct lifts *l)
{
    free(l->spots), free(l->shares), free(l->cell), free(l->those), free(l->aside), free(l->up), free(l->out), free(l->asked);
    free(l);
}

/* Asks for those of a cell that may be over its columns. The lower one of both ways to cut the square between them into two triangles is, everywhere in it, the higher one of the planes of its two. */
static void look_at_cell(struct lifts *l, struct cell *c, const float e[4])
{
    const bool rising = e[0] + e[3] < e[1] + e[2];           /* cut from corner 0 to 3; otherwise from 1 to 2 */
    const __m128 one = _mm_set1_ps(e[0]), one_aside = _mm_set1_ps(e[1] - e[0]), one_up = _mm_set1_ps(rising ? e[3] - e[1] : e[2] - e[0]);
    const __m128 other = _mm_set1_ps(rising ? e[0] : e[1] + e[2] - e[3]), other_aside = _mm_set1_ps(e[3] - e[2]), other_up = _mm_set1_ps(rising ? e[2] - e[0] : e[3] - e[1]);
    __m128 least = _mm_set1_ps(INFINITY);
    for (int i = c->from; i < c->to; i += FOUR) {
        const __m128 a = _mm_loadu_ps(&l->aside[i]), b = _mm_loadu_ps(&l->up[i]);
        const __m128 first = _mm_add_ps(one, _mm_add_ps(_mm_mul_ps(a, one_aside), _mm_mul_ps(b, one_up))), second = _mm_add_ps(other, _mm_add_ps(_mm_mul_ps(a, other_aside), _mm_mul_ps(b, other_up)));
        const __m128 under = _mm_sub_ps(_mm_max_ps(first, second), _mm_loadu_ps(&l->out[i]));
        least = _mm_min_ps(least, under);
        const int over = _mm_movemask_ps(_mm_cmplt_ps(under, _mm_set1_ps(ROUNDING)));
        for (int k = 0; over && k < FOUR; k++) l->asked[l->those[i + k]] = over >> k & 1;
    }
    float of[FOUR];
    _mm_storeu_ps(of, least);
    c->under = fminf(fminf(of[0], of[1]), fminf(of[2], of[3]));
    memcpy(c->ends, e, sizeof c->ends);
}
static float larger(float a, float b) { return a > b ? a : b; }
static void ask_for(struct lifts *l, const float *of)        /* whoever may be over the columns */
{
    for (int n = 0; n < l->cells; n++) {
        struct cell *c = &l->cell[n];
        if (c->from == c->to) continue;
        const float ends[4] = { of[n], of[n + 1], of[n + l->wide], of[n + l->wide + 1] };
        const float down = larger(larger(c->ends[0] - ends[0], c->ends[1] - ends[1]), larger(c->ends[2] - ends[2], c->ends[3] - ends[3]));
        if (c->under < down + ROUNDING) look_at_cell(l, c, ends);
    }
}

static float lift_for(const struct lifts *l, int spot, float *of)
{
    const struct above *s = &l->spots[spot];
    const float left = s->out - spanned_at(&s->under_it, of);
    if (left <= 0) return 0;
    const struct shares *by = &l->shares[spot];
    const float lifts = left / by->squared;
    float *low = &of[s->under_it.column], *high = low + l->wide;
    low[0] += lifts * by->of[0], low[1] += lifts * by->of[1], high[0] += lifts * by->of[2], high[1] += lifts * by->of[3];
    return left;
}
float lift(struct lifts *l, float *of)
{
    float most = 0;
    ask_for(l, of);
    for (int first = 0; first < l->count; first += sizeof(uint64_t)) {
        uint64_t asked;                                      /* eight of them, a byte each */
        memcpy(&asked, &l->asked[first], sizeof asked);
        if (!asked) continue;
        memset(&l->asked[first], 0, sizeof asked);
        for (unsigned long bit; _BitScanForward64(&bit, asked); asked &= asked - 1) most = larger(most, lift_for(l, first + (int)(bit / 8), of));
    }
    return most;
}
