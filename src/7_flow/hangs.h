/* hangs.h: how what hangs on her swings in a move: how late, how far from hanging down, and when it rests.
 * In:     how she goes in a stretch of her dance, and the frames
 * Out:    a cell for each thing that hangs
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "rows.h"

enum rests { RESTS, NO_HOLD, GOES_ON };        /* NO_HOLD: the next move comes before it could rest; GOES_ON: it does not come to rest in the moving hold */
struct hang_cell {
    const char *name;                /* NULL if the dance keys nothing of it */
    bool is_late_known;              /* only if it turns as what carries it does, some time later */
    double late, mean, most;         /* frames; and degrees from hanging straight down */
    enum rests rests;
    double rest;                     /* frames after the tsume */
};
/* after: the last frame of the tsume; held: the last of the moving hold; NO_FRAME if there is none. */
struct hang_cell hangs_so(const struct thing *thing, const struct hanging *hanging, const struct rows *rows, struct frames in, int after, int held, double beat);
bool hangs_still(const struct rows *rows, struct frames in);    /* nothing that hangs turns in these frames */
