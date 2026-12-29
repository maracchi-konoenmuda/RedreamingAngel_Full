/* soft_lift.h: lifts the ends of the columns round a dancer's chest until nothing of her surface is over them, one spot after another, and passes over those that surely are not.
 * In:     where the columns end; spots of her surface, as the columns see them
 * Out:    where they end then: to the last digit as if each spot had been looked at each time
 * Test:   tests/shared/test_soft_lift.c */
#pragma once
#include "soft_wrap.h"

struct over { float x, y, out, soft; };                      /* a spot of her surface, as the columns see it: x, y in columns, none beyond the last; out: m from the pillar */
struct overs { struct over *of; int count; };

#define OVER_HER 0.0015f                                     /* m; so far over her clothes the columns end at least */

struct lifts;
struct lifts *lifts_begin(const struct wrap *w, const struct overs *o);    /* o has to stay as it is, and as long */
void lifts_end(struct lifts *l);
/* Goes over the spots in their order, and lifts the four columns round each, each by how near it is, until the spot is OVER_HER under them. How far that was at most, m. */
float lift(struct lifts *l, float *of);
