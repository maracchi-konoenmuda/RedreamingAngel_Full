/* measure.c: goes over a dance once and measures all that the checks ask of one dancer, frame by frame, on all cores.
 * In:     a dancer in one outfit with her dance, and her mark
 * Out:    where her joints and soles are in each frame, and how deep her arms are in her clothes
 * Test:   tests/6_check/test_check.c */
#include "measure.h"
#include "clothes.h"
#include "even.h"
#include "memory.h"
#include "pose.h"
#include "skin.h"
#include <float.h>
#include <stdlib.h>
#include <string.h>

static const double SAME_POINT = 0.001;    /* m; where a seam cuts the skin its points are there twice */
static const double SAME_ON_SOLE = 0.0001; /* m; of a sole each millimetre counts */
static const float SOLE_THICK = 0.045f;    /* m; what is so little over the lowest point of a shoe is its sole */
enum { AT_ONCE = 16 };                     /* frames that a core takes at a time; the cores are of two speeds */

static const double OF_THE_ARM = 0.97;     /* so many of an arm's points are no deeper than what is told: a finger's tip in a fold is nothing */
enum { EACH_OF_ARMS = 5 };                 /* each fifth point of an arm; they are a few millimetres apart */

/* The game calls a foot's bones Bip001 L Foot, and what hangs on it Skn_L_Shoe_01 and the like. */
static bool holds_one(const char *bone, const char *const *those, int count)
{
    for (int i = 0; i < count; i++) if (strstr(bone, those[i])) return true;
    return false;
}
static bool moves_shoe(const char *bone)
{
    static const char *const THOSE[] = { "L Foot", "L Toe", "R Foot", "R Toe", "_L_Foot", "_L_Toe", "_L_Heel", "_L_Shoe", "_R_Foot", "_R_Toe", "_R_Heel", "_R_Shoe" };
    return holds_one(bone, THOSE, _countof(THOSE));
}
static bool moves_arm(const char *bone)    /* from the elbow on */
{
    static const char *const THOSE[] = { "L Forearm", "L Hand", "L Finger", "R Forearm", "R Hand", "R Finger" }, *const HANGS_ON_IT[] = { "_ForeArm", "_Forearm" };
    return name_on_body(bone) ? holds_one(bone, THOSE, _countof(THOSE)) : holds_one(bone, HANGS_ON_IT, _countof(HANGS_ON_IT));
}
static bool moves_clothes(const char *bone)    /* and the body under them, from the waist to the middle of the thighs */
{
    static const char *const THOSE[] = { "Skirt", "Dress", "Pelvis", "Thigh_Twist" };
    const char *name = name_on_body(bone);
    return holds_one(bone, THOSE, _countof(THOSE)) || (name && !strcmp(name, "Spine"));
}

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

static bool is_of(const struct point *p, int side) { return p->left == (side == LEFT); }

static float lowest_of(const struct skin *shoes, const struct vector *at, int side)
{
    float lowest = FLT_MAX;
    for (int i = 0; i < shoes->count; i++) if (is_of(&shoes->points[i], side)) lowest = fminf(lowest, at[i].y);
    return lowest;
}

/* Of a shoe only its sole is left. */
static void leave_soles(struct skin *shoes, struct at_work *w)
{
    skin_place(shoes, w->pose.places, w->moved[SHOES], w->at[SHOES]);
    const float lowest[SIDES] = { lowest_of(shoes, w->at[SHOES], LEFT), lowest_of(shoes, w->at[SHOES], RIGHT) };
    int left = 0;
    for (int i = 0; i < shoes->count; i++) if (w->at[SHOES][i].y < lowest[is_of(&shoes->points[i], LEFT) ? LEFT : RIGHT] + SOLE_THICK) shoes->points[left++] = shoes->points[i];
    shoes->count = left;
}

static float arm_in_clothes(const struct skin *arms, const struct at_work *w, struct vector hips, int side)
{
    int count = 0;
    for (int i = 0; i < arms->count; i++) if (is_of(&arms->points[i], side)) w->deep[count++] = (float)clothes_depth(&w->clothes, w->at[ARMS][i], hips);
    return (float)share_below(w->deep, count, OF_THE_ARM);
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
        if (m->soles[side]) m->soles[side][f] = lowest_of(&skins[SHOES], w->at[SHOES], side);
        if (m->arms[side]) m->arms[side][f] = arm_in_clothes(&skins[ARMS], w, hips, side);
    }
}

static bool has_side(const struct skin *s, int side)
{
    for (int i = 0; i < s->count; i++) if (is_of(&s->points[i], side)) return true;
    return false;
}

void measure(const struct body *b, struct spot mark, struct measured *m)
{
    static const struct clip NOTHING_MOVES = { .rate = 1, .length = 1 };
    struct skin skins[KINDS];
    struct at_work w;
    *m = (struct measured){ .frames = (int)b->dance.clip.frames };
    skin_choose(&b->character, moves_shoe, SAME_ON_SOLE, 1, &skins[SHOES]);
    skin_choose(&b->character, moves_arm, SAME_POINT, EACH_OF_ARMS, &skins[ARMS]);
    skin_choose(&b->character, moves_clothes, SAME_POINT, 1, &skins[CLOTHES]);
    work_begin(&b->character, skins, &w);
    pose_take(&b->character, &NOTHING_MOVES, 0, &w.pose);
    pose_place(&b->character, (struct spot){ 0 }, &w.pose);
    leave_soles(&skins[SHOES], &w);
    for (int joint = 0; joint < JOINTS; joint++) {
        m->built[joint] = bone_place(&w.pose.places[b->joints[joint]]);
        m->joints[joint] = room_for(m->frames, sizeof *m->joints[joint]);
    }
    work_end(&w);
    for (int side = 0; side < SIDES; side++) {
        if (has_side(&skins[SHOES], side)) m->soles[side] = room_for(m->frames, sizeof *m->soles[side]);
        if (has_side(&skins[ARMS], side) && skins[CLOTHES].count) m->arms[side] = room_for(m->frames, sizeof *m->arms[side]);
    }

    int f;    /* OpenMP gives each core one of its own */
#pragma omp parallel
    {
        struct at_work mine;
        work_begin(&b->character, skins, &mine);
#pragma omp for schedule(dynamic, AT_ONCE)
        for (f = 0; f < m->frames; f++) measure_frame(b, mark, skins, f, &mine, m);
        work_end(&mine);
    }
    for (int kind = 0; kind < KINDS; kind++) skin_free(&skins[kind]);
}

void measured_free(struct measured *m)
{
    for (int joint = 0; joint < JOINTS; joint++) free(m->joints[joint]);
    for (int side = 0; side < SIDES; side++) { free(m->soles[side]); free(m->arms[side]); }
    *m = (struct measured){ 0 };
}
