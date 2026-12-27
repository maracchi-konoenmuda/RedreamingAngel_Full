/* clothes.c: maps how far out a dancer's clothes and body are round her hips in one frame, and tells how deep a point is in them.
 * In:     points of her clothes and body, points of an arm, and her hips, all on the stage
 * Out:    m
 * Test:   tests/6_check/test_check.c */
#include "clothes.h"
#include <stdlib.h>
#include <string.h>

static const double LOWEST = -0.75, EACH_HEIGHT = 0.02;    /* m from her hips: below the longest skirt; and up to 45 cm above them */

static double way_round(double x, double z) { return (atan2(x, z) / WHOLE_TURN + 0.5) * WAYS_ROUND; }

void clothes_take(struct clothes *c, const struct vector *at, int count, struct vector hips)
{
    struct clothes raw, wide;
    memset(&raw, 0, sizeof raw);
    for (int i = 0; i < count; i++) {
        float x = at[i].x - hips.x, y = at[i].y - hips.y, z = at[i].z - hips.z;
        long height = min(max(lrint((y - LOWEST) / EACH_HEIGHT), 0), HEIGHTS - 1), way = lrint(way_round(x, z)) % WAYS_ROUND;
        float *out = &raw.out[height][way];
        *out = fmaxf(*out, hypotf(x, z));
    }
    /* A point stands for a little to both of its sides, and a height without any point there takes the less of the two next to it. */
    for (int h = 0; h < HEIGHTS; h++) for (int w = 0; w < WAYS_ROUND; w++)
        wide.out[h][w] = fmaxf(raw.out[h][w], fmaxf(raw.out[h][(w + 1) % WAYS_ROUND], raw.out[h][(w + WAYS_ROUND - 1) % WAYS_ROUND]));
    for (int h = 0; h < HEIGHTS; h++) for (int w = 0; w < WAYS_ROUND; w++)
        c->out[h][w] = wide.out[h][w] > 0 ? wide.out[h][w] : fminf(wide.out[max(h - 1, 0)][w], wide.out[min(h + 1, HEIGHTS - 1)][w]);
}

double clothes_depth(const struct clothes *c, struct vector at, struct vector hips)
{
    double x = (double)at.x - hips.x, z = (double)at.z - hips.z, height = ((double)at.y - hips.y - LOWEST) / EACH_HEIGHT, way = way_round(x, z);
    if (!(height >= 0 && height <= HEIGHTS - 1)) return 0;
    int h = min((int)height, HEIGHTS - 2), w = (int)way, next = (w + 1) % WAYS_ROUND;
    double up = height - h, on = way - w;
    w %= WAYS_ROUND;
    double below = c->out[h][w] * (1 - on) + c->out[h][next] * on, above = c->out[h + 1][w] * (1 - on) + c->out[h + 1][next] * on;
    return fmax(below * (1 - up) + above * up - hypot(x, z), 0);
}
