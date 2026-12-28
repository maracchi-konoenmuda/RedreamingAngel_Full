/* read_figure.c: lays a dancer, as the AI model read her, on the studio's floor.
 * In:     joints in the studio, picture by picture, and how high the camera stands
 * Out:    the same joints, so large and so far away that the feet are on the floor
 * Test:   tests/2_carry/test_carry.c */
#include "read_figure.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

/* The figure of the AI model as it stands: how far its hips are over the floor, and how far under them these lie; its thigh and its shin. All m. */
#define HIPS_HIGH 0.965
#define ANKLE_UNDER 0.882
#define BALL_UNDER 0.930
#define TIPS_UNDER 0.946
const double READ_LEG = 0.415 + 0.385, READ_ANKLE = HIPS_HIGH - ANKLE_UNDER, READ_BALL = HIPS_HIGH - BALL_UNDER, READ_TIPS = HIPS_HIGH - TIPS_UNDER;

/* These two are of the earlier project, which gives no reason for their size. The accepted sections were made with them. */
enum { FLOOR_SHAKES = 41 }; static const double FLOOR_EVENED = 14;    /* pictures; how high her lowest foot is over the floor: slowly, so that a leap, which is shorter, stays one */

static double lowest(struct vec *const feet[SIDES][FEET_JOINTS], int p, double size)    /* how high her feet are over how they are when she stands */
{
    const double high[FEET_JOINTS] = { READ_ANKLE, READ_BALL, READ_TIPS };
    double least = INFINITY;
    for (int side = 0; side < SIDES; side++) for (int j = 0; j < FEET_JOINTS; j++) least = fmin(least, feet[side][j][p].y - high[j] * size);
    return least;
}

/* A leap in which she is off the floor for longer than half of FLOOR_SHAKES would count as a floor that is too high, and be taken from her: she would be pushed away from the camera and
 * come up less. So what goes up and comes down again within a leap's time is left out, and the floor goes over evenly from before it to after it. */
enum { LEAP_AMONG = 121, LEAP_LASTS = 60 };          /* pictures: among so many she stands in more than half, even if she leaps twice; and nobody is in the air for a second */
static const double LEAPS = 0.10, LANDS = 0.03;      /* m over how high her feet mostly are: more the reading is hardly ever wrong by, and with less she has not left the floor yet */

static void leave_out_leaps(double *row, int n)
{
    double *mostly = room_for(n, sizeof *mostly);
    even_shakes(row, n, LEAP_AMONG, mostly);
    for (int p = 1; p < n; p++) {
        if (row[p] < mostly[p] + LEAPS) continue;
        int before = p, after = p;
        while (before > 0 && row[before] > mostly[before] + LANDS) before--;
        while (after < n && row[after] > mostly[after] + LANDS) after++;
        if (after < n && row[before] <= mostly[before] + LANDS && after - before <= LEAP_LASTS)
            for (int k = before + 1; k < after; k++) row[k] = row[before] + (row[after] - row[before]) * (k - before) / (after - before);
        p = after;
    }
    free(mostly);
}

/* As large as she has to be for her feet to be on the floor, seen from the camera; and then along the line of sight until they are. */
double read_onto_floor(struct vec *const *joints, int joint_count, struct vec *const feet[SIDES][FEET_JOINTS], int n, double height)
{
    double *row = room_for(n, sizeof *row), *even = room_for(n, sizeof *even);
    const struct vec eye = { 0, height, 0 };
    for (int p = 0; p < n; p++) row[p] = height / (height - lowest(feet, p, 1));
    double size = middle_of(row, n);
    for (int j = 0; j < joint_count; j++) for (int p = 0; p < n; p++) joints[j][p] = plus_times(eye, minus(joints[j][p], eye), size);
    for (int p = 0; p < n; p++) row[p] = lowest(feet, p, size);
    leave_out_leaps(row, n);
    even_shakes(row, n, FLOOR_SHAKES, even);
    even_softly(even, n, FLOOR_EVENED, row);
    for (int p = 0; p < n; p++) {
        struct vec sight = minus(mix_vecs(feet[LEFT][0][p], feet[RIGHT][0][p], 0.5), eye), by = times(sight, -row[p] / sight.y);
        for (int j = 0; j < joint_count; j++) joints[j][p] = plus(joints[j][p], by);
    }
    free(row);
    free(even);
    return size;
}
