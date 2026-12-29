/* soft_spread.h: how the skin spreads a dent from the columns that an arm presses to those round them, and how all of it goes over time.
 * In:     of each column of a frame how far it has to go and may go; then of all frames how far each goes
 * Out:    how far each goes
 * Test:   tests/shared/test_soft_look.c
 *
 * Read by C and by CUDA. In a frame the columns are red and black like the squares of a board, and each goes by its neighbours, which all are of the other color: so all of one color are worked out at once.
 * These numbers give the look that the owner has accepted. */
#pragma once
#include "soft_at.h"

#define SOFT_SLOPE 1.0f                                      /* m that a column may stand further out than one beside it, for each m between them */
#define SOFT_SLOPE_TURNS 24                                  /* one color after the other: so a slope reaches as many columns as a dent is deep, 7 cm, and then some */
#define SOFT_REACH 5.0f                                      /* columns, of a centimetre each: a dent is down to a third of its depth that far beside the arm */
#define SOFT_SPREADS 120                                     /* one color after the other: each has 60 turns, after which nothing changes that is seen */
#define SOFT_OVER 1.7f                                       /* times as far as its neighbours say a column goes each turn: so it settles much sooner (over-relaxation, which needs less than 2) */
#define SOFT_FASTEST 0.007f                                  /* m a frame of 1/60 s; so what has to be deep begins earlier, and only by as much as it has to. Only where a column goes as far as it may, and that changes from frame to frame, is it quicker: up to 9.4 mm in a whole dance */
#define SOFT_AROUND 2                                        /* frames each way that are evened, so that nothing begins or ends at a stroke; more would be seen as sluggish */

struct soft_beside { int count, of[4]; };                    /* columns */
BOTH_WAYS struct soft_beside soft_beside_of(struct cage_size size, int n)
{
    const int x = n % size.wide, y = n / size.wide;
    struct soft_beside b;
    b.count = 0;
    if (x) b.of[b.count++] = n - 1;
    if (x + 1 < size.wide) b.of[b.count++] = n + 1;
    if (y) b.of[b.count++] = n - size.wide;
    if (y + 1 < size.high) b.of[b.count++] = n + size.wide;
    return b;
}
BOTH_WAYS bool soft_has_its_turn(struct cage_size size, int n, int turn) { return !((n % size.wide + n / size.wide + turn) & 1); }

/* No column stands much further out than one beside it. tops: the outermost nodes. need, most: of that frame. */
BOTH_WAYS void soft_slope(struct cage_size size, const struct vecf *tops, float *need, const float *most, int n, int turn)
{
    if (!soft_has_its_turn(size, n, turn) || most[n] <= 0) return;
    const struct soft_beside b = soft_beside_of(size, n);
    float is = need[n];
    for (int k = 0; k < b.count; k++) if (need[b.of[k]] > is) is = most_float(is, need[b.of[k]] - SOFT_SLOPE * vecf_long(vecf_less(tops[n], tops[b.of[k]])));
    need[n] = least_float(is, most[n]);
}
/* Skin that is held to its place a little, and to its neighbours more: a membrane, which an arm holds down. */
BOTH_WAYS void soft_spread(struct cage_size size, float *goes, const float *need, const float *most, int n, int turn)
{
    if (!soft_has_its_turn(size, n, turn) || most[n] <= 0) return;
    const struct soft_beside b = soft_beside_of(size, n);
    float sum = 0;
    for (int k = 0; k < b.count; k++) sum += goes[b.of[k]];
    const float to = sum / (1 / (SOFT_REACH * SOFT_REACH) + b.count);
    goes[n] = least_float(most_float(goes[n] + SOFT_OVER * (to - goes[n]), need[n]), most[n]);
}

/* ---- Over time: all frames are known ---- */

enum { SOFT_NO_FASTER, SOFT_MOST_AROUND, SOFT_MEAN_AROUND, SOFT_TIMES };    /* first as slow as it has to be; then the corners are rounded, never below what is needed, but no further than it may go in that frame */
BOTH_WAYS float soft_counts(int away) { return away == 0 ? 2.0f : away == 1 || away == -1 ? 1.5f : 0.5f; }    /* a bell: 1 + cos(away / (SOFT_AROUND + 1) of half a turn) */
/* from, most: of all frames */
BOTH_WAYS float soft_in_time(const struct soft_at *s, int what, const float *from, int frame, int n)
{
    const int far = what == SOFT_NO_FASTER ? (int)(SOFT_WAY / SOFT_FASTEST) + 1 : SOFT_AROUND;
    float is = 0, all = 0;
    for (int away = -far; away <= far; away++) {
        const int other = frame + away, there = other < 0 ? 0 : other >= s->frames ? s->frames - 1 : other;
        const float goes = from[(size_t)there * s->columns + n];
        if (what == SOFT_MEAN_AROUND) { is += soft_counts(away) * goes; all += soft_counts(away); }
        else is = most_float(is, what == SOFT_NO_FASTER ? goes - SOFT_FASTEST * (there < frame ? frame - there : there - frame) : goes);
    }
    return what == SOFT_MEAN_AROUND ? least_float(is / all, most_float(s->most[(size_t)frame * s->columns + n], 0)) : is;
}
BOTH_WAYS uint16_t soft_steps(float goes) { return (uint16_t)(goes / SOFT_FINEST + 0.5f); }
