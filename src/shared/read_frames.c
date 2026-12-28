/* read_frames.c: which frames of a dance can be carried over from the readings of the video that its text names.
 * In:     a dance's text with lines "reading"
 * Out:    the stretches that these cover without a gap, in frames of the timeline
 * Test:   tests/2_carry/test_carry.c */
#include "read_frames.h"
#include <windows.h>

bool read_next(const struct dance_text *t, int first, struct frames of, struct frames *read)
{
    bool found = false;
    for (int k = 0; k < t->reading_count && first <= of.last; k++) {    /* one follows on the other */
        struct frames f = t->readings[k].frames;
        if (f.last < first || f.first > of.last) continue;
        if (found && f.first > read->last + 1) break;
        if (!found) read->first = max(f.first, first);
        read->last = min(f.last, of.last);
        found = true;
    }
    return found;
}

struct frames read_longest(const struct dance_text *t, struct frames of)
{
    struct frames longest = { 0, -1 }, piece;
    for (int from = of.first; read_next(t, from, of, &piece); from = piece.last + 1) if (piece.last - piece.first > longest.last - longest.first) longest = piece;
    return longest;
}
