/* line_fit.h: which straight line takes the values of a depth map into the logarithms of distances, and what lies in the middle of many numbers: for one frame or one spot after another.
 * In:     the values v and the targets t at the spots of a picture; NAN where there is none
 * Out:    t = a v + b, where what lies off counts for little, as a dancer who is taken for the room does; and by how much half of the spots are off
 * Test:   tests/1_maps/test_scale.c
 *
 * Read by C and by CUDA, and both go by the same order, so they give the same: sums are made in FIT_LANES lanes, spot n in lane n % FIT_LANES, and the lanes are summed one after another. */
#pragma once
#include "both_ways.h"
#include <stdint.h>

#define FIT_TURNS 12                         /* after that a line stays where it is to the seventh digit */
#define FIT_LANES 256                        /* so many threads of the card have a frame together */
#define FIT_LEAST_OFF 1e-4                   /* of a logarithm, 0.01 %: a line that fits still better must not leave everything else out */
#define FIT_AS_SPREAD 1.4826                 /* half of all that is scattered evenly round the line lies within 1 / 1.4826 of its spread */
#define FIT_FAR 2                            /* spreads: what is so far off counts a quarter, and what is farther soon nothing */

struct line_fit { double a, b, off; int spots; };            /* off: spread round the line; spots: how many there were */
struct fit_sums { double w, v, t, vv, vt; };

BOTH_WAYS struct fit_sums no_sums(void) { struct fit_sums s; s.w = s.v = s.t = s.vv = s.vt = 0; return s; }
BOTH_WAYS bool is_number(float f) { return f == f; }
BOTH_WAYS double off_line(const struct line_fit *l, float v, float t) { return t - l->a * v - l->b; }

BOTH_WAYS void fit_add(struct fit_sums *s, const struct line_fit *l, int turn, float v, float t)    /* in the first turn all count alike */
{
    const double aside = turn ? off_line(l, v, t) / (FIT_FAR * l->off) : 0, low = 1 + aside * aside, w = 1 / (low * low);
    s->w += w;
    s->v += w * v;
    s->t += w * t;
    s->vv += w * v * v;
    s->vt += w * v * t;
}
BOTH_WAYS void fit_add_sums(struct fit_sums *s, const struct fit_sums *more) { s->w += more->w; s->v += more->v; s->t += more->t; s->vv += more->vv; s->vt += more->vt; }
BOTH_WAYS void fit_line(struct line_fit *l, const struct fit_sums *s)
{
    const double v = s->v / s->w, t = s->t / s->w, wide = s->vv / s->w - v * v;
    l->a = (s->vt / s->w - v * t) / (wide > 1e-12 ? wide : 1e-12);    /* a wall that is all alike tells no scale */
    l->b = t - l->a * v;
}
BOTH_WAYS void fit_off(struct line_fit *l, float half) { l->off = FIT_AS_SPREAD * half + FIT_LEAST_OFF; }

/* ---- The middle of many numbers: of two that are, the lower one ---- */

/* Numbers in the order of their size are so in the order of these bits too. The middle one is found byte by byte: how many begin with each byte, and in which of these heaps the middle lies. */
#define MIDDLE_HEAPS 256
BOTH_WAYS uint32_t as_ordered(float f) { union { float f; uint32_t u; } is; is.f = f; return is.u >> 31 ? ~is.u : is.u | 0x80000000u; }
BOTH_WAYS float from_ordered(uint32_t u) { union { float f; uint32_t u; } is; is.u = u >> 31 ? u & 0x7FFFFFFFu : ~u; return is.f; }

struct middle { uint32_t found; int shift, rank; };          /* found: its first bytes; shift: of the byte that is looked for, below 0 when all are found; rank: how many of those that begin so are smaller */
BOTH_WAYS struct middle middle_value(int count) { struct middle m; m.found = 0; m.shift = 24; m.rank = (count - 1) / 2; return m; }
BOTH_WAYS int middle_heap(const struct middle *m, float f)    /* -1: it is not the middle, as it begins otherwise */
{
    const uint32_t is = as_ordered(f);
    return m->shift < 24 && is >> (m->shift + 8) != m->found ? -1 : (int)(is >> m->shift & 255);
}
BOTH_WAYS void middle_next(struct middle *m, const int heaps[MIDDLE_HEAPS])
{
    int k = 0;
    while (k < MIDDLE_HEAPS - 1 && m->rank >= heaps[k]) m->rank -= heaps[k++];
    m->found = m->found << 8 | (uint32_t)k;
    m->shift -= 8;
}

/* How far a spot has gone from one frame to the next, as a logarithm; NAN if one of both has nothing there. */
BOTH_WAYS float moved_at(const struct line_fit *before, const struct line_fit *after, float v, float next) { return (float)fabs((after->a * next + after->b) - (before->a * v + before->b)); }
