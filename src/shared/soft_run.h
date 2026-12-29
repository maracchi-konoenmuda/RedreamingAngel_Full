/* soft_run.h: in which order the stages come by which a soft chest gives way to arms in all frames of a dance: told once, for C and for the graphics card.
 * In:     a function that does one stage for a part of the frames
 * Out:    nothing itself: the rows of soft_at.h are filled
 * Test:   tests/shared/test_soft_chest.c
 *
 * All that takes much room is worked out for a part of the frames after another; only how far the columns go stays for all, as they are evened over time at last. */
#pragma once
#include "soft_behind.h"
#include "soft_spread.h"

enum soft_stage { SOFT_PLACES, SOFT_COLUMNS, SOFT_NEAR, SOFT_NEEDS, SOFT_SLOPES, SOFT_SPREAD_OUT, SOFT_BEHIND, SOFT_IN_TIME, SOFT_IN_STEPS, SOFT_TELLS, SOFT_TELLS_FAR, SOFT_STAGES };
#define SOFT_ROUNDS 5                                        /* so often the drawn triangles are looked at, and all is spread again */

typedef bool soft_does(void *with, int stage, int which);    /* for the frames of the part that was begun last; which: soft_in_time's what. False: it failed */
typedef void soft_begins(void *with, int first, int count);
static inline bool soft_run(soft_begins *begin, soft_does *does, void *with, int frames, int at_once)
{
    for (int first = 0; first < frames; first += at_once) {
        begin(with, first, frames - first < at_once ? frames - first : at_once);
        if (!does(with, SOFT_PLACES, 0) || !does(with, SOFT_COLUMNS, 0) || !does(with, SOFT_NEAR, 0) || !does(with, SOFT_NEEDS, 0)) return false;
        for (int round = 0; round <= SOFT_ROUNDS; round++) {
            if (!does(with, SOFT_SLOPES, 0) || !does(with, SOFT_SPREAD_OUT, 0)) return false;
            if (round < SOFT_ROUNDS && !does(with, SOFT_BEHIND, 0)) return false;
        }
    }
    for (int what = 0; what < SOFT_TIMES; what++) if (!does(with, SOFT_IN_TIME, what)) return false;    /* of all frames */
    for (int first = 0; first < frames; first += at_once) {
        if (frames > at_once) {                              /* what lies there is of the last part */
            begin(with, first, frames - first < at_once ? frames - first : at_once);
            if (!does(with, SOFT_PLACES, 0) || !does(with, SOFT_COLUMNS, 0) || !does(with, SOFT_NEAR, 0)) return false;
        }
        if (!does(with, SOFT_TELLS, 0) || !does(with, SOFT_TELLS_FAR, 0)) return false;
    }
    return does(with, SOFT_IN_STEPS, 0);                     /* of all frames */
}
