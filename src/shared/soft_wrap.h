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
/* The least height of a spot between four columns: whichever way the square between them is cut into two triangles. of: one number of each column */
float wrap_between(const struct wrap *w, const float *of, float x, float y);
