/* doubts.c: where a reading is not to be trusted: the dancer is hidden, was not found, or the three ways do not agree.
 * In:     how much of her is seen in each frame, and where each way has her joints
 * Out:    the doubts of each frame, and what they are called
 * Test:   tests/1_read/test_read.c */
#include "doubts.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>

static const double HIDDEN_BELOW = 0.45;   /* of the most that was seen of her around that moment: as in the earlier project, where such frames were looked at one by one */
enum { AROUND = 60 };                      /* frames, a second: long enough to see her whole before or after somebody passes in front of her */
enum { FLICKER = 5 };                      /* frames whose middle one counts, so that one bad outline is no doubt */
static const double LOST_BELOW = 0.12;     /* of what is usually seen of her: as in task.c, below it the box is not hers */
static const double JOINT_APART = 0.20;    /* m, against the hips. In the earlier readings 99 of 100 joints were within 0.09 m of each other, so this is no scatter but another pose */
static const double HIPS_APART = 0.40;     /* m. How far away somebody is, one camera sees worst: 99 of 100 were within 0.3 m */

const char *doubt_in_words(enum doubt doubt)
{
    return doubt == HIDDEN ? "hidden, so what was read is a guess" : doubt == NOT_FOUND ? "not found in the picture, so what was read is a guess"
                                                                                       : "unsure: the three ways to read do not agree";
}

static int by_size(const void *a, const void *b) { return *(const int32_t *)a - *(const int32_t *)b; }

static int32_t middle_around(const int32_t *areas, int frames, int at)
{
    int32_t some[FLICKER];
    for (int i = 0; i < FLICKER; i++) {
        int f = at + i - FLICKER / 2;
        some[i] = areas[max(0, min(f < 0 ? -1 - f : f >= frames ? 2 * frames - 1 - f : f, frames - 1))];    /* beyond an end it goes back the way it came */
    }
    qsort(some, FLICKER, sizeof *some, by_size);
    return some[FLICKER / 2];
}

static double distance(const double a[3], const double b[3], const double from_a[3], const double from_b[3])
{
    double sum = 0;
    for (int i = 0; i < 3; i++) { double d = a[i] - from_a[i] - b[i] + from_b[i]; sum += d * d; }
    return sqrt(sum);
}

static bool are_apart(const struct bones *b, const double (*one)[3], const double (*other)[3])    /* in one frame */
{
    static const double NOWHERE[3] = { 0 };
    if (distance(one[0], other[0], NOWHERE, NOWHERE) > HIPS_APART) return true;
    for (int j = 1; j < b->count; j++) if (b->of_body[j] && distance(one[j], other[j], one[0], other[0]) > JOINT_APART) return true;
    return false;
}

bool doubts_find(const struct bones *b, int frames, const int32_t *areas, const double (*const places[WAYS])[3], uint32_t *doubts)
{
    int32_t *steady = malloc(frames * sizeof *steady), *sorted = malloc(frames * sizeof *sorted);
    bool room = steady && sorted;
    for (int f = 0; room && f < frames; f++) steady[f] = middle_around(areas, frames, f);
    if (room) {
        for (int f = 0; f < frames; f++) sorted[f] = areas[f];
        qsort(sorted, frames, sizeof *sorted, by_size);
    }
    for (int f = 0; room && f < frames; f++) {
        int32_t most = 0;
        for (int g = max(0, f - AROUND); g <= min(frames - 1, f + AROUND); g++) most = max(most, steady[g]);
        doubts[f] = steady[f] < most * HIDDEN_BELOW ? HIDDEN : 0;
        if (areas[f] < sorted[frames / 2] * LOST_BELOW) doubts[f] |= NOT_FOUND;
        size_t at = (size_t)f * b->count;
        for (int w = 1; w < WAYS; w++)
            for (int v = 0; v < w; v++) if (are_apart(b, places[v] + at, places[w] + at)) doubts[f] |= APART;
    }
    free(steady);
    free(sorted);
    return room;
}
