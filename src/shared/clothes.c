/* clothes.c: maps how far out a dancer's clothes and body are round her hips in one frame, and tells how deep a point or an arm is in them.
 * In:     points of her clothes and body, points of her arms, and her hips, all on the stage
 * Out:    m
 * Test:   tests/6_check/test_check.c */
#include "clothes.h"
#include "bone_name.h"
#include "even.h"
#include <stdlib.h>
#include <string.h>

static const double LOWEST = -0.75, EACH_HEIGHT = 0.02;    /* m from her hips: below the longest skirt; and up to 45 cm above them */

static const double SAME_POINT = 0.001;    /* m; where a seam cuts the skin its points are there twice */
static const double OF_THE_ARM = 0.97;     /* so many of an arm's points are no deeper than what is told: a finger's tip in a fold is nothing */
enum { EACH_OF_ARMS = 5 };                 /* each fifth point of an arm; they are a few millimetres apart */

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

double clothes_deeper(const struct clothes *c, struct vec at, struct vec *way_in)
{
    static const double AT_THE_MIDDLE = 1e-6;    /* m; nearer than that to the line through her hips no way is any shorter than another */
    double height = (at.y - LOWEST) / EACH_HEIGHT, way = way_round(at.x, at.z);
    if (way_in) *way_in = (struct vec){ 0 };
    if (!(height >= 0 && height <= HEIGHTS - 1)) return 0;
    int h = min((int)height, HEIGHTS - 2), w = (int)way, next = (w + 1) % WAYS_ROUND;
    double up = height - h, on = way - w;
    w %= WAYS_ROUND;
    double below = c->out[h][w] * (1 - on) + c->out[h][next] * on, above = c->out[h + 1][w] * (1 - on) + c->out[h + 1][next] * on;
    double deep = below * (1 - up) + above * up - hypot(at.x, at.z);
    if (deep <= 0) return 0;
    if (way_in) {
        double off = fmax(hypot(at.x, at.z), AT_THE_MIDDLE);
        double round = ((c->out[h][next] - c->out[h][w]) * (1 - up) + (c->out[h + 1][next] - c->out[h + 1][w]) * up) * WAYS_ROUND / WHOLE_TURN / (off * off);
        *way_in = (struct vec){ round * at.z - at.x / off, (above - below) / EACH_HEIGHT, -round * at.x - at.z / off };
    }
    return deep;
}

double clothes_depth(const struct clothes *c, struct vector at, struct vector hips)
{
    return clothes_deeper(c, (struct vec){ (double)at.x - hips.x, (double)at.y - hips.y, (double)at.z - hips.z }, NULL);
}

void clothes_soften(const struct clothes *c, struct clothes *softer)
{
    for (int h = 0; h < HEIGHTS; h++) for (int w = 0; w < WAYS_ROUND; w++)
        softer->out[h][w] = c->out[h][w] / 2 + (c->out[h][w] + c->out[h][(w + 1) % WAYS_ROUND] + c->out[h][(w + WAYS_ROUND - 1) % WAYS_ROUND]) / 6;
}

/* ---- An arm ---- */

static bool holds_one(const char *bone, const char *const *those, int count)
{
    for (int i = 0; i < count; i++) if (strstr(bone, those[i])) return true;
    return false;
}
static bool moves_arm(const char *bone)    /* from the elbow on */
{
    static const char *const THOSE[] = { "L Forearm", "L Hand", "L Finger", "R Forearm", "R Hand", "R Finger" }, *const HANGS_ON_IT[] = { "_ForeArm", "_Forearm" };
    return name_on_body(bone) ? holds_one(bone, THOSE, _countof(THOSE)) : holds_one(bone, HANGS_ON_IT, _countof(HANGS_ON_IT));
}

void clothes_choose(const struct character *c, struct skin *arms, struct skin *clothes)
{
    skin_choose(c, moves_arm, SAME_POINT, EACH_OF_ARMS, arms);
    skin_choose(c, skin_is_clothes, SAME_POINT, 1, clothes);
}

double clothes_arm_depth(const struct clothes *c, const struct skin *arms, const struct vector *at, struct vector hips, int side, float *room)
{
    int count = 0;
    for (int i = 0; i < arms->count; i++) if (point_is_of(&arms->points[i], side)) room[count++] = (float)clothes_depth(c, at[i], hips);
    return (float)share_below(room, count, OF_THE_ARM);
}
