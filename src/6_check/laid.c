/* laid.c: lays a dancer of the rehearsal video, as she was read, on the studio's floor, and keeps beside it what the picture itself shows.
 * In:     what the AI models saw of her, the studio's camera, and when her feet stand
 * Out:    picture by picture: her joints in the studio, where the picture has them, whether it shows them, and where her shoes stand by the picture alone
 * Test:   tests/6_check/test_place.c */
#include "laid.h"
#include "even.h"
#include "memory.h"
#include "read_figure.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What the joints are called in a reading; Left or Right stands before those from THIGH on. The others are not asked for. */
static const char *const CALLED[OF_ONE_SIDE] = { [NECK] = "Neck1", [HEAD] = "Head", [THIGH] = "Leg", [CALF] = "Shin", [FOOT] = "Foot", [TOE] = "ToeBase",
                                                 [UPPER_ARM] = "Arm", [FOREARM] = "ForeArm", [HAND] = "Hand" };
static const char *const SIDE_CALLED[SIDES] = { "Left", "Right" };
static const char *const TIPS[SIDES] = { "LeftToeEnd", "RightToeEnd" };

/* Tried on the Intro, by joints that are plain to see and others that are behind somebody: */
static const double SURE = 0.35;           /* of how sure the AI model is of a point, about 0 to 1; what is hidden stays below */
static const double SAME_PLACE = 35;       /* pixels; if the point in the picture and the reading in space are further from each other, one of them is a guess */

static int index_of(const struct seen *s, int joint)
{
    char name[NAME_ROOM];
    int side = joint >= OF_ONE_SIDE, of_one = joint < OF_ONE_SIDE ? joint : joint - (OF_ONE_SIDE - THIGH);
    if (!CALLED[of_one]) return -1;
    sprintf_s(name, sizeof name, "%s%s", of_one >= THIGH ? SIDE_CALLED[side] : "", CALLED[of_one]);
    return seen_joint(s, name);
}
static bool is_asked_for(int joint) { return CALLED[joint < OF_ONE_SIDE ? joint : joint - (OF_ONE_SIDE - THIGH)] != NULL; }

static struct vec *take_joint(const struct seen *s, const struct studio *studio, int joint)
{
    struct vec *raw = room_for(s->pictures, sizeof *raw), *even = room_for(s->pictures, sizeof *even);
    for (int p = 0; p < s->pictures; p++) raw[p] = view_from_camera(studio, s->one.places[(size_t)p * s->joints + joint]);
    even_columns(&raw->x, s->pictures, 3, JOINTS_EVENED, false, &even->x);
    free(raw);
    return even;
}

/* Eyes lie close together, so the line between them shakes more than a joint does. */
static double *take_faces(const struct seen *s, const struct studio *studio)
{
    const int eyes[SIDES] = { seen_joint(s, "LeftEye"), seen_joint(s, "RightEye") };
    if (eyes[LEFT] < 0 || eyes[RIGHT] < 0) return NULL;
    struct vec *at[SIDES] = { take_joint(s, studio, eyes[LEFT]), take_joint(s, studio, eyes[RIGHT]) };
    double *faces = room_for(s->pictures, sizeof *faces);
    for (int p = 0; p < s->pictures; p++) faces[p] = view_faces(at[LEFT][p], at[RIGHT][p]);
    for (int side = 0; side < SIDES; side++) free(at[side]);
    return faces;
}

struct vec palm_out(struct vec wrist, struct vec index, struct vec little, int side)
{
    const struct vec out = unit_vec(across(minus(index, wrist), minus(little, wrist)));
    return side == LEFT ? out : times(out, -1);
}
static struct vec *take_palms(const struct seen *s, const struct studio *studio, int side)
{
    static const char *const ROOTS[SIDES][3] = { { "LeftHand", "LeftHandIndex1", "LeftHandPinky1" }, { "RightHand", "RightHandIndex1", "RightHandPinky1" } };
    struct vec *at[3] = { NULL };
    for (int k = 0; k < 3; k++) if (seen_joint(s, ROOTS[side][k]) < 0) return NULL;
    for (int k = 0; k < 3; k++) at[k] = take_joint(s, studio, seen_joint(s, ROOTS[side][k]));
    for (int p = 0; p < s->pictures; p++) at[0][p] = palm_out(at[0][p], at[1][p], at[2][p], side);
    free(at[1]);
    free(at[2]);
    return at[0];
}

/* All her joints are moved, and the tips of her toes too, which are not kept. */
static void lay_on_floor(struct vec *const joints[JOINTS], struct vec *const tips[SIDES], int pictures, double camera_high)
{
    struct vec *all[JOINTS + SIDES], *feet[SIDES][FEET_JOINTS];
    int count = 0;
    for (int j = 0; j < JOINTS; j++) if (joints[j]) all[count++] = joints[j];
    for (int side = 0; side < SIDES; side++) {
        all[count++] = tips[side];
        feet[side][0] = joints[joint_of(FOOT, side)];
        feet[side][1] = joints[joint_of(TOE, side)];
        feet[side][2] = tips[side];
    }
    read_onto_floor(all, count, feet, pictures, camera_high);
}

/* ---- What the picture shows ---- */

static void take_points(const struct seen *s, const struct studio *studio, int joint, double (*points)[2], bool *shown)
{
    for (int p = 0; p < s->pictures; p++) {
        double those[3][WAYS_SEEN], in_space[2] = { 0 }, seen[3];
        size_t at = (size_t)p * s->joints + joint;
        int count = 0;
        for (int way = 0; way < WAYS_SEEN; way++) {
            if (!s->ways[way].points) continue;
            for (int k = 0; k < 3; k++) those[k][count] = s->ways[way].points[at][k];
            count++;
        }
        for (int k = 0; k < 3; k++) seen[k] = middle_of(those[k], count);
        bool before = view_in_picture(studio, view_from_camera(studio, s->one.places[at]), in_space);
        shown[p] = before && seen[2] > SURE && hypot(seen[0] - in_space[0], seen[1] - in_space[1]) < SAME_PLACE;
        for (int k = 0; k < 2; k++) points[p][k] = shown[p] ? seen[k] : in_space[k];
    }
}

/* Where the ball of a foot is by the picture alone, and how much further away that is than the reading has it. */
static void take_shoe(struct laid *l, int side, const struct vec *tips, const double *floor_x, const double *floor_z, const bool *stands)
{
    int n = l->pictures, count = 0, ball = joint_of(TOE, side);
    double *at = room_for(n, sizeof *at), *further = room_for(n, sizeof *further);
    l->shoe_x[side] = room_for(n, sizeof *l->shoe_x[side]);
    l->shoe_z[side] = room_for(n, sizeof *l->shoe_z[side]);
    l->further[side] = room_for(n, sizeof *l->further[side]);
    for (int p = 0; p < n; p++) {
        struct vec back_from_middle = times(minus(l->joints[ball][p], tips[p]), 0.5);    /* the picture tells where the middle of the toes is */
        l->shoe_x[side][p] = floor_x[p] + back_from_middle.x;
        l->shoe_z[side][p] = floor_z[p] + back_from_middle.z;
        if (!stands[p] || !l->shown[ball][p]) continue;
        at[count] = p;
        further[count++] = l->shoe_z[side][p] - l->joints[ball][p].z;
    }
    for (int p = 0; p < n && count; p++) l->further[side][p] = between(p, at, further, count);
    free(at);
    free(further);
}

/* ---- How long her limbs are ---- */

static double long_between(const struct laid *l, int a, int a_too, int b, int b_too)    /* from the middle of two joints to that of two others; of all pictures the middle one */
{
    double *row = room_for(l->pictures, sizeof *row);
    for (int p = 0; p < l->pictures; p++) row[p] = long_is(minus(mix_vecs(l->joints[a][p], l->joints[a_too][p], 0.5), mix_vecs(l->joints[b][p], l->joints[b_too][p], 0.5)));
    double middle = middle_of(row, l->pictures);
    free(row);
    return middle;
}
static double limb(const struct laid *l, int from, int to)    /* of both sides the mean */
{
    double sum = 0;
    for (int side = 0; side < SIDES; side++) sum += long_between(l, joint_of(from, side), joint_of(from, side), joint_of(to, side), joint_of(to, side));
    return sum / SIDES;
}
static struct lengths lengths_of(const struct laid *l)
{
    int hip = joint_of(THIGH, LEFT), other_hip = joint_of(THIGH, RIGHT), arm = joint_of(UPPER_ARM, LEFT), other_arm = joint_of(UPPER_ARM, RIGHT);
    return (struct lengths){ .shin = limb(l, CALF, FOOT), .thigh = limb(l, THIGH, CALF), .hips = long_between(l, hip, hip, other_hip, other_hip), .back = long_between(l, hip, other_hip, NECK, NECK),
                             .neck = long_between(l, NECK, NECK, HEAD, HEAD), .shoulder = long_between(l, arm, other_arm, NECK, NECK), .shoulders = long_between(l, arm, arm, other_arm, other_arm),
                             .upper_arm = limb(l, UPPER_ARM, FOREARM), .forearm = limb(l, FOREARM, HAND), .foot = limb(l, FOOT, TOE) };
}

void laid_take(const struct seen *s, const struct studio *studio, const struct camera_moves *moves, double *const floor_x[SIDES], double *const floor_z[SIDES], bool *const stands[SIDES], struct laid *l)
{
    *l = (struct laid){ .pictures = s->pictures, .studio = *studio };
    for (int j = 0; j < JOINTS; j++) if (is_asked_for(j) && index_of(s, j) < 0) {
        refuse(l->why, "as the reading has not all joints that are needed for it");
        return;
    }
    l->views = room_for(s->pictures, sizeof *l->views);
    for (int p = 0; p < s->pictures; p++) l->views[p] = camera_view(moves, studio, s->begins * FRAMES_A_SECOND + p);
    l->faces = take_faces(s, studio);
    for (int side = 0; side < SIDES; side++) l->palms[side] = take_palms(s, studio, side);
    struct vec *tips[SIDES];
    for (int side = 0; side < SIDES; side++) tips[side] = take_joint(s, studio, seen_joint(s, TIPS[side]));
    for (int j = 0; j < JOINTS; j++) {
        if (!is_asked_for(j)) continue;
        l->joints[j] = take_joint(s, studio, index_of(s, j));
        l->points[j] = room_for(s->pictures, sizeof *l->points[j]);
        l->shown[j] = room_for(s->pictures, sizeof *l->shown[j]);
        take_points(s, studio, index_of(s, j), l->points[j], l->shown[j]);
    }
    lay_on_floor(l->joints, tips, s->pictures, studio->height);
    for (int side = 0; side < SIDES; side++) take_shoe(l, side, tips[side], floor_x[side], floor_z[side], stands[side]);
    l->lengths = lengths_of(l);
    l->is_there = true;
    for (int side = 0; side < SIDES; side++) free(tips[side]);
}

void laid_free(struct laid *l)
{
    for (int j = 0; j < JOINTS; j++) { free(l->joints[j]); free(l->points[j]); free(l->shown[j]); }
    for (int side = 0; side < SIDES; side++) { free(l->shoe_x[side]); free(l->shoe_z[side]); free(l->further[side]); free(l->palms[side]); }
    free(l->views);
    free(l->faces);
    *l = (struct laid){ 0 };
}
