/* measure.c: goes over a dance once and measures all that the checks ask of one dancer, frame by frame, on all cores.
 * In:     a dancer in one outfit with her dance, and her mark
 * Out:    where her joints and soles are in each frame, how far her feet are bent and where they point, where face and eyes look, how far her hands are closed, and how deep her arms are in her clothes
 * Test:   tests/6_check/test_check.c */
#include "measure.h"
#include "alike.h"
#include "face.h"
#include "laid.h"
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

/* As she was built: which way is her left, and how head and eyes are turned. The first of these is the head, the eyes follow. */
struct built_face { struct vec left; struct quat turned[1 + SIDES]; };
static struct quat turned_on_stage(const struct body *b, struct spot mark, const struct pose *p, uint32_t bone) { return turn_exactly(pose_turned_on_stage(&b->character, mark, p, (int32_t)bone)); }
static struct built_face face_as_built(const struct body *b, const struct pose *p, const struct vector built[JOINTS])
{
    const struct vec to_left = minus(exactly(built[joint_of(THIGH, LEFT)]), exactly(built[joint_of(THIGH, RIGHT)]));
    struct built_face as = { .left = unit_vec((struct vec){ to_left.x, 0, to_left.z }), .turned = { turned_on_stage(b, (struct spot){ 0 }, p, b->joints[HEAD]) } };
    for (int side = 0; side < SIDES && b->has_eyes; side++) as.turned[1 + side] = turned_on_stage(b, (struct spot){ 0 }, p, b->eyes[side]);
    return as;
}

static void measure_face(const struct body *b, struct spot mark, const struct built_face *as, const struct pose *p, int f, struct measured *m)
{
    struct quat eyes[SIDES];
    for (int side = 0; side < SIDES && b->has_eyes; side++) eyes[side] = both(turned_on_stage(b, mark, p, b->eyes[side]), back(as->turned[1 + side]));
    const struct face face = face_of(as->left, both(turned_on_stage(b, mark, p, b->joints[HEAD]), back(as->turned[0])), b->has_eyes ? eyes : NULL);
    m->face_left[f] = (struct vector){ (float)face.left.x, (float)face.left.y, (float)face.left.z };
    m->face_up[f] = (float)face.up;
    if (m->eyes_aside) m->eyes_aside[f] = (float)face.eyes_aside;
}

/* As she was built: how each foot is turned, and which way goes across its sole. To the way it points it is as her left is to where she looks. */
struct built_feet { struct vec across[SIDES]; struct quat turned[SIDES]; };
static struct built_feet feet_as_built(const struct body *b, const struct pose *p, const struct vector built[JOINTS])
{
    struct built_feet as;
    for (int side = 0; side < SIDES; side++) {
        const struct vec ahead = minus(exactly(built[joint_of(TOE, side)]), exactly(built[joint_of(FOOT, side)]));
        as.across[side] = across(unit_vec((struct vec){ ahead.x, 0, ahead.z }), UPWARDS);
        as.turned[side] = turned_on_stage(b, (struct spot){ 0 }, p, b->joints[joint_of(FOOT, side)]);
    }
    return as;
}
static float foot_points(const struct body *b, struct spot mark, const struct built_feet *as, const struct pose *p, int side)
{
    const struct quat turned = both(turned_on_stage(b, mark, p, b->joints[joint_of(FOOT, side)]), back(as->turned[side]));
    const struct vec ahead = across(UPWARDS, turn_vec(turned, as->across[side]));
    return (float)(atan2(-ahead.x, ahead.z) * DEGREES);
}

static double turns_by(struct vec a, struct vec b, struct vec c) { return acos(limit(inner(unit_vec(minus(b, a)), unit_vec(minus(c, b))), -1, 1)) * DEGREES; }
static float hand_closed(const struct body *b, const struct pose *p, int side)
{
    double sum = 0;
    for (int k = 0; k < FINGERS; k++) {
        struct vec at[1 + FINGER_JOINTS] = { exactly(bone_place(&p->places[b->joints[joint_of(HAND, side)]])) };
        for (int j = 0; j < FINGER_JOINTS; j++) at[1 + j] = exactly(bone_place(&p->places[b->fingers[side][k][j]]));
        sum += turns_by(at[0], at[1], at[2]) + turns_by(at[1], at[2], at[3]);
    }
    return (float)(sum / FINGERS);
}

static struct vector palm_of(const struct body *b, const struct pose *p, int side)
{
    const struct vec wrist = exactly(bone_place(&p->places[b->joints[joint_of(HAND, side)]]));
    const struct vec index = exactly(bone_place(&p->places[b->fingers[side][0][0]])), little = exactly(bone_place(&p->places[b->fingers[side][FINGERS - 1][0]]));
    const struct vec out = palm_out(wrist, index, little, side);
    return (struct vector){ (float)out.x, (float)out.y, (float)out.z };
}

static void measure_frame(const struct body *b, struct spot mark, const struct built_face *as, const struct built_feet *feet, const struct skin skins[KINDS], int f, struct at_work *w, struct measured *m)
{
    pose_take(&b->character, &b->dance.clip, f / (double)b->dance.clip.rate, &w->pose);
    pose_place(&b->character, mark, &w->pose);
    for (int joint = 0; joint < JOINTS; joint++) m->joints[joint][f] = bone_place(&w->pose.places[b->joints[joint]]);
    measure_face(b, mark, as, &w->pose, f, m);
    for (int kind = 0; kind < KINDS; kind++) skin_place(&skins[kind], w->pose.places, w->moved[kind], w->at[kind]);
    struct vector hips = m->joints[PELVIS][f];
    clothes_take(&w->clothes, w->at[CLOTHES], skins[CLOTHES].count, hips);
    for (int side = 0; side < SIDES; side++) {
        const uint32_t foot = b->joints[joint_of(FOOT, side)];
        m->bends[side][f] = (float)degrees_apart(turn_exactly(w->pose.placed[foot].turn), turn_exactly(b->character.bones[foot].built.turn));
        m->points[side][f] = foot_points(b, mark, feet, &w->pose, side);
        if (m->closed[side]) m->closed[side][f] = hand_closed(b, &w->pose, side);
        if (m->palms[side]) m->palms[side][f] = palm_of(b, &w->pose, side);
        if (m->soles[side]) m->soles[side][f] = lowest_of(&skins[SHOES], w->at[SHOES], side);
        if (m->arms[side]) m->arms[side][f] = (float)clothes_arm_depth(&w->clothes, &skins[ARMS], w->at[ARMS], hips, side, w->deep);
    }
}

static void take_over(const struct measured *from, int f, struct measured *m)
{
    for (int joint = 0; joint < JOINTS; joint++) m->joints[joint][f] = from->joints[joint][f];
    m->face_left[f] = from->face_left[f];
    m->face_up[f] = from->face_up[f];
    if (m->eyes_aside) m->eyes_aside[f] = from->eyes_aside[f];
    for (int side = 0; side < SIDES; side++) {
        m->bends[side][f] = from->bends[side][f];
        m->points[side][f] = from->points[side][f];
        if (m->closed[side]) m->closed[side][f] = from->closed[side][f];
        if (m->palms[side]) m->palms[side][f] = from->palms[side][f];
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
    const struct built_face as = face_as_built(b, &w.pose, m->built);
    const struct built_feet feet = feet_as_built(b, &w.pose, m->built);
    work_end(&w);
    m->face_left = room_for(m->frames, sizeof *m->face_left);
    m->face_up = room_for(m->frames, sizeof *m->face_up);
    if (b->has_eyes) m->eyes_aside = room_for(m->frames, sizeof *m->eyes_aside);
    for (int side = 0; side < SIDES; side++) {
        m->bends[side] = room_for(m->frames, sizeof *m->bends[side]);
        m->points[side] = room_for(m->frames, sizeof *m->points[side]);
        if (b->has_fingers[side]) {
            m->closed[side] = room_for(m->frames, sizeof *m->closed[side]);
            m->palms[side] = room_for(m->frames, sizeof *m->palms[side]);
        }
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
        for (f = 0; f < m->frames; f++) if (alike && alike[f]) take_over(like->measured, f, m); else measure_frame(b, mark, &as, &feet, skins, f, &mine, m);
        work_end(&mine);
    }
    free(alike);
    for (int side = 0; side < SIDES; side++) stands_take(m, side);
    for (int kind = 0; kind < KINDS; kind++) skin_free(&skins[kind]);
}

void measured_free(struct measured *m)
{
    for (int joint = 0; joint < JOINTS; joint++) free(m->joints[joint]);
    for (int side = 0; side < SIDES; side++) { free(m->bends[side]); free(m->points[side]); free(m->closed[side]); free(m->palms[side]); free(m->soles[side]); free(m->arms[side]); }
    free(m->face_left);
    free(m->face_up);
    free(m->eyes_aside);
    *m = (struct measured){ 0 };
}
