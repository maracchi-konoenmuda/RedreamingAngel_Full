/* compare.c: whether two readings of the same frames are the same, within a limit that the owner has accepted.
 * In:     two readings of one dancer
 * Out:    how far they are apart, in words; and whether that is within the limit
 * Test:   tests/1_read/test_like.c */
#include "compare.h"
#include "dance_text.h"
#include "doubts.h"
#include <windows.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Accepted by the owner on 2026-12-27 (#18). The smallest mistakes that were tried on the earlier readings, such as a frame too late or one of the three ways
 * missing, put 5 of 100 values further off than 7 mm, 21 mm and 1.9 degrees: a quarter of that tells them from the rounding of a graphics card.
 * Where a dancer is hidden, rounding alone can tip the model into another guess. So beyond the second limit a value may be only where the EARLIER reading is in doubt already, and it is told: by its own doubts a reading that went wrong would excuse itself.
 * Fingers, eyes, jaw and the tips of the body are left out, as GEM-X does not read them. */
enum measure { JOINTS, HIPS, TURNS, MEASURES };
static const struct { const char *is, *unit; double most_within, all_within; } LIMITS[MEASURES] = {
    { "joints against the hips", "mm", 2, 20 }, { "place of the hips", "mm", 5, 50 }, { "turn of each joint", "degrees", 0.5, 5 },
};
static const double MOST = 0.95;    /* of the values: this many within the first limit */
static const double DEGREES = 180 / 3.14159265358979;    /* in one radian */

struct apart { float *values; size_t count; float *of_frame; };    /* of_frame: the largest in each */

static int by_size(const void *a, const void *b)
{
    float x = *(const float *)a, y = *(const float *)b;
    return (x > y) - (x < y);
}

static double place_apart(const float a[3], const float b[3], const float from_a[3], const float from_b[3])    /* mm */
{
    double sum = 0;
    for (int k = 0; k < 3; k++) { double d = ((double)a[k] - from_a[k]) - ((double)b[k] - from_b[k]); sum += d * d; }
    return sqrt(sum) * 1000;
}

static double turn_apart(const float a[4], const float b[4])    /* degrees; by the sine too, as the cosine of a small angle says nothing */
{
    const double back[4] = { -a[0], -a[1], -a[2], a[3] }, there[4] = { b[0], b[1], b[2], b[3] };
    double between[4];
    turn_by(back, there, between);
    return 2 * atan2(sqrt(between[0] * between[0] + between[1] * between[1] + between[2] * between[2]), fabs(between[3])) * DEGREES;
}

static void measure(const struct reading *r, const struct joints *a, const struct joints *b, enum measure what, struct apart *apart)
{
    static const float NOWHERE[3] = { 0 };
    int joints = r->head->joints;
    apart->count = 0;
    for (int f = 0; f < r->head->frames; f++) {
        size_t at = (size_t)f * joints;
        apart->of_frame[f] = 0;
        for (int j = 0; j < joints; j++) {
            if (!r->bones.of_body[j] || (what == HIPS && j) || (what == JOINTS && !j)) continue;
            double off = what == TURNS ? turn_apart(a->turns[at + j], b->turns[at + j])
                       : what == HIPS ? place_apart(a->places[at], b->places[at], NOWHERE, NOWHERE)
                                      : place_apart(a->places[at + j], b->places[at + j], a->places[at], b->places[at]);
            if (!isfinite(off)) off = HUGE_VALF;
            apart->values[apart->count++] = (float)off;
            apart->of_frame[f] = max(apart->of_frame[f], (float)off);
        }
    }
}

static bool put(struct bytes *b, const char *format, ...)
{
    char line[512];
    va_list values;
    va_start(values, format);
    int length = _vsnprintf_s(line, sizeof line, _TRUNCATE, format, values);
    va_end(values);
    return bytes_put(b, line, length < 0 ? strlen(line) : (size_t)length);
}

/* Every moment with a value beyond the second limit. Whether all of them are in doubt. */
static bool put_moments(const struct reading *before, const struct apart *apart, enum measure what, struct bytes *words, bool *room)
{
    bool all_doubted = true;
    double limit = LIMITS[what].all_within;
    for (int f = 0; f < before->head->frames; f++) {
        if (!(apart->of_frame[f] > limit)) continue;
        int last = f, sure = 0;
        float most = 0;
        for (int g = f; g < before->head->frames && g <= last + DOUBTS_GAP; g++) {
            if (!(apart->of_frame[g] > limit)) continue;
            last = g;
            sure += !before->doubts[g];
            most = max(most, apart->of_frame[g]);
        }
        *room = *room && put(words, "        %.3f to %.3f s: up to %.1f %s, %s\n", (double)(before->head->first + f) / FRAMES_A_SECOND, (double)(before->head->first + last) / FRAMES_A_SECOND, most,
                             LIMITS[what].unit, sure ? "WHERE THE EARLIER READING IS NOT IN DOUBT" : "where the earlier reading is in doubt");
        all_doubted = all_doubted && !sure;
        f = last;
    }
    return all_doubted;
}

static bool are_of_the_same(const struct reading *a, const struct reading *b, char *why)
{
    return (!strcmp(a->head->dancer, b->head->dancer) && a->head->first == b->head->first && a->head->frames == b->head->frames && a->head->joints == b->head->joints
            && !memcmp(a->bones.names, b->bones.names, sizeof a->bones.names))
        || refuse(why, "the two readings are not of the same dancer, frames and joints.");
}

enum sameness compare_readings(const struct reading *before, const struct reading *again, struct bytes *words, char why[REASON_ROOM])
{
    static const char *const WHICH[WAYS + 1] = { "as filmed", "mirrored", "wider", "made one" };
    if (!are_of_the_same(before, again, why)) return NOT_COMPARED;
    size_t frames = again->head->frames;
    struct apart apart = { malloc(frames * again->head->joints * sizeof *apart.values), 0, malloc(frames * sizeof *apart.of_frame) };
    bool room = apart.values && apart.of_frame, same = true;
    for (int w = 0; room && w <= WAYS; w++) {
        room = put(words, "%s, %s:\n", again->head->dancer, WHICH[w]);
        for (int m = 0; room && m < MEASURES; m++) {
            measure(again, w < WAYS ? &before->ways[w] : &before->one, w < WAYS ? &again->ways[w] : &again->one, (enum measure)m, &apart);
            qsort(apart.values, apart.count, sizeof *apart.values, by_size);
            double most = apart.values[(size_t)ceil(apart.count * MOST) - 1], largest = apart.values[apart.count - 1];
            bool within = most <= LIMITS[m].most_within;
            room = put(words, "    %s: 95 of 100 within %.3f %s (limit %g), all within %.3f (limit %g)%s\n", LIMITS[m].is, most, LIMITS[m].unit, LIMITS[m].most_within, largest,
                       LIMITS[m].all_within, within ? "" : ": NOT THE SAME");
            if (!put_moments(before, &apart, (enum measure)m, words, &room)) within = false;
            same = same && within;
        }
    }
    free(apart.values);
    free(apart.of_frame);
    if (!room) { refuse(why, "there is no memory to compare the readings."); return NOT_COMPARED; }
    return same ? SAME : NOT_THE_SAME;
}
