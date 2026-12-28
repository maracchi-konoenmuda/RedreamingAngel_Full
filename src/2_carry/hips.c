/* hips.c: where the hips of a dancer are, as they were read, evened out: the way of sight and how far away each by itself, and calm while both feet stand.
 * In:     a reading of a dancer, picture by picture; the studio's camera; frames in which nobody can see them
 * Out:    where the hips are from the camera, in m
 * Test:   tests/2_carry/test_carry.c */
#include "hips.h"
#include "bone_name.h"
#include "calm.h"
#include "even.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

/* The numbers here, but for those of who stands still, are those of the earlier project, as in taken.c. */
static const double SIGHT_EVENED = 1.8;                        /* pictures: the way of sight to her hips */
enum { AWAY_SHAKES = 7 }; static const double AWAY_EVENED = 5;    /* pictures; how far away she is shakes more */
enum { BY_BEFORE = 7 };                                        /* pictures; so many before and after say how far away she is where she is lost: enough that a single wrong one does not count */
/* While both feet stand she is as far away as she was, however the reading jumps: it may be off by 4 cm from one picture to the next, and the sigma above leaves enough of that to be
 * seen as a twitch. What is slower goes with the feet, which are held on their spots. A foot goes somewhere if the middle of so many pictures is further on than that, in twice so many. */
enum { STILL_SHAKES = 41, STILL_AROUND = 12 }; static const double STILL_GOES = 0.03, STILL_COMES = 8;    /* pictures, m, pictures */

int hips_first_frame(const struct seen *s) { return (int)floor(s->begins * FRAMES_A_SECOND + 0.5); }    /* of the timeline */

/* While she is lost she goes from as far away as she was before to as far as she is after it. If the reading has only one of the two, she stays as far away as that says. */
static void away_while_lost(double *row, int n, struct frames lost)
{
    int from = max(lost.first, 0), until = min(lost.last, n - 1), before = min(BY_BEFORE, from + 1), after = min(BY_BEFORE, n - until);
    if (from > until) return;                                /* it is of another part */
    double was = 0, is = 0;
    if (before == BY_BEFORE) was = middle_of(row + from - BY_BEFORE + 1, BY_BEFORE); else if (from) was = middle_of(row, from);
    if (after == BY_BEFORE) is = middle_of(row + until, BY_BEFORE); else if (until < n - 1) is = middle_of(row + until + 1, n - 1 - until);
    if (!from) was = is;
    if (until == n - 1) is = was;
    for (int p = from; p <= until; p++) row[p] = was + (is - was) * eased((double)(p - from) / max(until - from, 1));
}

static const struct vec *hips_at(const struct seen *s, int picture, int hips) { return (const struct vec *)s->one.places[(size_t)picture * s->joints + hips]; }

/* How much of 1 both of her feet stand still, by where in the picture their balls are on the floor: a way towards the camera is hardly seen there, and counts as much as one aside. */
static double *stands_still(const struct seen *s, const struct studio *studio)
{
    int n = s->pictures;
    double *row[2], *even[2], *still = room_for(n, sizeof *still), *to = room_for(n, sizeof *to);
    for (int k = 0; k < 2; k++) { row[k] = room_for(n, sizeof *row[k]); even[k] = room_for(n, sizeof *even[k]); }
    for (int p = 0; p < n; p++) still[p] = 1;
    for (int side = 0; side < SIDES; side++) {
        seen_ball(s, side, row[0], row[1]);
        for (int k = 0; k < 2; k++) even_shakes(row[k], n, STILL_SHAKES, even[k]);
        for (int p = 0; p < n; p++) studio_floor(studio, even[0][p], even[1][p], 0, &even[0][p], &even[1][p]);
        for (int p = 0; p < n; p++) {
            int before = max(p - STILL_AROUND, 0), after = min(p + STILL_AROUND, n - 1);
            if (hypot(even[0][after] - even[0][before], even[1][after] - even[1][before]) > STILL_GOES) still[p] = 0;
        }
    }
    even_softly(still, n, STILL_COMES, to);
    for (int p = 0; p < n; p++) to[p] = fmax(2 * to[p] - 1, 0);    /* wholly gone where a foot begins to go */
    for (int k = 0; k < 2; k++) { free(row[k]); free(even[k]); }
    free(still);
    return to;
}

/* Where her hips are: the way of sight is seen well and how far away she is badly, so each is evened out by itself. */
void hips_take(const struct seen *s, const struct studio *studio, int hips, const struct frames *lost, int lost_count, struct vec *to)
{
    int n = s->pictures, begins = hips_first_frame(s);
    double *row[3], *even = room_for(n, sizeof *even), *slow = room_for(n, sizeof *slow), *still = stands_still(s, studio);
    for (int k = 0; k < 3; k++) row[k] = room_for(n, sizeof *row[k]);
    for (int p = 0; p < n; p++) {
        struct vec v = *hips_at(s, p, hips);
        row[0][p] = v.x / v.z;
        row[1][p] = v.y / v.z;
        row[2][p] = v.z;
    }
    for (int i = 0; i < lost_count; i++) away_while_lost(row[2], n, (struct frames){ lost[i].first - begins, lost[i].last - begins });
    even_softly(row[0], n, SIGHT_EVENED, even);
    memcpy(row[0], even, n * sizeof *even);
    even_softly(row[1], n, SIGHT_EVENED, even);
    memcpy(row[1], even, n * sizeof *even);
    even_shakes(row[2], n, STILL_SHAKES, even);
    even_softly(even, n, SLOW_WAY, slow);
    even_shakes(row[2], n, AWAY_SHAKES, even);
    even_softly(even, n, AWAY_EVENED, row[2]);
    for (int p = 0; p < n; p++) row[2][p] += (slow[p] - row[2][p]) * still[p];
    for (int p = 0; p < n; p++) to[p] = (struct vec){ row[0][p] * row[2][p], row[1][p] * row[2][p], row[2][p] };
    calm_places(to, n);
    for (int k = 0; k < 3; k++) free(row[k]);
    free(even);
    free(slow);
    free(still);
}
