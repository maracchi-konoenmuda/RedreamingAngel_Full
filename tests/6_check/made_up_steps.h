/* made_up_steps.h: a dance of three in which nothing is wrong, and every joint of theirs can be moved by hand, frame by frame.
 * In:     where to write it, and what a test has changed in way and turned
 * Out:    the three dancers' files in both outfits, their dances, and dance.txt
 *
 * They stand still on their marks. All their joints hang on the hips' bone and nothing else, so a test moves one without moving another.
 * In Moonlit the skirt is 4 cm wider, the shoes are 3 mm lower, and a ribbon moves that the default outfit has not. */
#pragma once
#include "../5_play/made_up_dance.h"
#include <math.h>

enum { FRAMES = 481 };                              /* 8 s */
#define BEGINS "0.5069"                             /* s of the song: in the middle of a frame, as in the real dance */
enum { BEGINS_IN = 30 };                            /* which frame of the timeline that is */

enum bone { ROOT, ALL_OF_HER, PELVIS, SPINE, SPINE1, SPINE2, NECK, HEAD, L_THIGH, L_CALF, L_FOOT, L_TOE, L_UPPER_ARM, L_FOREARM, L_HAND, L_FINGER,
            R_THIGH, R_CALF, R_FOOT, R_TOE, R_UPPER_ARM, R_FOREARM, R_HAND, R_FINGER, SKIRT, HAIR, L_EYE, R_EYE,
            L_FINGER1, L_FINGER11, L_FINGER12, L_FINGER21,
            L_FINGER22, L_FINGER3, L_FINGER31, L_FINGER32,
            L_FINGER4, L_FINGER41, L_FINGER42, R_FINGER1,
            R_FINGER11, R_FINGER12, R_FINGER21, R_FINGER22,
            R_FINGER3, R_FINGER31, R_FINGER32, R_FINGER4,
            R_FINGER41, R_FINGER42,    /* the root of each second finger is above */
            BONES, RIBBON = BONES, MOONLIT_BONES };
static const struct { const char *name; double at[3]; } HERS[MOONLIT_BONES] = {    /* a name of the body follows on Bip001 and so on */
    { "Bone_Root", { 0, 0, 0 } }, { "", { 0, 0, 0 } }, { " Pelvis", { 0, 0.95, 0 } }, { " Spine", { 0, 1.05, 0 } }, { " Spine1", { 0, 1.15, 0 } }, { " Spine2", { 0, 1.25, 0 } },
    { " Neck", { 0, 1.4, 0 } }, { " Head", { 0, 1.5, 0 } },
    { " L Thigh", { -0.1, 0.9, 0 } }, { " L Calf", { -0.1, 0.5, 0 } }, { " L Foot", { -0.1, 0.08, 0 } }, { " L Toe0", { -0.1, 0.03, 0.12 } },
    { " L UpperArm", { -0.18, 1.35, 0 } }, { " L Forearm", { -0.35, 1.1, 0 } }, { " L Hand", { -0.45, 0.9, 0 } }, { " L Finger2", { -0.47, 0.8, 0 } },
    { " R Thigh", { 0.1, 0.9, 0 } }, { " R Calf", { 0.1, 0.5, 0 } }, { " R Foot", { 0.1, 0.08, 0 } }, { " R Toe0", { 0.1, 0.03, 0.12 } },
    { " R UpperArm", { 0.18, 1.35, 0 } }, { " R Forearm", { 0.35, 1.1, 0 } }, { " R Hand", { 0.45, 0.9, 0 } }, { " R Finger2", { 0.47, 0.8, 0 } },
    { "Ctr_Skirt_01", { 0, 0.95, 0 } }, { "Ctr_Hair_01", { 0, 1.6, 0 } },
    { "Skn_L_Eye", { -0.03, 1.55, 0.08 } }, { "Skn_R_Eye", { 0.03, 1.55, 0.08 } },
    { " L Finger1", { -0.47, 0.8, 0.02 } }, { " L Finger11", { -0.47, 0.76, 0.02 } }, { " L Finger12", { -0.47, 0.73, 0.02 } }, { " L Finger21", { -0.47, 0.76, 0 } },
    { " L Finger22", { -0.47, 0.73, 0 } }, { " L Finger3", { -0.47, 0.8, -0.02 } }, { " L Finger31", { -0.47, 0.76, -0.02 } }, { " L Finger32", { -0.47, 0.73, -0.02 } },
    { " L Finger4", { -0.47, 0.8, -0.04 } }, { " L Finger41", { -0.47, 0.76, -0.04 } }, { " L Finger42", { -0.47, 0.73, -0.04 } }, { " R Finger1", { 0.47, 0.8, 0.02 } },
    { " R Finger11", { 0.47, 0.76, 0.02 } }, { " R Finger12", { 0.47, 0.73, 0.02 } }, { " R Finger21", { 0.47, 0.76, 0 } }, { " R Finger22", { 0.47, 0.73, 0 } },
    { " R Finger3", { 0.47, 0.8, -0.02 } }, { " R Finger31", { 0.47, 0.76, -0.02 } }, { " R Finger32", { 0.47, 0.73, -0.02 } }, { " R Finger4", { 0.47, 0.8, -0.04 } },
    { " R Finger41", { 0.47, 0.76, -0.04 } }, { " R Finger42", { 0.47, 0.73, -0.04 } },
    { "Ctr_Ribbon_01", { 0, 1.0, -0.3 } },
};
enum { SKIRT_TURNS, HAIR_TURNS, L_FOOT_TURNS, R_FOOT_TURNS, HEAD_TURNS, EYES_TURN, RIBBON_TURNS, TURNS };    /* what turns; both eyes alike */
static float way[THREE][BONES][FRAMES][3];          /* m; where each bone is, as seen from ALL_OF_HER */
static float turned[THREE][TURNS][FRAMES][4];
static float own_hair[FRAMES][4];                   /* how the hair turns in Moonlit, if that has a track of its own for it */
static int has_own_hair;
static int without_eyes;                            /* her eyes are called something else, as in a file that has none */
#ifndef FOLDER
#define FOLDER "build\\tests\\check"                /* each test program has one of its own */
#endif
static const wchar_t *const HERE = L"" FOLDER;

static void nothing_wrong(void)
{
    for (int who = 0; who < THREE; who++)
        for (int f = 0; f < FRAMES; f++) {
            for (int b = 0; b < BONES; b++) for (int k = 0; k < 3; k++) way[who][b][f][k] = (float)HERS[b].at[k];
            for (int t = 0; t < TURNS; t++) for (int k = 0; k < 4; k++) turned[who][t][f][k] = k == 3 ? 1.0f : 0;
        }
}

/* So far aside in these frames, the last one too. */
static void aside(int who, enum bone bone, int first, int last, double x, double y, double z)
{
    for (int f = first; f <= last; f++) {
        way[who][bone][f][0] += (float)x;
        way[who][bone][f][1] += (float)y;
        way[who][bone][f][2] += (float)z;
    }
}
static void turn_only(int who, int which, int f, double degrees)    /* round z, in one frame */
{
    turned[who][which][f][2] = (float)sin(degrees * 3.14159265358979 / 360);
    turned[who][which][f][3] = (float)cos(degrees * 3.14159265358979 / 360);
}
/* Round y, from her front to her own right, in these frames, the last one too. */
static void turn_aside(int who, int which, int first, int last, double degrees)
{
    for (int f = first; f <= last; f++) {
        turned[who][which][f][1] = (float)sin(degrees * 3.14159265358979 / 360);
        turned[who][which][f][3] = (float)cos(degrees * 3.14159265358979 / 360);
    }
}
static void turn_from(int who, int which, int from, double degrees)    /* from that frame on */
{
    for (int f = from; f < FRAMES; f++) turn_only(who, which, f, degrees);
}

/* ---- What is seen of her ---- */

/* Points that hang on one bone, as many as count; at says where each is, in m from the bone. */
static void put_points(const char *name, enum bone bone, int count, void (*at)(int i, int moonlit, double place[3]), int moonlit)
{
    put_words(name, 64);
    put_number(1);
    put_number((uint32_t)count); put_number(1); put_number(3); put_number(1);
    put_number(UINT32_MAX);
    put_floats(6, (double[]){ 0, 0, 1, 0, 1, 0 });
    for (int i = 0; i < count; i++) {
        double place[3];
        at(i, moonlit, place);
        put_floats(3, place);
        put_floats(4, (double[]){ 0.25, 0.25, 0.25, 0.25 });
        put_number(0); put_number(0);
        put_floats(4, (double[]){ 1, 0, 0, 0 });
        put_floats(7, (double[]){ 0, 0, 1, 1, 0, 0, 1 });
        put_number(0);
        put_floats(2, (double[]){ 0, 0 });
    }
    put_number(bone);
    put_floats(12, (double[]){ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 });
    for (uint32_t i = 0; i < 3; i++) put_number(i);
    put_number(0); put_number(3); put_number(0);
}

enum { WAYS_ROUND = 72, SKIRT_ROWS = 26, ARM_POINTS = 60, SHOE_POINTS = 8 };
static const double SKIRT_RADIUS = 0.2, WIDER_IN_MOONLIT = 0.04, LOWER_IN_MOONLIT = 0.003;    /* m */
static void at_skirt(int i, int moonlit, double place[3])    /* a tube from 50 cm below the hips up to them */
{
    double round = (i % WAYS_ROUND + 0.5) * 2 * 3.14159265358979 / WAYS_ROUND, out = SKIRT_RADIUS + (moonlit ? WIDER_IN_MOONLIT : 0);
    place[0] = out * sin(round);
    place[1] = -0.02 * (i / WAYS_ROUND);
    place[2] = out * cos(round);
}
static void at_arm(int i, int moonlit, double place[3])    /* a stick of 6 cm */
{
    (void)moonlit;
    place[0] = 0.0001 * (i % 3);
    place[1] = -0.001 * i;
    place[2] = 0;
}
static void at_shoe(int i, int moonlit, double place[3])    /* a box whose sole is on the floor */
{
    place[0] = i & 1 ? 0.03 : -0.03;
    place[1] = i & 2 ? 0.05 : -0.03 - (moonlit ? LOWER_IN_MOONLIT : 0);
    place[2] = i & 4 ? 0.08 : -0.15;
}

enum { PARTS = 8 };
static void put_steps_body(int who, int moonlit)
{
    for (int b = 0; b < (moonlit ? MOONLIT_BONES : BONES); b++) {
        char name[64];
        sprintf_s(name, sizeof name, "%s%s", (b >= ALL_OF_HER && b <= R_FINGER) || (b >= L_FINGER1 && b < BONES) ? MADE_UP[who].hips : without_eyes && (b == L_EYE || b == R_EYE) ? "Ctr_" : "", HERS[b].name);
        put_words(name, 64);
        put_number(b == ROOT ? UINT32_MAX : b == ALL_OF_HER ? ROOT : ALL_OF_HER);
        put_floats(3, HERS[b].at);
        put_floats(7, (double[]){ 0, 0, 0, 1, 1, 1, 1 });
    }
    if (!moonlit) put_colors("colors", 0);
    put_paint(0);
    put_points("Skirt", SKIRT, WAYS_ROUND * SKIRT_ROWS, at_skirt, moonlit);
    put_points("Left forearm", L_FOREARM, ARM_POINTS, at_arm, moonlit);
    put_points("Left hand", L_HAND, ARM_POINTS, at_arm, moonlit);
    put_points("Right forearm", R_FOREARM, ARM_POINTS, at_arm, moonlit);
    put_points("Right hand", R_HAND, ARM_POINTS, at_arm, moonlit);
    put_points("Left shoe", L_TOE, SHOE_POINTS, at_shoe, moonlit);
    put_points("Right shoe", R_TOE, SHOE_POINTS, at_shoe, moonlit);
    put_box("Weapon", 2, L_TOE, (double[]){ 0, -1, 0 }, (double[]){ 0.1, 0.1, 0.1 }, 0.25, 0.25, 0.75, 0);    /* deep in the floor, but not seen */
}

static void put_steps_counts(int moonlit) { put_number(moonlit ? MOONLIT_BONES : BONES); put_number(1); put_number(1); put_number(PARTS); put_number(0); put_number(CLIPS); put_number(0); }

static uint32_t build_steps_character(int who)
{
    file_size = 20;
    put_names(who, "Default");
    put_steps_counts(0);
    put_steps_body(who, 0);
    for (int i = 0; i < CLIPS; i++) {
        enum made_up_clip c = IN_DEFAULT[i];
        put_clip(HER_CLIPS[c].name, HER_CLIPS[c].use, HER_CLIPS[c].goes_round, UINT32_MAX, 2, 0, 0);
    }
    put_no_rest();
    return close_file(HER_MARK, MADE_UP_VERSION);
}
static uint32_t build_steps_outfit(int who, uint32_t goes_with)
{
    file_size = 20;
    put_names(who, "Moonlit");
    put_number(goes_with);
    put_steps_counts(1);
    for (uint32_t b = 0; b < BONES; b++) put_number(b);
    put_number(UINT32_MAX);                         /* the ribbon is hers alone */
    put_number(0);                                  /* her texture */
    for (uint32_t c = 0; c < CLIPS; c++) put_number(c);
    put_steps_body(who, 1);
    for (int i = 0; i < CLIPS; i++) {
        enum made_up_clip c = IN_DEFAULT[i];
        put_clip(HER_CLIPS[c].name, HER_CLIPS[c].use, HER_CLIPS[c].goes_round, UINT32_MAX, 2, 0, 0);
    }
    put_no_rest();
    return close_file(OUTFIT_MARK, MADE_UP_VERSION);
}

/* ---- The files ---- */

static uint32_t made_for[THREE][2];                 /* the checksums of her files */
static int ends_after[THREE] = { FRAMES, FRAMES, FRAMES };    /* how many frames of her dance there are */
static void write_dancers(void)
{
    for (int who = 0; who < THREE; who++) {
        made_for[who][0] = build_steps_character(who);
        write_file(HERE, MADE_UP[who].file, file_bytes, file_size);
        made_for[who][1] = build_steps_outfit(who, made_for[who][0]);
        write_file(HERE, MADE_UP[who].moonlit, file_bytes, file_size);
    }
}
static void write_dances(void)
{
    for (int who = 0; who < THREE; who++) {
        int frames = ends_after[who];
        begin_dance(made_for[who][0], frames, BONES - 1 + 7, 0);
        for (uint32_t b = 1; b < BONES; b++) { put_track(0, b, frames); put(way[who][b], frames * sizeof way[who][b][0]); }
        put_track(1, SKIRT, frames); put(turned[who][SKIRT_TURNS], frames * sizeof turned[who][0][0]);
        put_track(1, HAIR, frames); put(turned[who][HAIR_TURNS], frames * sizeof turned[who][0][0]);
        put_track(1, L_FOOT, frames); put(turned[who][L_FOOT_TURNS], frames * sizeof turned[who][0][0]);
        put_track(1, R_FOOT, frames); put(turned[who][R_FOOT_TURNS], frames * sizeof turned[who][0][0]);
        put_track(1, HEAD, frames); put(turned[who][HEAD_TURNS], frames * sizeof turned[who][0][0]);
        put_track(1, L_EYE, frames); put(turned[who][EYES_TURN], frames * sizeof turned[who][0][0]);
        put_track(1, R_EYE, frames); put(turned[who][EYES_TURN], frames * sizeof turned[who][0][0]);
        close_file(DANCE_MARK, MADE_UP_VERSION);
        write_file(HERE, MADE_UP[who].dance, file_bytes, file_size);
        begin_dance(made_for[who][1], frames, 1 + has_own_hair, 0);
        if (has_own_hair) { put_track(1, HAIR, frames); put(own_hair, frames * sizeof own_hair[0]); }
        put_track(1, RIBBON, frames); put(turned[who][RIBBON_TURNS], frames * sizeof turned[who][0][0]);
        close_file(DANCE_MARK, MADE_UP_VERSION);
        write_file(HERE, MADE_UP[who].moonlit_dance, file_bytes, file_size);
    }
}

/* Two sections of two bars each: the first until 4.5 s, frame 269; the second from there, frame 270, until the dance ends. */
static const char STEPS_TEXT[] =
    "name Made up\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo 120\nbeats 4\nfirst-bar 0.5\n"
    "begins " BEGINS "\nsection 1-2 open One\nsection 3-4 okayish Two, second half\n"
    "dancer Eldreda\nmark 1 -0.85\noutline 3\n" HER_LINES("Eldreda")
    "dancer Lindverne\nmark -1 -0.85\noutline 2\n" HER_LINES("Lindverne")
    "dancer Dracaene\nmark 0 0\noutline 1\n" HER_LINES("Dracaene");
