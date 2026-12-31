/* point_ways.c: finds the ways that one point goes, such as a hand or a knee: from where it all but stands, turns off or turns back to where it does so next.
 * In:     where the point is in each frame, m; seen from whatever it is to go against
 * Out:    the first and the last frame of each way
 * Test:   tests/2_change/test_change_curve.c
 *         Of other joints than hands it is tested by tests/7_ways/test_ways.c. */
#include "point_ways.h"
#include <windows.h>

enum { EVENED = 2, SEEN = 4 };                       /* frames: a way is looked at evened over so many to both sides; where it turns back is seen over so many */
static const double GOES = 0.004;                    /* m a frame; a hand that is slower than 24 cm a second drifts with her body, and goes nowhere */
static const double CORNER = 0.5;                    /* the cosine of 60 degrees: where a hand turns off its way by more than that within 8 frames, one way ends and another begins */

void point_even(const struct vec *at, int count, struct vec *even)
{
    for (int f = 0; f < count; f++) {
        struct vec all = { 0 };
        for (int k = -EVENED; k <= EVENED; k++) all = plus(all, at[max(0, min(f + k, count - 1))]);
        even[f] = times(all, 1.0 / (2 * EVENED + 1));
    }
}

static double goes_on(const struct vec *at, int f)   /* 1 where it goes straight on, below 0 where it turns back */
{
    const struct vec come = minus(at[f], at[f - SEEN]), go = minus(at[f + SEEN], at[f]);
    const double both_long = long_is(come) * long_is(go);
    return both_long > 0 ? inner(come, go) / both_long : 1;
}

int point_ways(const struct vec *at, int count, struct point_way *ways)
{
    int found = 0;
    for (int f = 1, last = 0; f < count; f++) {
        if (point_pace(at, f) < GOES) continue;
        int from = f - 1, until = f;
        while (from > last && point_pace(at, from) < point_pace(at, from + 1)) from--;
        while (until + 1 < count && (point_pace(at, until + 1) >= GOES || point_pace(at, until + 1) < point_pace(at, until))) until++;
        last = f = until;
        for (int k = from + SEEN; k <= until - SEEN; k++) {
            if (goes_on(at, k) >= CORNER) continue;
            int back = k;
            for (; k <= until - SEEN && goes_on(at, k) < CORNER; k++) if (goes_on(at, k) < goes_on(at, back)) back = k;
            if (back - from >= WAY_SHORTEST) ways[found++] = (struct point_way){ from, back };
            from = back;
        }
        if (until - from >= WAY_SHORTEST) ways[found++] = (struct point_way){ from, until };
    }
    return found;
}
