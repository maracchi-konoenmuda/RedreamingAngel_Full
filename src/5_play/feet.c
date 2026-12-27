/* feet.c: holds the feet that stand, and bends the legs for it.
 * In:     her pose, and how much of each foot stands in it
 * Out:    her legs bent so that the foot stays
 * Test:   tests/5_play/test_feet.c */
#include "feet.h"

static const float HELD_FROM = 0.9f, HELD_UNTIL = 0.5f;    /* how much of what she does has it stand: while clips go over into each other a foot has nearly
                                                              landed before it is held, and is let go once it lifts more than it stands */
static const float NEAR_FLOOR = 0.05f;                     /* m; the ball of a foot that stands is at most so high in the game's clips */
static const float DOWN = 0.015f;                          /* m; a ball this low touches the floor: standing, it is up to a centimetre high */
static const float COMES_BACK = 0.15f;                     /* s, in which a foot that is let go is where the clips have it again; less than it is in the air */
static const float REACH = 0.9999f;                        /* of a leg's length; at 1 the knee has no way to bend that could be told */
static const float SINKS = 0.12f;                          /* m, that her hips may go down so that a leg reaches its foot; more would be a squat */
static const float STRAIGHT = 1e-4f;                       /* sine; a knee bent by less has no plane of its own */

enum leg { THIGH, CALF, FOOT, BALL, BONES_OF_LEG };

static const int32_t *leg_of(const struct character *her, int foot) { return her->rest.steps->bones + foot * BONES_OF_LEG; }

static struct vector place_of(const struct pose *pose, int32_t bone)
{
    const struct matrix *m = &pose->places[bone];
    return (struct vector){ m->row[0][3], m->row[1][3], m->row[2][3] };
}

struct vector feet_ball(const struct character *her, const struct pose *pose, int foot) { return place_of(pose, leg_of(her, foot)[BALL]); }

void feet_pass(struct foot feet[FEET], const struct character *her, const struct pose *pose, const struct footing *footing, float seconds)
{
    for (int i = 0; i < FEET; i++) {
        struct foot *f = &feet[i];
        struct vector ball = feet_ball(her, pose, i);
        bool was_held = f->held;
        f->held = (footing->stands[i] >= (was_held ? HELD_UNTIL : HELD_FROM) && ball.y < NEAR_FLOOR) || (footing->lands[i] && ball.y < DOWN);
        if (!f->held) {
            float left = fmaxf(0, 1 - seconds / COMES_BACK);
            f->aside_x *= left; f->aside_z *= left;
            continue;
        }
        if (!was_held) { f->x = ball.x + f->aside_x; f->z = ball.z + f->aside_z; }
        f->aside_x = f->x - ball.x; f->aside_z = f->z - ball.z;
    }
}

static struct vector minus(struct vector a, struct vector b) { return (struct vector){ a.x - b.x, a.y - b.y, a.z - b.z }; }
static float dot(struct vector a, struct vector b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static float long_is(struct vector v) { return sqrtf(dot(v, v)); }

static struct turn turn_round(struct vector axis, float angle)    /* axis: 1 long */
{
    float s = sinf(angle / 2);
    return (struct turn){ axis.x * s, axis.y * s, axis.z * s, cosf(angle / 2) };
}
static struct vector turned(struct turn t, struct vector v)
{
    struct placement p = { { 0, 0, 0 }, t, { 1, 1, 1 } };
    struct matrix m = matrix_of(&p);
    return (struct vector){ m.row[0][0] * v.x + m.row[0][1] * v.y + m.row[0][2] * v.z, m.row[1][0] * v.x + m.row[1][1] * v.y + m.row[1][2] * v.z,
                            m.row[2][0] * v.x + m.row[2][1] * v.y + m.row[2][2] * v.z };
}
/* The least turn that takes one way into another; neither is opposite to the other, as a leg never is to itself. */
static struct turn turn_between(struct vector from, struct vector to)
{
    struct vector c = cross(from, to);
    float w = long_is(from) * long_is(to) + dot(from, to), length = sqrtf(dot(c, c) + w * w);
    return length > 0 ? (struct turn){ c.x / length, c.y / length, c.z / length, w / length } : (struct turn){ .w = 1 };
}

static struct turn turn_on_stage(const struct character *her, struct spot spot, const struct pose *pose, int32_t bone)
{
    struct turn t = pose->placed[bone].turn;
    while ((bone = her->bones[bone].parent) >= 0) t = combine_turns(pose->placed[bone].turn, t);
    return combine_turns(turn_round_up(spot.turn), t);
}

static float knee(float thigh, float calf, float away)    /* how far it is bent when the foot is so far away from the hip; 0 is straight */
{
    return acosf(fminf(fmaxf((away * away - thigh * thigh - calf * calf) / (2 * thigh * calf), -1), 1));
}

/* high: of the ankle, from before she went down. The knee stays in the plane it is in, and the foot keeps its own turn. */
static void bend(const struct foot *f, const int32_t *leg, float high, const struct character *her, struct spot spot, struct pose *pose)
{
    struct vector hip = place_of(pose, leg[THIGH]), at_knee = place_of(pose, leg[CALF]), ankle = place_of(pose, leg[FOOT]);
    struct vector to = { ankle.x + f->aside_x, high, ankle.z + f->aside_z };
    struct vector thigh = minus(at_knee, hip), calf = minus(ankle, at_knee);
    float thigh_is = long_is(thigh), calf_is = long_is(calf);
    if (!(thigh_is > 0) || !(calf_is > 0)) return;
    struct vector axis = cross(thigh, calf);
    if (long_is(axis) < STRAIGHT * thigh_is * calf_is) axis = (struct vector){ cosf(spot.turn), 0, -sinf(spot.turn) };    /* her side: forwards, as knees bend */
    axis = unit_vector(axis);
    float away = fminf(long_is(minus(to, hip)), REACH * (thigh_is + calf_is));
    struct turn bends = turn_round(axis, knee(thigh_is, calf_is, away) - knee(thigh_is, calf_is, long_is(minus(ankle, hip))));
    struct vector bent = turned(bends, calf), now = { thigh.x + bent.x, thigh.y + bent.y, thigh.z + bent.z };
    struct turn swings = turn_between(now, minus(to, hip));

    struct turn above = turn_on_stage(her, spot, pose, her->bones[leg[THIGH]].parent), foot = turn_on_stage(her, spot, pose, leg[FOOT]);
    struct turn new_thigh = combine_turns(swings, turn_on_stage(her, spot, pose, leg[THIGH]));
    struct turn new_calf = combine_turns(swings, combine_turns(bends, turn_on_stage(her, spot, pose, leg[CALF])));
    pose->placed[leg[THIGH]].turn = combine_turns(turn_back(above), new_thigh);
    pose->placed[leg[CALF]].turn = combine_turns(turn_back(new_thigh), new_calf);
    pose->placed[leg[FOOT]].turn = combine_turns(turn_back(new_calf), foot);
}

/* A leg that is straight already does not reach a foot that is held away from where the clips have it. As anybody would, she goes down for it a little. */
static float has_to_sink(const struct foot *f, const int32_t *leg, const struct pose *pose)
{
    struct vector hip = place_of(pose, leg[THIGH]), knee_at = place_of(pose, leg[CALF]), ankle = place_of(pose, leg[FOOT]);
    float length = REACH * (long_is(minus(knee_at, hip)) + long_is(minus(ankle, knee_at)));
    float x = ankle.x + f->aside_x - hip.x, z = ankle.z + f->aside_z - hip.z, high = length * length - x * x - z * z;
    return fminf(fmaxf(hip.y - ankle.y - sqrtf(fmaxf(high, 0)), 0), SINKS);
}

void feet_bend_legs(const struct foot feet[FEET], const struct character *her, struct spot spot, struct pose *pose)
{
    bool aside[FEET];
    float sinks = 0;
    for (int i = 0; i < FEET; i++) {
        aside[i] = feet[i].aside_x != 0 || feet[i].aside_z != 0;
        if (aside[i]) sinks = fmaxf(sinks, has_to_sink(&feet[i], leg_of(her, i), pose));
    }
    if (!aside[LEFT] && !aside[RIGHT]) return;
    float ankle[FEET];
    for (int i = 0; i < FEET; i++) ankle[i] = place_of(pose, leg_of(her, i)[FOOT]).y;
    pose->placed[pose_hips(her)].position.y -= sinks;
    pose_place(her, spot, pose);
    for (int i = 0; i < FEET; i++) if (aside[i] || sinks > 0) bend(&feet[i], leg_of(her, i), ankle[i], her, spot, pose);
    pose_place(her, spot, pose);
}
