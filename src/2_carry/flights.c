/* flights.c: takes a dancer who leaps evenly over the floor, from where they take off to where they land.
 * In:     what was read of a dancer; which foot stands when
 * Out:    where hips and legs are while neither foot is on the floor
 * Test:   tests/2_carry/test_carry.c
 *
 * In the air nothing can push anybody: a body goes on over the floor as it took off, and only up and down does its way bend. But how far away somebody is the reading knows badly there, as no shoe on the
 * floor says it, and it may be off by 15 cm and back within half a second. So that goes evenly, and all of the body lies where it was seen in the picture, only so much nearer or further away. */
#include "flights.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double OFF_THE_FLOOR = 0.10;          /* m; the lower ball comes up so far in a leap: 18 cm and more in those that were looked at, and at most 6 between two steps, where the reading is left as it is */
static const double KEPT_AHEAD = 0.1;              /* m; nobody is nearer to the camera than that, which would leave no way of sight */

/* How high the lower one of both balls comes. floors: of each foot. */
static double comes_up(const struct taken *t, struct run r, const double floors[SIDES])
{
    double most = 0;
    for (int f = r.first; f < r.after; f++) most = fmax(most, fmin(t->joints[leg_on(AT_BALL, LEFT)][f].y - floors[LEFT], t->joints[leg_on(AT_BALL, RIGHT)][f].y - floors[RIGHT]));
    return most;
}

/* From the last frame before the flight to the first one after it. */
static void go_evenly(struct taken *t, struct run r)
{
    struct vec *hips = t->joints[AT_HIPS];
    double from = hips[r.first - 1].z, to = hips[r.after].z;
    for (int f = r.first; f < r.after; f++) {
        double away = from + (to - from) * (f - r.first + 1) / (r.after - r.first + 1);
        struct vec sight = minus(hips[f], (struct vec){ 0, t->eye, 0 });
        if (fabs(sight.z) < KEPT_AHEAD) continue;
        struct vec by = times(sight, away / sight.z - 1);
        for (int j = 0; j < LEG_JOINTS; j++) t->joints[j][f] = plus(t->joints[j][f], by);
    }
}

void flights_even(struct taken *t, const struct stands feet[SIDES])
{
    int n = t->count;
    bool *air = room_for(n, sizeof *air);
    double *high = room_for(n, sizeof *high), floors[SIDES];
    memset(air, true, n * sizeof *air);
    for (int side = 0; side < SIDES; side++) {
        for (int i = 0; i < feet[side].count; i++) for (int f = feet[side].runs[i].first; f < feet[side].runs[i].after; f++) air[f] = false;
        for (int f = 0; f < n; f++) high[f] = t->joints[leg_on(AT_BALL, side)][f].y;
        floors[side] = stands_floor(high, n);
    }
    for (struct run r = { 0 }; next_run(air, n, &r);) if (r.first > 0 && r.after < n && comes_up(t, r, floors) > OFF_THE_FLOOR) go_evenly(t, r);
    free(air);
    free(high);
}
