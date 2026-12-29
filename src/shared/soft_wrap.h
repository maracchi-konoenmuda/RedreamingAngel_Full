/* soft_wrap.h: columns that stand all round a dancer's chest, from her ribs to right over her clothes: where each begins and ends, and how soft she is there.
 * In:     her file, with one outfit, as she was built
 * Out:    the columns; and places as they see them, and back
 * Test:   tests/shared/test_soft_cage.c */
#pragma once
#include "soft_whose.h"

/* They stand out from a pillar behind her, x columns from her right to her left and y columns up. */
struct wrap {
    int wide, high;
    float behind, lowest;                                    /* m, as she was built: the pillar's middle, and the lowest columns */
    float turn;                                              /* radians from column to column */
    float *ribs, *out;                                       /* m from the pillar: where each column begins and ends; row by row */
    float *soft;                                             /* 0 at the edges, up to 1 where her chest is soft */
};

bool wrap_lay(struct wrap *w, const struct sorted *s, const struct matrix *built);    /* false if nothing of her is soft */
void wrap_free(struct wrap *w);

struct vector wrap_seen(const struct wrap *w, struct vector built);    /* x, y: in columns; z: m from the pillar */
struct vector wrap_built(const struct wrap *w, struct vector seen);

/* The least height of a spot between four columns: whichever way the square between them is cut into two triangles. Which corners count for it hangs on the spot alone, and is worked out once.
 * Cut from the first corner to the last: by way of the middle one, on that side of the cut on which the spot lies. Cut the other way: from one corner to two others. */
struct spanned {
    uint16_t column, last, middle, from, to[2];              /* column: the first of the four. There are some 1500 in all; and the shorter this is, the quicker a hundred thousand of them are read */
    float to_middle, to_last, by[2];                         /* so much of each of these ways */
};
struct spanned spanned_of(const struct wrap *w, float x, float y);
static inline float spanned_at(const struct spanned *b, const float *of)    /* of: one number of each column */
{
    const float first = of[b->column], middle = of[b->middle], from = of[b->from];
    const float one = first + b->to_middle * (middle - first) + b->to_last * (of[b->last] - middle), other = from + b->by[0] * (of[b->to[0]] - from) + b->by[1] * (of[b->to[1]] - from);
    return one < other ? one : other;
}
