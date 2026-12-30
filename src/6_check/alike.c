/* alike.c: finds in which frames two dances of one dancer are alike, key by key.
 * In:     the movement of both
 * Out:    the frames in which nothing needs to be measured a second time
 * Test:   tests/6_check/test_check_against.c */
#include "alike.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

bool *alike_frames(const struct clip *a, const struct clip *b)
{
    bool *same = room_for(a->frames, sizeof *same), *alike = room_for(a->frames, sizeof *alike);
    bool any = a->frames == b->frames && a->rate == b->rate && a->track_count == b->track_count;
    for (uint32_t i = 0; any && i < a->track_count; i++) {
        const struct file_track *one = &a->tracks[i].head, *other = &b->tracks[i].head;
        any = one->moves == other->moves && one->target == other->target && one->keys == other->keys;
    }
    for (uint32_t f = 0; any && f < a->frames; f++) {
        same[f] = true;
        for (uint32_t i = 0; same[f] && i < a->track_count; i++) {
            const size_t numbers = track_numbers(a->tracks[i].head.moves), from = a->tracks[i].head.keys > 1 ? f * numbers : 0;
            same[f] = !memcmp(a->tracks[i].keys + from, b->tracks[i].keys + from, numbers * sizeof(float));
        }
    }
    for (uint32_t f = 0; any && f < a->frames; f++) alike[f] = same[f] && (!f || same[f - 1]) && (f + 1 == a->frames || same[f + 1]);
    free(same);
    return alike;
}

bool alike_all(const struct clip *a, const struct clip *b)
{
    bool *alike = alike_frames(a, b), all = true;
    for (uint32_t f = 0; f < a->frames; f++) all &= alike[f];
    free(alike);
    return all;
}
