/* feet.c: plants the feet that stand, and bends the legs for it.
 * In:     her pose, and which feet are planted in it
 * Out:    her legs bent so that the foot stays
 * Test:   tests/5_play/test_feet.c */
#include "feet.h"

static const float PLANTED_FROM = 0.9f, PLANTED_UNTIL = 0.5f;    /* how much of what she does has it stand: while clips go over into each other a foot has
                                                                    nearly landed before it is planted, and lifts once it is in the air more than it stands */
static const float NEAR_FLOOR = 0.05f;      /* m; the ball of a foot that stands is at most so high in the game's clips */
static const float DOWN = 0.015f;           /* m; a ball this low touches the floor: standing, it is up to a centimetre high */
static const float COMES_BACK = 0.15f;      /* s; in each such time a lifted foot comes two thirds of the way back to where the clips have it */
static const float ROUNDED = 1e-6f;         /* m; what computing leaves out is less */
static const float IS_BACK = 1e-4f;         /* m; nearer than anybody sees */
static const float LIFTS = 0.25f, HIGHEST = 0.08f;    /* it comes back in the air: a quarter as high as it is aside, but not higher than this, m. Some of the
                                                         game's clips carry a foot along half a centimetre above the floor */
static const float FOOT_RISES = 1;          /* m/s, that it rises and falls by for this */
static const float REACH = 0.9999f;         /* of a leg's length; at 1 the knee has no way to bend that could be told */
static const float SINKS = 0.12f;           /* m, that her hips may go down so that a leg reaches its foot; more would be a squat */
static const float HIPS_RISE = 0.5f;        /* m/s, once the leg need not reach so far any more: faster, they leap */
static const float STRAIGHT = 1e-4f;        /* sine; a knee bent by less has no plane of its own */

enum leg { THIGH, CALF, FOOT, BALL, BONES_OF_LEG };

static const int32_t *leg_of(const struct character *her, int foot) { return her->rest.steps->bones + foot * BONES_OF_LEG; }

struct vector feet_ball(const struct character *her, const struct pose *pose, int foot) { return bone_place(&pose->places[leg_of(her, foot)[BALL]]); }

static float towards(float from, float to, float most) { return from + fminf(fmaxf(to - from, -most), most); }

static void come_back(struct foot *f, struct vector ball, float seconds)
{
    float left = fmaxf(0, 1 - seconds / COMES_BACK), aside = left * hypotf(f->aside_x, f->aside_z);
    if (aside < IS_BACK) left = aside = 0;
    f->aside_x *= left; f->aside_z *= left;
    f->at.x = ball.x + f->aside_x; f->at.z = ball.z + f->aside_z;
    f->lifts = towards(f->lifts, fminf(LIFTS * aside, HIGHEST), FOOT_RISES * seconds);
}

static void plant(struct foot *f, struct vector ball, float seconds)
{
    if (!f->planted) { f->at.x = ball.x + f->aside_x; f->at.z = ball.z + f->aside_z; }
    f->planted = true;
    f->aside_x = f->at.x - ball.x; f->aside_z = f->at.z - ball.z;
    f->lifts = towards(f->lifts, 0, FOOT_RISES * seconds);
}

static struct vector is_moved_by(const struct foot *f, const int32_t *leg, const struct pose *pose) { return way_between(bone_place(&pose->places[leg[BALL]]), f->at); }
static bool is_moved(const struct foot *f, const int32_t *leg, const struct pose *pose) { return vector_length(is_moved_by(f, leg, pose)) > ROUNDED; }

static struct vector ankle_goes_to(const struct foot *f, const int32_t *leg, const struct pose *pose)
{
    struct vector ankle = bone_place(&pose->places[leg[FOOT]]), by = is_moved_by(f, leg, pose);
    return (struct vector){ ankle.x + by.x, ankle.y + by.y, ankle.z + by.z };
}

/* A leg that is straight already does not reach a foot that is planted away from where the clips have it. As anybody would, she goes down for it a little. */
static float has_to_sink(const struct foot *f, const int32_t *leg, const struct pose *pose)
{
    if (!is_moved(f, leg, pose)) return 0;
    struct vector to = ankle_goes_to(f, leg, pose), hip = bone_place(&pose->places[leg[THIGH]]), at_knee = bone_place(&pose->places[leg[CALF]]), ankle = bone_place(&pose->places[leg[FOOT]]);
    float length = REACH * (vector_length(way_between(hip, at_knee)) + vector_length(way_between(at_knee, ankle)));
    float x = to.x - hip.x, z = to.z - hip.z;
    return fminf(fmaxf(hip.y - to.y - sqrtf(fmaxf(length * length - x * x - z * z, 0)), 0), SINKS);
}

void feet_pass(struct foot feet[FEET], const struct character *her, const struct pose *pose, const struct footing *footing, float seconds)
{
    for (int i = 0; i < FEET; i++) {
        struct foot *f = &feet[i];
        struct vector ball = feet_ball(her, pose, i);
        float high = footing->high[i];
        if ((footing->stands[i] >= (f->planted ? PLANTED_UNTIL : PLANTED_FROM) && high < NEAR_FLOOR) || (footing->lands[i] && high < DOWN)) plant(f, ball, seconds);
        else { f->planted = false; come_back(f, ball, seconds); }
        f->at.y = high + f->lifts;
        f->sinks = fmaxf(has_to_sink(f, leg_of(her, i), pose), f->sinks - HIPS_RISE * seconds);
    }
}

void feet_between(const struct foot before[FEET], const struct foot after[FEET], float share, struct foot between[FEET])
{
    for (int i = 0; i < FEET; i++) {
        between[i] = after[i];
        between[i].planted = before[i].planted && after[i].planted;
        between[i].at = mix_vectors(before[i].at, after[i].at, share);
        between[i].sinks = mix(before[i].sinks, after[i].sinks, share);
    }
}

static float knee(float thigh, float calf, float away)    /* how far it is bent when the ankle is so far away from the hip; 0 is straight */
{
    return acosf(fminf(fmaxf((away * away - thigh * thigh - calf * calf) / (2 * thigh * calf), -1), 1));
}

/* Brings the ankle to a place, as near as the leg reaches. The knee stays in the plane it is in, and the foot keeps its own turn. */
static void bend(const int32_t *leg, struct vector to, const struct character *her, struct spot spot, struct pose *pose)
{
    struct vector hip = bone_place(&pose->places[leg[THIGH]]), at_knee = bone_place(&pose->places[leg[CALF]]), ankle = bone_place(&pose->places[leg[FOOT]]);
    struct vector thigh = way_between(hip, at_knee), calf = way_between(at_knee, ankle);
    float thigh_is = vector_length(thigh), calf_is = vector_length(calf);
    if (!(thigh_is > 0) || !(calf_is > 0)) return;
    struct vector axis = cross(thigh, calf);
    if (vector_length(axis) < STRAIGHT * thigh_is * calf_is) axis = (struct vector){ cosf(spot.turn), 0, -sinf(spot.turn) };    /* her side: forwards, as knees bend */
    float away = fminf(vector_length(way_between(hip, to)), REACH * (thigh_is + calf_is));
    struct turn bends = turn_about(unit_vector(axis), knee(thigh_is, calf_is, away) - knee(thigh_is, calf_is, vector_length(way_between(hip, ankle))));
    struct vector bent = turned(bends, calf);
    struct turn aims = turn_between((struct vector){ thigh.x + bent.x, thigh.y + bent.y, thigh.z + bent.z }, way_between(hip, to));

    struct turn above = pose_turned_on_stage(her, spot, pose, her->bones[leg[THIGH]].parent), foot = pose_turned_on_stage(her, spot, pose, leg[FOOT]);
    struct turn new_thigh = combine_turns(aims, pose_turned_on_stage(her, spot, pose, leg[THIGH]));
    struct turn new_calf = combine_turns(aims, combine_turns(bends, pose_turned_on_stage(her, spot, pose, leg[CALF])));
    pose->placed[leg[THIGH]].turn = combine_turns(turn_back(above), new_thigh);
    pose->placed[leg[CALF]].turn = combine_turns(turn_back(new_thigh), new_calf);
    pose->placed[leg[FOOT]].turn = combine_turns(turn_back(new_calf), foot);
}

void feet_bend_legs(const struct foot feet[FEET], const struct character *her, struct spot spot, struct pose *pose)
{
    struct vector ankles[FEET];
    bool bends[FEET];
    float sinks = fmaxf(feet[LEFT].sinks, feet[RIGHT].sinks);
    for (int i = 0; i < FEET; i++) {
        ankles[i] = ankle_goes_to(&feet[i], leg_of(her, i), pose);
        bends[i] = is_moved(&feet[i], leg_of(her, i), pose) || sinks > 0;
    }
    if (!bends[LEFT] && !bends[RIGHT]) return;
    pose->placed[pose_hips(her)].position.y -= sinks;
    pose_place(her, spot, pose);
    for (int i = 0; i < FEET; i++) if (bends[i]) bend(leg_of(her, i), ankles[i], her, spot, pose);
    pose_place(her, spot, pose);
}
