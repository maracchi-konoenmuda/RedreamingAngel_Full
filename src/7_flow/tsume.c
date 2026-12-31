/* tsume.c: finds the tsume of a move by how fast something goes: the whole body, or one joint.
 * In:     how fast it is in each frame of the move
 * Out:    the first and the last frame of the tsume
 * Test:   tests/7_flow/test_flow.c
 *         Of single joints it is tested by tests/7_ways/test_ways.c. */
#include "tsume.h"

int fastest_in(const double *speeds, int count)
{
    int at = 0;
    for (int i = 1; i < count; i++) if (speeds[i] > speeds[at]) at = i;
    return at;
}

struct tsume tsume_of(const double *speeds, int count, int ends)
{
    const int peak = fastest_in(speeds, count);
    const double fast = OF_THE_FASTEST * speeds[peak];
    struct tsume t = { peak, peak, peak };
    for (int i = 0; i < count; i++) if (speeds[i] > fast) { if (i < t.first) t.first = i; t.last = i; }
    while (t.last < ends && speeds[t.last + 1] > fast) t.last++;
    return t;
}
