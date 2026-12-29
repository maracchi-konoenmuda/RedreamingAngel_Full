/* made_up_driving.h: the three made up once more, with legs, and with clips and states by which they are driven as the game's are.
 * In:     where to write them
 * Out:    the files of the three and of their Moonlit outfits, and the dances of both, in place of those of made_up_dance.h
 *
 * They walk 1.2 m a second, run 3.6 and sprint 5.4. In each clip a foot that stands keeps its spot, to the digit: whatever a foot slides, the viewer did.
 * But for one: stopping from a run, the second foot still goes on by 3 cm after the frame in which it lands, as in the game's clips.
 * What the real files have and is easily got wrong: a clip's travel is in her hips, and once more as a way; a loop has a key beyond its end; out of some
 * states a move leads in one single frame only; a clip begins in the middle, by the moment of the one before; both feet stand for a moment in each step of
 * a walk; a stop from running begins before the foot has landed that stands in it, and has it a centimetre in the floor; she may turn back while the foot she is to turn on is in the air; and in Moonlit bones and clips stand in another order.
 * As she sets out her left foot skims the floor at first, a quarter of a centimetre higher than when she stands.
 * In her dance she stands with one foot before the other: out of it they have a way to go, and halfway between there and a clip the thighs alone would have her feet in the floor.
 * Her body is red at her right and cyan at her left; the yellow box is before her, and tells which way she faces. */
#pragma once
#include "made_up_chest.h"
#include "made_up_swinging.h"
#include <math.h>

static const double WALKS = 1.2, RUNS = 3.6, SPRINTS = 5.4;                        /* m/s */
static const double HIPS_HIGH = 1, BONE_OF_LEG = 0.45, BALL_LOW = 0.095, BALL_AHEAD = 0.12, BESIDE = 0.1, LIFTED = 0.1, PRESSED = 0.01, SKIMS = 0.0025;    /* m; the ball, from the ankle: when she stands it is half a centimetre high */
static const double ASTRIDE = 20 * PI / 180;    /* radians, of each thigh in her dance: the left one forwards, the right one back */

enum gait_clip { STANDING, WALK_START, WALKING, WALK_END_L, WALK_END_R, RUN_START, RUNNING, RUN_END_L, RUN_END_R, SPRINTING, BACK, ON_SPOT_L, ON_SPOT_R, GAITS };
static const struct gait { const char *name; uint32_t kind, pace, frames; double turns; } GAIT[GAITS] = {    /* in the order of the states; turns: degrees */
    { "Idle", 0, 0, 240, 0 }, { "Walk_Start", 1, 0, 37, 0 }, { "Walk_Loop", 2, 0, 60, 0 }, { "Walk_End_L", 3, 0, 61, 0 }, { "Walk_End_R", 3, 0, 61, 0 },
    { "Run_Start", 1, 1, 33, 0 }, { "Run_Loop", 2, 1, 40, 0 }, { "Run_End_L", 3, 1, 61, 0 }, { "Run_End_R", 3, 1, 61, 0 }, { "Sprint", 2, 2, 30, 0 },
    { "TurnBack", 4, 1, 43, 180 }, { "TurnAround_L", 5, 0, 100, -90 }, { "TurnAround_R", 5, 0, 100, 90 },
};
static int goes_round(enum gait_clip c) { return GAIT[c].kind == 0 || GAIT[c].kind == 2; }

/* Where she is in a frame of a clip, from where it began; the feet are told by their balls. Angles in degrees. */
struct step_at { double x, z, turn; struct { double x, z, turn, up; int stands; } foot[2]; };

static double part(double f, double from, double to) { return f <= from ? 0 : f >= to ? 1 : (f - from) / (to - from); }
/* A foot goes from one place to another between two frames, and stands before and after. */
static void steps(struct step_at *s, int foot, double f, double from, double to, double z0, double z1)
{
    double p = part(f, from, to);
    s->foot[foot].z = z0 + (z1 - z0) * p;
    s->foot[foot].up = LIFTED * sin(PI * p);
    s->foot[foot].stands = p <= 0 || p >= 1;
}

/* A loop: each foot stands for so many frames, half a loop after the other, and is as far ahead when it lands as it is behind when it lifts. */
static void goes(struct step_at *s, double f, double frames, double speed, double stands)
{
    double a_frame = speed / 60, ahead = a_frame * min(stands, frames / 2) / 2;
    s->z = a_frame * f;
    for (int foot = 0; foot < 2; foot++) {
        double landed = foot * frames / 2, since = f - landed;    /* the left foot lands in frame 0 */
        if (since < 0) { landed -= frames; since += frames; }
        steps(s, foot, since, stands - 1, frames, a_frame * landed + ahead, a_frame * (landed + frames) + ahead);
        if (since < stands) s->foot[foot].stands = 1;
    }
}
static double lands_ahead(enum gait_clip loop) { return loop == WALKING ? WALKS / 60 * 15 : RUNS / 60 * 4; }

/* What leads into a loop goes on as that does for the frames in which it fades: from this frame on, as the loop from that frame on. */
static const struct { enum gait_clip loop; double from, as; } LEADS[GAITS] = { [WALK_START] = { WALKING, 30, 0 }, [RUN_START] = { RUNNING, 20, 0 }, [BACK] = { RUNNING, 30, 27 } };

static struct step_at step_at(enum gait_clip clip, double f);
static struct step_at as_the_loop(enum gait_clip clip, double f)
{
    struct step_at there = step_at(clip, LEADS[clip].from), began = step_at(LEADS[clip].loop, LEADS[clip].as);
    struct step_at s = step_at(LEADS[clip].loop, LEADS[clip].as + f - LEADS[clip].from);
    double way = there.turn == 180 ? -1 : 1;
    s.x = there.x; s.z = there.z + way * (s.z - began.z); s.turn = there.turn;
    for (int i = 0; i < 2; i++) { s.foot[i].x = there.x + way * s.foot[i].x; s.foot[i].z = there.z + way * (s.foot[i].z - began.z); s.foot[i].turn = there.turn; }
    return s;
}

static struct step_at step_at(enum gait_clip clip, double f)
{
    if (LEADS[clip].from && f > LEADS[clip].from) return as_the_loop(clip, f);
    struct step_at s = { .foot = { { .x = -BESIDE, .stands = 1 }, { .x = BESIDE, .stands = 1 } } };
    switch (clip) {
    case STANDING: break;
    case WALKING: goes(&s, f, 60, WALKS, 32); break;
    case RUNNING: goes(&s, f, 40, RUNS, 8); break;
    case SPRINTING: goes(&s, f, 30, SPRINTS, 5); break;
    case WALK_START: case RUN_START: {
        double last = LEADS[clip].from, half = clip == WALK_START ? 0.3 : 0.6;
        s.z = half * part(f, 0, last);
        steps(&s, 0, f, 0, last, 0, half + lands_ahead(LEADS[clip].loop));
        if (f > 0 && f < last / 2) s.foot[0].up = SKIMS;
        if (clip == RUN_START) {    /* it is still in the air as the loop begins */
            struct step_at then = step_at(RUNNING, 0);
            s.foot[1].z = (half + then.foot[1].z) * part(f, 8, last); s.foot[1].up = then.foot[1].up * part(f, 8, last); s.foot[1].stands = f <= 8;
        }
        break;
    }
    case WALK_END_L: case WALK_END_R: case RUN_END_L: case RUN_END_R: {    /* the foot of its name has just landed; the other comes beside it, and then it beside the other */
        int landed = clip == WALK_END_R || clip == RUN_END_R, walks = clip <= WALK_END_R;
        double ahead = lands_ahead(walks ? WALKING : RUNNING), end = walks ? ahead : 0.6;
        s.z = end * sin(PI / 2 * part(f, 0, 30));
        steps(&s, !landed, f, 0, 20, walks ? -ahead : -0.06, end);
        s.foot[!landed].stands = f >= (walks ? 20 : 19);    /* from running, it still moves in the frame in which it lands */
        steps(&s, landed, f, 25, 45, ahead, end);
        if (!walks) s.foot[landed].up -= PRESSED * (1 - part(f, 0, 15));
        break;
    }
    case BACK: {    /* on the right foot, that lands as it begins and lifts as it ends */
        double p = part(f, 0, 30);
        s.x = 2 * BESIDE * p; s.z = 0.2 * sin(PI * p); s.turn = 180 * p;
        s.foot[1].z = lands_ahead(RUNNING); s.foot[1].turn = 180 * p;
        s.foot[0].x += 4 * BESIDE * p; s.foot[0].z = -0.05; s.foot[0].turn = 180 * p; s.foot[0].up = LIFTED; s.foot[0].stands = 0;
        break;
    }
    default: {    /* a quarter turn on the spot: first the one foot, then the other */
        double to = GAIT[clip].turns, sign = to < 0 ? -1 : 1;
        int first = clip == ON_SPOT_L ? 0 : 1;
        s.turn = to * part(f, 0, 40);
        for (int k = 0; k < 2; k++) {
            int foot = k ? !first : first;
            double x = s.foot[foot].x, p = part(f, 20.0 * k, 20.0 * k + 20);
            s.foot[foot].x = x * (1 - p); s.foot[foot].z = -sign * x * p;
            s.foot[foot].turn = to * p; s.foot[foot].up = LIFTED * sin(PI * p); s.foot[foot].stands = p <= 0 || p >= 1;
        }
    }
    }
    return s;
}

/* Bones: 0 and 1 as in made_up_dance.h, then thigh, calf, foot and toes of the left leg and of the right. In Moonlit the right leg is the first, and a ribbon stands between. */
enum { LEGGED_BONES = 10, LEGGED_MOONLIT_BONES = 11, LEFT_LEG = 2, RIGHT_LEG = 6, MOONLIT_RIGHT = 2, MOONLIT_RIBBON = 6, MOONLIT_LEFT = 7, LAST_OF_LEG = 3 };
static const int32_t LEGS_SHARED[LEGGED_MOONLIT_BONES] = { 0, 1, 6, 7, 8, 9, -1, 2, 3, 4, 5 };
static uint32_t first_hanging(int moonlit) { return moonlit ? LEGGED_MOONLIT_BONES : LEGGED_BONES; }    /* behind all others, if anything swings on her */

static void put_leg(const char *side, int first)
{
    static const char *const NAMES[] = { "Thigh", "Calf", "Foot", "Toe0" };
    double offsets[4][3] = { { 0, 0, 0 }, { 0, -BONE_OF_LEG, 0 }, { 0, -BONE_OF_LEG, 0 }, { 0, -BALL_LOW, BALL_AHEAD } };
    offsets[0][0] = side[0] == 'L' ? -BESIDE : BESIDE;
    for (int i = 0; i < 4; i++) {
        char name[64];
        sprintf_s(name, sizeof name, "%s %s", side, NAMES[i]);
        put_words(name, 64);
        put_number(i ? first + i - 1 : 1);
        put_floats(10, (double[]){ offsets[i][0], offsets[i][1], offsets[i][2], 0, 0, 0, 1, 1, 1, 1 });
    }
}

static void put_legged_parts(int moonlit)
{
    int left = (moonlit ? MOONLIT_LEFT : LEFT_LEG) + LAST_OF_LEG, right = (moonlit ? MOONLIT_RIGHT : RIGHT_LEG) + LAST_OF_LEG;
    put_box("Body", 1, 1, (double[]){ 0, 0, 0 }, (double[]){ 0.2, 0.3, 0.1 }, moonlit ? 0.25 : 0.75, moonlit ? 0.75 : 0.25, 0.25, 0);
    put_box("Before", 1, 1, (double[]){ 0, 0.1, 0.15 }, (double[]){ 0.1, 0.1, 0.05 }, 0.75, 0.75, 0.75, 0);
    put_box("Left foot", 1, (uint32_t)left, (double[]){ 0, 0, 0 }, (double[]){ 0.04, 0.03, 0.08 }, 0.25, 0.25, 0.75, 0);
    put_box("Right foot", 1, (uint32_t)right, (double[]){ 0, 0, 0 }, (double[]){ 0.04, 0.03, 0.08 }, 0.25, 0.25, 0.75, 0);
}

static void put_turn(double degrees) { put_floats(4, (double[]){ 0, sin(degrees * PI / 360), 0, cos(degrees * PI / 360) }); }

/* The leg hangs straight down from her hips, and the bone of the foot goes to where the foot is: nothing but the bones' places is looked at. */
static void put_foot_track(enum gait_clip clip, int foot, uint32_t bone, uint32_t keys)
{
    put_track(0, bone, keys);
    for (uint32_t f = 0; f < keys; f++) {
        struct step_at s = step_at(clip, f);
        double yaw = s.foot[foot].turn * PI / 180, own = -s.turn * PI / 180;
        double x = s.foot[foot].x - BALL_AHEAD * sin(yaw) - s.x, z = s.foot[foot].z - BALL_AHEAD * cos(yaw) - s.z;
        put_floats(3, (double[]){ x * cos(own) + z * sin(own) - (foot ? BESIDE : -BESIDE), -BONE_OF_LEG + s.foot[foot].up, z * cos(own) - x * sin(own) });
    }
    put_track(1, bone, keys);
    for (uint32_t f = 0; f < keys; f++) { struct step_at s = step_at(clip, f); put_turn(s.foot[foot].turn - s.turn); }
}

enum legged_fault { LEGS_RIGHT, NO_SUCH_CLIP, NO_SUCH_KIND, TOO_MANY_FRAMES, NO_SUCH_LEG, NEVER_STANDS, MOVE_TO_NOWHERE, WINDOW_TOO_LATE, NO_FADE, WAY_TOO_SHORT, OTHER_STATES, NO_STATES, TWO_STANCES, LOOSE_LEG };
static enum legged_fault legged_fault;

static void put_gait_clip(enum gait_clip clip, int moonlit)
{
    uint32_t last = goes_round(clip) ? GAIT[clip].frames : GAIT[clip].frames - 1, keys = last + 2;
    put_words(GAIT[clip].name, 128);
    put_words(GAIT[clip].name, 64); put_words("made up", 64);
    put_number(clip == STANDING ? 1 : 5); put_number(goes_round(clip)); put_number(UINT32_MAX);
    put_number(keys); put_number(moonlit ? 0 : 8 + (swinging ? hanging_tracks(GAIT[clip].pace && GAIT[clip].kind == 2) : 0));
    put_float(60); put_float(last / 60.0);
    put_number(moonlit);
    if (moonlit) return;
    put_track(0, 1, keys);
    for (uint32_t f = 0; f < keys; f++) { struct step_at s = step_at(clip, f); put_floats(3, (double[]){ s.x, HIPS_HIGH, s.z }); }
    put_track(1, 1, keys);
    for (uint32_t f = 0; f < keys; f++) put_turn(step_at(clip, f).turn);
    uint32_t ways = legged_fault == WAY_TOO_SHORT ? 2 : keys;
    put_track(4, 0, ways);
    for (uint32_t f = 0; f < ways; f++) { struct step_at s = step_at(clip, f); put_floats(3, (double[]){ s.x, 0, s.z }); }
    put_track(5, 0, keys);
    for (uint32_t f = 0; f < keys; f++) put_turn(step_at(clip, f).turn);
    put_foot_track(clip, 0, LEFT_LEG + 2, keys);
    put_foot_track(clip, 1, RIGHT_LEG + 2, keys);
    if (swinging) put_hanging_tracks(LEGGED_BONES, keys, GAIT[clip].pace && GAIT[clip].kind == 2);
}

enum { NOTHING_ASKED = 1, WALK_ASKED = 2, RUN_ASKED = 4 | 8 | 16, SPRINT_ASKED = 8, BACK_ASKED = 16, LEFT_ASKED = 32, RIGHT_ASKED = 64, ANY = 127 };
static const struct made_up_move { enum gait_clip from; uint32_t first, last, asked; enum gait_clip to; double begins, begins_by, fades; } GAIT_MOVES[] = {
    { STANDING, 0, 239, LEFT_ASKED, ON_SPOT_L, 0, 0, 0.25 }, { STANDING, 0, 239, RIGHT_ASKED, ON_SPOT_R, 0, 0, 0.25 },
    { STANDING, 0, 239, WALK_ASKED, WALK_START, 0, 0, 0.1 }, { STANDING, 0, 239, RUN_ASKED, RUN_START, 0, 0, 0.1 },
    { WALK_START, 0, 30, RUN_ASKED, RUN_START, 0, 0, 0.1 }, { WALK_START, 30, 30, NOTHING_ASKED, WALK_END_L, 0, 0, 0.1 }, { WALK_START, 30, 30, ANY, WALKING, 0, 0, 0.1 },
    { WALKING, 0, 59, RUN_ASKED, RUN_START, 0, 0, 0.1 }, { WALKING, 0, 0, NOTHING_ASKED, WALK_END_L, 0, 0, 0.1 }, { WALKING, 30, 30, NOTHING_ASKED, WALK_END_R, 0, 0, 0.1 },
    { WALK_END_L, 0, 60, WALK_ASKED, WALK_START, 0, 0, 0.1 }, { WALK_END_L, 0, 60, RUN_ASKED, RUN_START, 0, 0, 0.1 }, { WALK_END_L, 60, 60, ANY, STANDING, 0, 0, 0.1 },
    { WALK_END_R, 0, 60, WALK_ASKED, WALK_START, 0, 0, 0.1 }, { WALK_END_R, 0, 60, RUN_ASKED, RUN_START, 0, 0, 0.1 }, { WALK_END_R, 60, 60, ANY, STANDING, 0, 0, 0.1 },
    { RUN_START, 20, 20, NOTHING_ASKED, RUN_END_L, 0, 0, 0.1 }, { RUN_START, 20, 20, SPRINT_ASKED, SPRINTING, 0, 0, 0.2 }, { RUN_START, 20, 20, ANY, RUNNING, 0, 0, 0.1 },
    { RUNNING, 0, 39, SPRINT_ASKED, SPRINTING, 0, 0.75, 0.2 }, { RUNNING, 0, 39, BACK_ASKED, BACK, 0, 0, 0.2 }, { RUNNING, 0, 0, WALK_ASKED, WALKING, 0, 0, 0.1 },
    { RUNNING, 37, 37, NOTHING_ASKED, RUN_END_L, 0, 0, 0.1 }, { RUNNING, 17, 17, NOTHING_ASKED, RUN_END_R, 0, 0, 0.1 },
    { RUN_END_L, 0, 60, WALK_ASKED, WALK_START, 0, 0, 0.1 }, { RUN_END_L, 0, 60, RUN_ASKED, RUN_START, 0, 0, 0.1 }, { RUN_END_L, 60, 60, ANY, STANDING, 0, 0, 0.1 },
    { RUN_END_R, 0, 60, WALK_ASKED, WALK_START, 0, 0, 0.1 }, { RUN_END_R, 0, 60, RUN_ASKED, RUN_START, 0, 0, 0.1 }, { RUN_END_R, 60, 60, ANY, STANDING, 0, 0, 0.1 },
    { SPRINTING, 0, 29, WALK_ASKED | 4 | BACK_ASKED, RUNNING, 0, 4 / 3.0, 0.2 }, { SPRINTING, 0, 0, NOTHING_ASKED, RUN_END_L, 0, 0, 0.1 }, { SPRINTING, 15, 15, NOTHING_ASKED, RUN_END_R, 0, 0, 0.1 },
    { BACK, 30, 30, NOTHING_ASKED, RUN_END_L, 0, 0, 0.1 }, { BACK, 30, 30, ANY, RUNNING, 27 / 60.0, 0, 0.1 },
    { ON_SPOT_L, 40, 99, WALK_ASKED, WALK_START, 0, 0, 0.2 }, { ON_SPOT_L, 40, 99, RUN_ASKED, RUN_START, 0, 0, 0.2 }, { ON_SPOT_L, 99, 99, ANY, STANDING, 0, 0, 0.1 },
    { ON_SPOT_R, 40, 99, WALK_ASKED, WALK_START, 0, 0, 0.2 }, { ON_SPOT_R, 40, 99, RUN_ASKED, RUN_START, 0, 0, 0.2 }, { ON_SPOT_R, 99, 99, ANY, STANDING, 0, 0, 0.1 },
};
enum { GAIT_MOVE_COUNT = sizeof GAIT_MOVES / sizeof *GAIT_MOVES };

/* In a file the clips stand in another order than the states, and in Moonlit in another again. */
static uint32_t place_of_clip(int clip, int moonlit) { return (uint32_t)(moonlit ? (clip + 5) % GAITS : GAITS - 1 - clip); }
static int clip_at(int at, int moonlit) { for (int c = 0; c < GAITS; c++) if (place_of_clip(c, moonlit) == (uint32_t)at) return c; return 0; }

static void put_driving(int moonlit)
{
    int left = moonlit ? MOONLIT_LEFT : LEFT_LEG, right = moonlit ? MOONLIT_RIGHT : RIGHT_LEG;
    if (swinging) put_hanging_cloths(first_hanging(moonlit), moonlit ? MOONLIT_RIBBON : 0);
    else put_cloths();
    put_looking();
    int states = legged_fault == NO_STATES ? 0 : legged_fault == OTHER_STATES && moonlit ? GAITS - 1 : GAITS;
    put_number(states); put_number(states == GAITS ? GAIT_MOVE_COUNT : 0);
    for (int i = 0; i < 4; i++) put_number(left + i);
    for (int i = 0; i < 4; i++) put_number(legged_fault == NO_SUCH_LEG ? 99 : legged_fault == LOOSE_LEG ? 0 : right + i);
    put_counted(24);
    put_float(135 * PI / 180); put_float(60 * PI / 180);
    put_counted(2);
    for (int c = 0; c < states; c++) {
        int wrong = c == WALKING;
        put_words(GAIT[c].name, 64);
        put_number(wrong && legged_fault == NO_SUCH_CLIP ? GAITS : place_of_clip(c, moonlit));
        put_number(wrong && legged_fault == NO_SUCH_KIND ? 6 : wrong && legged_fault == TWO_STANCES ? 0 : c == STANDING && legged_fault == NEVER_STANDS ? 2 : GAIT[c].kind);
        put_number(GAIT[c].pace);
        uint32_t frames = GAIT[c].frames + (wrong && legged_fault == TOO_MANY_FRAMES ? 3 : 0);
        put_number(frames); put_number(0);
        for (uint32_t f = 0; f < frames; f++) { struct step_at s = step_at(c, f); put_number(s.foot[0].stands | s.foot[1].stands << 1); }
    }
    for (int i = 0; states == GAITS && i < GAIT_MOVE_COUNT; i++) {
        const struct made_up_move *m = &GAIT_MOVES[i];
        put_number(m->from); put_number(m->first); put_number(legged_fault == WINDOW_TOO_LATE && !i ? 240 : m->last);
        put_number(m->from == SPRINTING ? 14 : 0); put_number(m->asked); put_number(0);
        put_number(legged_fault == MOVE_TO_NOWHERE && !i ? GAITS : m->to);
        put_number(m->first == m->last); put_float(0);
        put_float(m->begins); put_float(m->begins_by); put_float(legged_fault == NO_FADE && !i ? 0 : m->fades);
    }
}

static uint32_t build_legged(int who, int moonlit, uint32_t goes_with)
{
    file_size = 20;
    put_names(who, moonlit ? "Moonlit" : "Default");
    if (moonlit) put_number(goes_with);
    put_number(first_hanging(moonlit) + (swinging ? HANGING : 0) + (soft ? CHEST_BONES : 0));
    put_number(1); put_number(soft ? 2 : 1); put_number(soft ? 4 + CHEST_PARTS : 4); put_number(0); put_number(GAITS); put_number(swinging ? HANGING_CLOTHS + moonlit : 2);    /* textures, materials, parts, shapes, clips, cloths */
    if (moonlit) {
        put(LEGS_SHARED, sizeof LEGS_SHARED);
        for (uint32_t i = 0; swinging && i < HANGING; i++) put_number(LEGGED_BONES + i);
        for (uint32_t i = 0; soft && i < CHEST_BONES; i++) put_number(LEGGED_BONES + i);
        put_number(0);
        for (int i = 0; i < GAITS; i++) put_number(place_of_clip(clip_at(i, 1), 0));
    }
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[who].hips, 0, HIPS_HIGH);
    put_leg(moonlit ? "R" : "L", moonlit ? MOONLIT_RIGHT : LEFT_LEG);
    if (moonlit) put_bone("Ribbon", 1, -0.4);
    put_leg(moonlit ? "L" : "R", moonlit ? MOONLIT_LEFT : RIGHT_LEG);
    if (swinging) put_hanging_bones(first_hanging(moonlit));
    if (soft) put_chest_bones(first_hanging(moonlit));
    if (!moonlit) put_colors("colors", 0);
    put_paint(0);
    if (soft) put_glass(0);
    put_legged_parts(moonlit);
    if (soft) put_chest_parts(first_hanging(moonlit), 1);
    for (int i = 0; i < GAITS; i++) put_gait_clip(clip_at(i, moonlit), moonlit);
    put_driving(moonlit);
    return close_file(moonlit ? OUTFIT_MARK : HER_MARK, MADE_UP_VERSION);
}

/* Her hips go as in made_up_dance.h; turned: by a quarter to her left, all through it. */
static void build_legged_dance(int who, int moonlit, uint32_t made_for, int turned)
{
    const struct made_up *her = &MADE_UP[who];
    const uint32_t frames = soft && still_for ? still_for : DANCE_FRAMES, keys = soft && still_for ? 1 : DANCE_FRAMES;
    begin_dance(made_for, frames, moonlit ? 0 : 6 + (swinging ? hanging_tracks(1) : 0) + (soft ? 1 : 0), (uint32_t)moonlit);
    if (!moonlit) {
        put_track(0, 1, keys);
        for (uint32_t i = 0; i < keys; i++) put_floats(3, (double[]){ her->from[0] + her->goes[0] * i / 60, HIPS_HIGH - 2 * BONE_OF_LEG * (1 - cos(ASTRIDE)), her->from[1] + her->goes[1] * i / 60 });
        put_track(1, 1, 1); put_turn(turned ? -90 : 0);
        for (int foot = 0; foot < 2; foot++) {    /* the thigh, and the foot by as much back, so that it is level */
            double half = (foot ? ASTRIDE : -ASTRIDE) / 2;
            uint32_t thigh = foot ? RIGHT_LEG : LEFT_LEG;
            put_track(1, thigh, 1); put_floats(4, (double[]){ sin(half), 0, 0, cos(half) });
            put_track(1, thigh + 2, 1); put_floats(4, (double[]){ -sin(half), 0, 0, cos(half) });
        }
        if (swinging) put_hanging_tracks(LEGGED_BONES, DANCE_FRAMES, 1);
        if (soft) put_arm_on_chest(LEGGED_BONES);
    }
    close_file(DANCE_MARK, MADE_UP_VERSION);
}

static void write_legged(const wchar_t *folder, int who, int turned)
{
    uint32_t hers = build_legged(who, 0, 0);
    write_file(folder, MADE_UP[who].file, file_bytes, file_size);
    build_legged_dance(who, 0, hers, turned);
    write_file(folder, MADE_UP[who].dance, file_bytes, file_size);
    uint32_t outfit = build_legged(who, 1, hers);
    write_file(folder, MADE_UP[who].moonlit, file_bytes, file_size);
    build_legged_dance(who, 1, outfit, turned);
    write_file(folder, MADE_UP[who].moonlit_dance, file_bytes, file_size);
}
