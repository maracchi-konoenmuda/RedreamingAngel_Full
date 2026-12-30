/* measure.c: goes over a dance once and measures all that the checks ask of one dancer, frame by frame, on all cores.
 * In:     a dancer in one outfit with her dance, and her mark
 * Out:    where her joints and soles are in each frame, how far her feet are bent, and how deep her arms are in her clothes
 * Test:   tests/6_check/test_check.c */
#include "measure.h"
#include "alike.h"
#include "clothes.h"
#include "exact.h"
#include "memory.h"
#include "pose.h"
#include "skin.h"
#include "stands.h"
#include <float.h>
#include <stdlib.h>
#include <string.h>

enum { AT_ONCE = 16 };                     /* frames that a core takes at a time; the cores are of two speeds */

/* The points that are looked at, and room for them while the frames are gone over, for each core its own. */
enum { SHOES, ARMS, CLOTHES, KINDS };
struct at_work { struct pose pose; struct matrix *moved[KINDS]; struct vector *at[KINDS]; float *deep; struct clothes clothes; };

static void work_begin(const struct character *c, const struct skin skins[KINDS], struct at_work *w)
{
    if (!pose_create(c, &w->pose)) stop_for_memory();
    for (int kind = 0; kind < KINDS; kind++) {
        w->moved[kind] = room_for(skins[kind].joint_count, sizeof *w->moved[kind]);
        w->at[kind] = room_for(skins[kind].count, sizeof *w->at[kind]);
    }
    w->deep = room_for(skins[ARMS].count, sizeof *w->deep);
}
static void work_end(struct at_work *w)
{
    pose_free(&w->pose);
    for (int kind = 0; kind < KINDS; kind++) { free(w->moved[kind]); free(w->at[kind]); }
    free(w->deep);
}

static float lowest_of(const struct skin *shoes, const struct vector *at, int side)
{
    float lowest = FLT_MAX;
    for (int i = 0; i < shoes->count; i++) if (point_is_of(&shoes->points[i], side)) lowest = fminf(lowest, at[i].y);
    return lowest;
}

static void measure_frame(const struct body *b, struct spot mark, const struct skin skins[KINDS], int f, struct at_work *w, struct measured *m)
{
    pose_take(&b->character, &b->dance.clip, f / (double)b->dance.clip.rate, &w->pose);
    pose_place(&b->character, mark, &w->pose);
    for (int joint = 0; joint < JOINTS; joint++) m->joints[joint][f] = bone_place(&w->pose.places[b->joints[joint]]);
    for (int kind = 0; kind < KINDS; kind++) skin_place(&skins[kind], w->pose.places, w->moved[kind], w->at[kind]);
    struct vector hips = m->joints[PELVIS][f];
    clothes_take(&w->clothes, w->at[CLOTHES], skins[CLOTHES].count, hips);
    for (int side = 0; side < SIDES; side++) {
        const uint32_t foot = b->joints[joint_of(FOOT, side)];
        m->bends[side][f] = (float)degrees_apart(turn_exactly(w->pose.placed[foot].turn), turn_exactly(b->character.bones[foot].built.turn));
        if (m->soles[side]) m->soles[side][f] = lowest_of(&skins[SHOES], w->at[SHOES], side);
        if (m->arms[side]) m->arms[side][f] = (float)clothes_arm_depth(&w->clothes, &skins[ARMS], w->at[ARMS], hips, side, w->deep);
    }
}

static void take_over(const struct measured *from, int f, struct measured *m)
{
    for (int joint = 0; joint < JOINTS; joint++) m->joints[joint][f] = from->joints[joint][f];
    for (int side = 0; side < SIDES; side++) {
        m->bends[side][f] = from->bends[side][f];
        if (m->soles[side]) m->soles[side][f] = from->soles[side][f];
        if (m->arms[side]) m->arms[side][f] = from->arms[side][f];
    }
}

static bool has_side(const struct skin *s, int side)
{
    for (int i = 0; i < s->count; i++) if (point_is_of(&s->points[i], side)) return true;
    return false;
}

void measure(const struct body *b, struct spot mark, const struct like *like, struct measured *m)
{
    struct skin skins[KINDS];
    struct at_work w;
    *m = (struct measured){ .frames = (int)b->dance.clip.frames };
    skin_choose_soles(&b->character, &skins[SHOES]);
    clothes_choose(&b->character, &skins[ARMS], &skins[CLOTHES]);
    work_begin(&b->character, skins, &w);
    pose_take(&b->character, &NOTHING_MOVES, 0, &w.pose);
    pose_place(&b->character, (struct spot){ 0 }, &w.pose);
    for (int joint = 0; joint < JOINTS; joint++) {
        m->built[joint] = bone_place(&w.pose.places[b->joints[joint]]);
        m->joints[joint] = room_for(m->frames, sizeof *m->joints[joint]);
    }
    work_end(&w);
    for (int side = 0; side < SIDES; side++) {
        m->bends[side] = room_for(m->frames, sizeof *m->bends[side]);
        if (has_side(&skins[SHOES], side)) m->soles[side] = room_for(m->frames, sizeof *m->soles[side]);
        if (has_side(&skins[ARMS], side) && skins[CLOTHES].count) m->arms[side] = room_for(m->frames, sizeof *m->arms[side]);
    }

    bool *alike = like ? alike_frames(&b->dance.clip, &like->body->dance.clip) : NULL;
    int f;    /* OpenMP gives each core one of its own */
#pragma omp parallel
    {
        struct at_work mine;
        work_begin(&b->character, skins, &mine);
#pragma omp for schedule(dynamic, AT_ONCE)
        for (f = 0; f < m->frames; f++) if (alike && alike[f]) take_over(like->measured, f, m); else measure_frame(b, mark, skins, f, &mine, m);
        work_end(&mine);
    }
    free(alike);
    for (int side = 0; side < SIDES; side++) stands_take(m, side);
    for (int kind = 0; kind < KINDS; kind++) skin_free(&skins[kind]);
}

void measured_free(struct measured *m)
{
    for (int joint = 0; joint < JOINTS; joint++) free(m->joints[joint]);
    for (int side = 0; side < SIDES; side++) { free(m->bends[side]); free(m->soles[side]); free(m->arms[side]); }
    *m = (struct measured){ 0 };
}
