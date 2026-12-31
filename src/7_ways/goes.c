/* goes.c: goes over a stretch of a dance on all cores, and works out where eight joints are and how fast they go, each against what carries it.
 * In:     a dancer with her dance, and the frames
 * Out:    a row of places and one of speeds for each joint. What one frame gives goes to a place of its own: so all is the same on any number of cores
 * Test:   tests/7_ways/test_ways.c */
#include "goes.h"
#include "memory.h"
#include "pose.h"
#include "way_bow.h"
#include <windows.h>
#include <stdlib.h>

const char *const JOINT_WORDS[JOINTS] = { "elbow", "wrist", "knee", "ankle" };

/* The bone that begins at each joint; what sees it, the stage if that is NULL; and the bone round whose beginning it goes, if it hangs on one alone. */
static const struct { const char *names[SIDES], *seen_by, *round[SIDES]; } BONES[JOINTS] = {
    { { "L Forearm", "R Forearm" }, "Spine2", { "L UpperArm", "R UpperArm" } }, { { "L Hand", "R Hand" }, "Spine2" }, { { "L Calf", "R Calf" }, "Pelvis", { "L Thigh", "R Thigh" } }, { { "L Foot", "R Foot" }, NULL },
};
struct found { int bones[JOINTS][SIDES], seen_by[JOINTS], round[JOINTS][SIDES]; };    /* seen_by: -1 for the stage; round: -1 for none */

static bool find_bones(const struct character *c, struct found *found, char *why)
{
    for (int j = 0; j < JOINTS; j++) for (int k = 0; k < SIDES; k++) {
        const char *const names[] = { BONES[j].names[k], BONES[j].seen_by, BONES[j].round[k] };
        int *const to[] = { &found->bones[j][k], &found->seen_by[j], &found->round[j][k] };
        for (int n = 0; n < _countof(names); n++) {
            *to[n] = names[n] ? character_bone_of_body(c, names[n]) : -1;
            if (names[n] && *to[n] < 0) return refuse(why, "she has no bone \"%s\".", names[n]);
        }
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
        for (int side = 0; side < SIDES; side++) {
            const int round = found->round[j][side];
            const struct vec is = stands(pose, found->bones[j][side]);
            g->at[j][side][i] = turn_vec(upright, minus(is, from));
            if (round >= 0) g->reach[j][side][i] = long_is(minus(is, stands(pose, round))) / d->leg;
        }
    }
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
        g->reach[j][side] = room_for(g->count, sizeof(double));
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
    for (int j = 0; j < JOINTS; j++) for (int side = 0; side < SIDES; side++) {
        joint_legs(g->at[j][side], g->count, d->leg, g->legs[j][side]);
        joint_speeds(g->legs[j][side], g->count, g->speeds[j][side]);
    }
    return true;
}

void goes_free(struct goes *g)
{
    for (int j = 0; j < JOINTS; j++) for (int side = 0; side < SIDES; side++) { free(g->at[j][side]); free(g->legs[j][side]); free(g->speeds[j][side]); free(g->reach[j][side]); }
    *g = (struct goes){ 0 };
}
