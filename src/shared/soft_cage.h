/* soft_cage.h: the cage round a dancer's chest, clothes and all, by which it gives way to her arms; which points of her go with it, and what of her arms presses.
 * In:     her file, with one outfit
 * Out:    the cage as she was built, and which bones carry it; each drawn point that goes with it, and where in it; the triangles of her arms
 * Test:   tests/shared/test_soft_cage.c */
#pragma once
#include "character.h"
#include "pose.h"
#include "soft_arms.h"
#include "soft_layout.h"
#include "soft_whose.h"

struct soft_cage {
    const struct character *her;
    int trunk;                                               /* the bone of her spine that all places here are seen from; -1 if she has no such chest */
    struct cage_size size;
    float *soft;                                             /* of each column: 0 for one that goes with her bones and nothing else, up to 1 */
    float (*built)[3];                                       /* of each node, m: where it is as she was built */
    struct carried nodes;                                    /* what carries each node */
    struct soft_point *points; int point_count;              /* what is drawn and goes with it, sorted by part and vertex */
    struct arms arms;
};

/* It hangs on the outfit alone, and takes some 0.15 s; several outfits may be laid side by side, each by a thread of its own. False if she has no chest that gives way: nothing to free then. */
bool soft_cage_lay(struct soft_cage *c, const struct character *her);
void soft_cage_free(struct soft_cage *c);
