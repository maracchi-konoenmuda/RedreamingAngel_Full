/* free_frames.c: which frames of a dance may be made anew, and which the owner has accepted, so that nobody touches them.
 * In:     a dance's text: what it says of its sections, and its lines "reading"
 * Out:    of each frame whether it is free; the longest stretch of free ones among some
 * Test:   tests/4_join/test_join.c */
#include "free_frames.h"
#include "even.h"
#include "memory.h"
#include <windows.h>

bool *free_frames(const struct dance_text *t, int count)
{
    bool *is_free = room_for(count, sizeof *is_free);
    int begins = dance_text_frame(t->begins);
    for (int f = 0; f < count; f++) is_free[f] = true;
    for (int i = 0; i < t->section_count; i++) {
        const struct section *s = &t->sections[i];
        if (s->accepted != ACCEPTED && s->accepted != WAY_OUT_OPEN) continue;
        int first = max(dance_text_first_frame(t, s->first) - begins, 0), after = i + 1 < t->section_count ? min(dance_text_first_frame(t, s->last + 1) - begins, count) : count;
        for (int f = first; f < after; f++) is_free[f] = false;
        for (int k = 0; s->accepted == WAY_OUT_OPEN && k < t->reading_count; k++)
            for (int f = max(first, t->readings[k].frames.first - begins); f < after && f <= t->readings[k].frames.last - begins; f++) is_free[f] = true;
    }
    for (int k = 0; k < t->open_again_count; k++)
        for (int f = max(t->open_again[k].first - begins, 0); f < count && f <= t->open_again[k].last - begins; f++) is_free[f] = true;
    return is_free;
}

struct frames free_stretch(const bool *is_free, struct frames of)
{
    struct frames longest = { 0, -1 };
    for (struct run r = { 0 }; next_run(is_free + of.first, of.last - of.first + 1, &r);)
        if (r.after - r.first > longest.last - longest.first + 1) longest = (struct frames){ of.first + r.first, of.first + r.after - 1 };
    return longest;
}
