/* rows.c: goes over a stretch of a dance on all cores, and works out where every part of her is, how fast it goes, and how all that hangs lies and turns.
 * In:     a dancer with her dance, and the frames
 * Out:    rows of numbers, one for each frame. What one frame gives goes to a place of its own, and sums are added up on one core: so all is the same on any number of them
 * Test:   tests/7_flow/test_flow.c */
#include "rows.h"
#include "even.h"
#include "memory.h"
#include "pose.h"
#include <math.h>
#include <stdlib.h>

static const double SOFTLY = 1.0;                  /* frames, the sigma of a bell curve: the game's clips have 30 frames a second, and would speed up and slow down in every second one of ours */

static const double WHOLE_SOFTLY = 1.5;            /* frames; once more for the whole body, so that a ripple of one hand is no key pose */
static const double WEIGHTS[BODY_PARTS] = { 1.5, 1.5, 0.75, 1, 1, 1.5 };    /* of each part on each side: trunk before head and legs, and those before arms. Without them the hands, which are the fastest, would drown the rest */

/* m, three of each frame; how hips, chest and head are turned in each; and of each strand in each frame, how its carrier is turned */
struct seen { double *points[BODY_PARTS][SIDES], *balls[SIDES]; struct turn *body[PART_HEAD + 1], *carriers; };

static struct vector end_of(const struct strand *s, const struct matrix *places) { return place_from(&places[s->to], s->end); }

static int strands_of(const struct dancer *d) { int n = 0; for (int i = 0; i < d->thing_count; i++) n += d->things[i].strand_count; return n; }

static void keep_place(struct vector at, double *to) { to[0] = at.x; to[1] = at.y; to[2] = at.z; }

static void see_frame(const struct dancer *d, int dance_frame, int i, int strands, struct pose *pose, struct seen *seen, struct rows *r)
{
    const struct spot here = { 0 };
    pose_take(&d->character, &d->dance.clip, dance_frame / (double)FRAMES_A_SECOND, pose);
    pose_place(&d->character, here, pose);
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) {
        const struct matrix *place = &pose->places[d->points[part][side]];
        keep_place(bone_place(place), &seen->points[part][side][3 * i]);
    }
    for (int side = 0; side < SIDES; side++) keep_place(bone_place(&pose->places[d->balls[side]]), &seen->balls[side][3 * i]);
    for (int part = 0; part <= PART_HEAD; part++) seen->body[part][i] = pose_turned_on_stage(&d->character, here, pose, (int32_t)d->points[part][LEFT]);
    struct turn *carrier = &seen->carriers[(size_t)i * strands];
    for (int t = 0; t < d->thing_count; t++) for (int k = 0; k < d->things[t].strand_count; k++) {
        const struct strand *s = &d->things[t].strands[k];
        r->things[t].lies[(size_t)k * r->count + i] = unit_vector(way_between(bone_place(&pose->places[s->from]), end_of(s, pose->places)));
        *carrier++ = pose_turned_on_stage(&d->character, here, pose, s->carrier);
    }
}

/* Evens out a row of points, in legs, and tells how fast it goes: from the frame before to the one after. */
static void speeds_of(const double *points, int count, double leg, double *soft, double *speeds)
{
    even_columns(points, count, 3, SOFTLY, true, soft);
    for (int i = 0; i < 3 * count; i++) soft[i] /= leg;
    for (int i = 0; i < count; i++) {
        int before = max(i - 1, 0), after = min(i + 1, count - 1);
        double x = soft[3 * after] - soft[3 * before], y = soft[3 * after + 1] - soft[3 * before + 1], z = soft[3 * after + 2] - soft[3 * before + 2];
        speeds[i] = after > before ? sqrt(x * x + y * y + z * z) * FRAMES_A_SECOND / (after - before) : 0;
    }
}

static double angle_between(struct vector a, struct vector b) { return atan2(vector_length(cross(a, b)), dot(a, b)) * DEGREES; }
static double turned_from(struct turn a, struct turn b)
{
    struct turn t = combine_turns(b, turn_back(a));
    return 2 * atan2(sqrt((double)t.x * t.x + (double)t.y * t.y + (double)t.z * t.z), fabs(t.w)) * DEGREES;
}

static void body_turns(const struct turn *turned, int count, double *turns)
{
    double *row = room_for(count, sizeof *row);
    for (int i = 0; i < count; i++) {    /* from the frame before to the one after, as the speeds are taken: so nothing begins half a frame earlier by turning */
        int before = max(i - 1, 0), after = min(i + 1, count - 1);
        row[i] = after > before ? turned_from(turned[before], turned[after]) * FRAMES_A_SECOND / (after - before) : 0;
    }
    even_columns(row, count, 1, SOFTLY, true, turns);
    free(row);
}

static void whole_of(struct rows *r)
{
    double *row = room_for(r->count, sizeof *row), all = 0;
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) {
        all += WEIGHTS[part];
        for (int i = 0; i < r->count; i++) row[i] += WEIGHTS[part] * r->speeds[part][side][i];
    }
    for (int i = 0; i < r->count; i++) row[i] /= all;
    even_columns(row, r->count, 1, WHOLE_SOFTLY, true, r->whole);
    free(row);
}

/* Takes what was seen of the body, and gives it back. */
static void body_of(const struct dancer *d, struct seen *seen, struct rows *r)
{
    double *soft = room_for(3 * (size_t)r->count, sizeof *soft);
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) {
        speeds_of(seen->points[part][side], r->count, d->leg, r->places[part][side], r->speeds[part][side]);
        free(seen->points[part][side]);
    }
    for (int side = 0; side < SIDES; side++) {
        speeds_of(seen->balls[side], r->count, d->leg, soft, r->slides[side]);
        for (int i = 0; i < r->count; i++) r->heights[side][i] = soft[3 * i + 1] - d->stands_at / d->leg;
        free(seen->balls[side]);
    }
    for (int part = 0; part <= PART_HEAD; part++) { body_turns(seen->body[part], r->count, r->turns[part]); free(seen->body[part]); }
    whole_of(r);
    free(soft);
}

static void turning_of(const struct dancer *d, const struct seen *seen, int strands, struct rows *r)
{
    double *row = room_for(r->count, sizeof *row);
    for (int t = 0, first = 0; t < d->thing_count; first += d->things[t++].strand_count) {
        struct hanging *h = &r->things[t];
        int count = d->things[t].strand_count;
        if (!count) continue;
        for (int carried = 0; carried < 2; carried++) {
            for (int i = 0; i < r->count; i++) {
                int from = min(i, max(r->count - 2, 0)), to = min(from + 1, r->count - 1);
                row[i] = 0;
                for (int k = 0; k < count; k++)
                    row[i] += carried ? turned_from(seen->carriers[(size_t)from * strands + first + k], seen->carriers[(size_t)to * strands + first + k])
                                      : angle_between(h->lies[(size_t)k * r->count + from], h->lies[(size_t)k * r->count + to]);
                row[i] *= (double)FRAMES_A_SECOND / count;
            }
            even_columns(row, r->count, 1, SOFTLY, true, carried ? h->carried : h->turns);
        }
    }
    free(row);
}

bool rows_take(const struct dancer *d, int begins, struct frames frames, struct rows *r)
{
    int strands = strands_of(d);
    struct seen seen;
    *r = (struct rows){ .frames = { max(frames.first, begins), min(frames.last, begins + (int)d->dance.clip.frames - 1) }, .thing_count = d->thing_count };
    r->count = r->frames.last - r->frames.first + 1;
    if (r->count <= 0) return false;
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) {
        seen.points[part][side] = room_for(3 * (size_t)r->count, sizeof(double));
        r->places[part][side] = room_for(3 * (size_t)r->count, sizeof(double));
        r->speeds[part][side] = room_for(r->count, sizeof(double));
    }
    for (int side = 0; side < SIDES; side++) {
        seen.balls[side] = room_for(3 * (size_t)r->count, sizeof(double));
        r->slides[side] = room_for(r->count, sizeof(double));
        r->heights[side] = room_for(r->count, sizeof(double));
    }
    for (int part = 0; part <= PART_HEAD; part++) {
        seen.body[part] = room_for(r->count, sizeof(struct turn));
        r->turns[part] = room_for(r->count, sizeof(double));
    }
    r->whole = room_for(r->count, sizeof(double));
    seen.carriers = room_for((size_t)r->count * strands, sizeof *seen.carriers);
    r->things = room_for(r->thing_count, sizeof *r->things);
    for (int t = 0; t < r->thing_count; t++) if (d->things[t].strand_count) {
        r->things[t].turns = room_for(r->count, sizeof(double));
        r->things[t].carried = room_for(r->count, sizeof(double));
        r->things[t].lies = room_for((size_t)r->count * d->things[t].strand_count, sizeof(struct vector));
    }

    int i;    /* OpenMP gives each core one of its own */
#pragma omp parallel
    {
        struct pose pose;
        if (!pose_create(&d->character, &pose)) stop_for_memory();
#pragma omp for schedule(static)
        for (i = 0; i < r->count; i++) see_frame(d, r->frames.first - begins + i, i, strands, &pose, &seen, r);
        pose_free(&pose);
    }
    body_of(d, &seen, r);
    turning_of(d, &seen, strands, r);
    free(seen.carriers);
    return true;
}

void rows_free(struct rows *r)
{
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) { free(r->places[part][side]); free(r->speeds[part][side]); }
    for (int side = 0; side < SIDES; side++) { free(r->slides[side]); free(r->heights[side]); }
    for (int part = 0; part <= PART_HEAD; part++) free(r->turns[part]);
    free(r->whole);
    for (int t = 0; t < r->thing_count; t++) { free(r->things[t].turns); free(r->things[t].carried); free(r->things[t].lies); }
    free(r->things);
    *r = (struct rows){ 0 };
}
