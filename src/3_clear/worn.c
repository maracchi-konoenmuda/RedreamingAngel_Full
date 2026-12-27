/* worn.c: a dancer in one outfit, with her dance as it is changed meanwhile: how deep her arms are in clothes and body, by the check's own measure.
 * In:     her file and her dance, which are open; some frames of it
 * Out:    how deep each arm is; how her arms' bones lie in the room; how far out her clothes are round her hips
 * Test:   tests/3_clear/test_clear.c */
#include "worn.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { AT_ONCE = 8 };                        /* frames that a core takes at a time; the cores are of two speeds */

/* ---- Her bones ---- */

static int bone_of_body(const struct character *c, int side, const char *name)
{
    char whole[NAME_ROOM];
    if (side < 0) strcpy_s(whole, sizeof whole, name); else sprintf_s(whole, sizeof whole, "%c %s", side == LEFT ? 'L' : 'R', name);
    for (uint32_t i = 0; i < c->bone_count; i++) {
        const char *is = name_on_body(c->bones[i].name);
        if (is && !strcmp(is, whole)) return (int)i;
    }
    return -1;
}
static int bone_of_wrist(const struct character *c, int side, int which)    /* Skn_L_ForeArm_Twist02 with one and Skn_Abc_L_ForeArm_Twist02 with another */
{
    char ends_in[NAME_ROOM];
    sprintf_s(ends_in, sizeof ends_in, "_%c_ForeArm_Twist%02d", side == LEFT ? 'L' : 'R', which + 2);
    for (uint32_t i = 0; i < c->bone_count; i++) {
        size_t length = strlen(c->bones[i].name), end = strlen(ends_in);
        if (length > end && !strcmp(c->bones[i].name + length - end, ends_in)) return (int)i;
    }
    return -1;
}

static bool find_bones(struct worn *w, char *why)
{
    if ((w->pelvis = bone_of_body(w->her, -1, "Pelvis")) < 0) return refuse(why, "she has no bone \"Pelvis\".");
    for (int side = 0; side < SIDES; side++) {
        struct arm_bones *a = &w->arms[side];
        *a = (struct arm_bones){ .upper = bone_of_body(w->her, side, "UpperArm"), .fore = bone_of_body(w->her, side, "Forearm"), .hand = bone_of_body(w->her, side, "Hand"),
                                 .knuckle = bone_of_body(w->her, side, "Finger2") };
        for (int k = 0; k < PARTS_OF_WRIST; k++) a->wrist[k] = bone_of_wrist(w->her, side, k);
        if (a->upper < 0 || a->fore < 0 || a->hand < 0 || a->knuckle < 0) return refuse(why, "she has no whole %s arm.", side == LEFT ? "left" : "right");
        a->girdle = w->her->bones[a->upper].parent;
        if (w->her->bones[a->fore].parent != a->upper || w->her->bones[a->hand].parent != a->fore || w->her->bones[a->knuckle].parent != a->hand)
            return refuse(why, "the bones of her %s arm do not hang one on the other.", side == LEFT ? "left" : "right");
    }
    return true;
}

struct quat worn_round(const struct character *c, const struct pose *pose, int bone)
{
    struct quat q = NO_TURN;
    for (; bone >= 0; bone = c->bones[bone].parent) {
        struct turn t = pose->placed[bone].turn;
        q = both((struct quat){ t.x, t.y, t.z, t.w }, q);
    }
    return unit_quat(q);
}

/* ---- How deep ---- */

struct at_work { struct pose pose; struct matrix *moved; struct vector *at; float *deep; };
static struct at_work work_begin(const struct worn *w, const struct skin *skin)
{
    struct at_work k = { .moved = room_for(skin->joint_count, sizeof *k.moved), .at = room_for(skin->count, sizeof *k.at), .deep = room_for(skin->count, sizeof *k.deep) };
    if (!pose_create(w->her, &k.pose)) stop_for_memory();
    return k;
}
static void work_end(struct at_work *k)
{
    pose_free(&k->pose);
    free(k->moved);
    free(k->at);
    free(k->deep);
}
static void take_frame(const struct worn *w, const struct skin *skin, int f, struct at_work *k)
{
    const struct clip *clip = &w->tracks.dance->clip;
    pose_take(w->her, clip, (w->first + f) / (double)clip->rate, &k->pose);
    pose_place(w->her, w->mark, &k->pose);
    skin_place(skin, k->pose.places, k->moved, k->at);
}

int worn_points(const struct worn *w, int side)
{
    int count = 0;
    for (int i = 0; i < w->arm_skin.count; i++) count += point_is_of(&w->arm_skin.points[i], side);
    return count;
}

void worn_measure(struct worn *w, int side, int from, int count, struct vec *to)
{
    int f, points = worn_points(w, side);
#pragma omp parallel
    {
        struct at_work k = work_begin(w, &w->arm_skin);
#pragma omp for schedule(dynamic, AT_ONCE)
        for (f = from; f < from + count; f++) {
            take_frame(w, &w->arm_skin, f, &k);
            w->deep[side][f] = clothes_arm_depth(&w->clothes[f], &w->arm_skin, k.at, w->hips[f], side, k.deep);
            struct vec *at = to ? to + (size_t)(f - from) * points : NULL;
            for (int i = 0; at && i < w->arm_skin.count; i++)
                if (point_is_of(&w->arm_skin.points[i], side)) *at++ = (struct vec){ (double)k.at[i].x - w->hips[f].x, (double)k.at[i].y - w->hips[f].y, (double)k.at[i].z - w->hips[f].z };
        }
        work_end(&k);
    }
}

static void map_clothes(struct worn *w)
{
    int f;
#pragma omp parallel
    {
        struct at_work k = work_begin(w, &w->clothes_skin);
#pragma omp for schedule(dynamic, AT_ONCE)
        for (f = 0; f < w->count; f++) {
            take_frame(w, &w->clothes_skin, f, &k);
            w->hips[f] = bone_place(&k.pose.places[w->pelvis]);
            clothes_take(&w->clothes[f], k.at, w->clothes_skin.count, w->hips[f]);
        }
        work_end(&k);
    }
}

/* ---- Both ---- */

static bool is_of_hand(const struct skin *s, const struct character *c, const struct point *p)
{
    int most = 0;
    for (int k = 1; k < 4; k++) if (p->weights[k] > p->weights[most]) most = k;
    const char *bone = c->bones[s->joints[p->joints[most]].bone].name;
    return strstr(bone, "Hand") || strstr(bone, "Finger");
}

bool worn_begin(struct worn *w, const struct character *her, struct dance *dance, struct dance *borrows, struct spot mark, struct frames of, char why[REASON_ROOM])
{
    *w = (struct worn){ .her = her, .mark = mark, .first = of.first, .count = of.last - of.first + 1 };
    tracks_begin(&w->tracks, dance, borrows);
    if (!find_bones(w, why)) return false;
    clothes_choose(her, &w->arm_skin, &w->clothes_skin);
    if (!w->clothes_skin.count || !worn_points(w, LEFT) || !worn_points(w, RIGHT)) return refuse(why, "she has no clothes, or no skin on an arm.");
    w->of_hand = room_for(w->arm_skin.count, sizeof *w->of_hand);
    for (int i = 0; i < w->arm_skin.count; i++) w->of_hand[i] = is_of_hand(&w->arm_skin, her, &w->arm_skin.points[i]);
    w->clothes = room_for(w->count, sizeof *w->clothes);
    w->hips = room_for(w->count, sizeof *w->hips);
    map_clothes(w);
    for (int side = 0; side < SIDES; side++) {
        w->deep[side] = room_for(w->count, sizeof *w->deep[side]);
        worn_measure(w, side, 0, w->count, NULL);
    }
    return true;
}

void worn_end(struct worn *w)
{
    tracks_end(&w->tracks);
    skin_free(&w->arm_skin);
    skin_free(&w->clothes_skin);
    free(w->of_hand);
    free(w->clothes);
    free(w->hips);
    for (int side = 0; side < SIDES; side++) free(w->deep[side]);
    *w = (struct worn){ 0 };
}
