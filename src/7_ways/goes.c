/* goes.c: goes over a stretch of a dance on all cores, and works out where eight joints are and how fast they go, each against what carries it.
 * In:     a dancer with her dance, and the frames
 * Out:    a row of places and one of speeds for each joint. What one frame gives goes to a place of its own: so all is the same on any number of cores
 * Test:   tests/7_ways/test_ways.c */
#include "goes.h"
#include "even.h"
#include "memory.h"
#include "pose.h"
#include <windows.h>
#include <stdlib.h>

const char *const JOINT_WORDS[JOINTS] = { "elbow", "wrist", "knee", "ankle" };
static const double SOFTLY = 1.0;                  /* frames, the sigma of a bell curve, as in 7_flow: the game's clips have 30 frames a second, and would speed up and slow down in every second one of ours */

/* The bone that begins at each joint, and what sees it: the stage if that is NULL. */
static const struct { const char *names[SIDES], *seen_by; } BONES[JOINTS] = {
    { { "L Forearm", "R Forearm" }, "Spine2" }, { { "L Hand", "R Hand" }, "Spine2" }, { { "L Calf", "R Calf" }, "Pelvis" }, { { "L Foot", "R Foot" }, NULL },
};
struct found { int bones[JOINTS][SIDES], seen_by[JOINTS]; };    /* seen_by: -1 for the stage */

static bool find_bones(const struct character *c, struct found *found, char *why)
{
    for (int j = 0; j < JOINTS; j++) for (int k = 0; k <= SIDES; k++) {
        const char *name = k < SIDES ? BONES[j].names[k] : BONES[j].seen_by;
        const int bone = name ? character_bone_of_body(c, name) : -1;
        if (name && bone < 0) return refuse(why, "she has no bone \"%s\".", name);
        if (k < SIDES) found->bones[j][k] = bone; else found->seen_by[j] = bone;
    }
    return true;
}

static struct vec stands(const struct pose *pose, int bone) { return exactly(bone_place(&pose->places[bone])); }

static void see_frame(const struct dancer *d, const struct found *found, int dance_frame, int i, struct pose *pose, struct goes *g)
{
    const struct spot here = { 0 };
    pose_take(&d->character, &d->dance.clip, dance_frame / (double)FRAMES_A_SECOND, pose);
    pose_place(&d->character, here, pose);
    for (int j = 0; j < JOINTS; j++) {
        const int by = found->seen_by[j];
        const struct vec from = by < 0 ? (struct vec){ 0 } : stands(pose, by);
        const struct quat upright = by < 0 ? NO_TURN : back(turn_exactly(pose_turned_on_stage(&d->character, here, pose, by)));
        for (int side = 0; side < SIDES; side++) g->at[j][side][i] = turn_vec(upright, minus(stands(pose, found->bones[j][side]), from));
    }
}

/* Evens out the places of a joint, in legs, and tells how fast it goes: from the frame before to the one after. */
static void speeds_of(const struct vec *at, int count, double leg, double *legs, double *speeds)
{
    double *row = room_for(3 * (size_t)count, sizeof *row);
    for (int i = 0; i < count; i++) { row[3 * i] = at[i].x / leg; row[3 * i + 1] = at[i].y / leg; row[3 * i + 2] = at[i].z / leg; }
    even_columns(row, count, 3, SOFTLY, true, legs);
    for (int i = 0; i < count; i++) {
        const int before = max(i - 1, 0), after = min(i + 1, count - 1);
        speeds[i] = after > before ? long_is(minus(vec_of(&legs[3 * after]), vec_of(&legs[3 * before]))) * FRAMES_A_SECOND / (after - before) : 0;
    }
    free(row);
}

bool goes_take(const struct dancer *d, int begins, struct frames frames, struct goes *g, char *why)
{
    struct found found;
    *g = (struct goes){ .frames = { max(frames.first, begins), min(frames.last, begins + (int)d->dance.clip.frames - 1) } };
    g->count = g->frames.last - g->frames.first + 1;
    if (g->count <= 0) return refuse(why, "her dance has none of these frames.");
    if (!find_bones(&d->character, &found, why)) return false;
    for (int j = 0; j < JOINTS; j++) for (int side = 0; side < SIDES; side++) {
        g->at[j][side] = room_for(g->count, sizeof(struct vec));
        g->legs[j][side] = room_for(3 * (size_t)g->count, sizeof(double));
        g->speeds[j][side] = room_for(g->count, sizeof(double));
    }
    int i;    /* OpenMP gives each core one of its own */
#pragma omp parallel
    {
        struct pose pose;
        if (!pose_create(&d->character, &pose)) stop_for_memory();
#pragma omp for schedule(static)
        for (i = 0; i < g->count; i++) see_frame(d, &found, g->frames.first - begins + i, i, &pose, g);
        pose_free(&pose);
    }
    for (int j = 0; j < JOINTS; j++) for (int side = 0; side < SIDES; side++) speeds_of(g->at[j][side], g->count, d->leg, g->legs[j][side], g->speeds[j][side]);
    return true;
}

void goes_free(struct goes *g)
{
    for (int j = 0; j < JOINTS; j++) for (int side = 0; side < SIDES; side++) { free(g->at[j][side]); free(g->legs[j][side]); free(g->speeds[j][side]); }
    *g = (struct goes){ 0 };
}
