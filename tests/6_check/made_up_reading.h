/* made_up_reading.h: what the AI models would have read of the made-up dancers in the rehearsal video, and the camera it was filmed with.
 * In:     where to write it, and where their joints are, picture by picture
 * Out:    camera.json; for each dancer a file of joints; the outlines of all three */
#pragma once
#include "made_up_steps.h"
#include "made_up_studio.h"

#define READING_BEGINS "0.3"                                 /* s of the song: picture 0 is 12.4 frames before the dance begins */
static double picture_of_frame_0(void) { return (atof(BEGINS) - atof(READING_BEGINS)) * 60; }
enum { HIPS_SEEN, NECK_SEEN, HEAD_SEEN, L_EYE_SEEN, R_EYE_SEEN, L_HIP_SEEN, R_HIP_SEEN, L_KNEE_SEEN, R_KNEE_SEEN, L_SHOULDER_SEEN, R_SHOULDER_SEEN, L_ELBOW_SEEN, R_ELBOW_SEEN, L_WRIST_SEEN, R_WRIST_SEEN,
       L_FOOT_SEEN, R_FOOT_SEEN, L_BALL_SEEN, L_TIP_SEEN, R_BALL_SEEN, R_TIP_SEEN, SEEN };
static const struct { const char *name; enum bone bone; int other_side; } SEES[SEEN] = {
    { "Hips", PELVIS, HIPS_SEEN }, { "Neck1", NECK, NECK_SEEN }, { "Head", HEAD, HEAD_SEEN }, { "LeftEye", L_EYE, R_EYE_SEEN }, { "RightEye", R_EYE, L_EYE_SEEN }, { "LeftLeg", L_THIGH, R_HIP_SEEN }, { "RightLeg", R_THIGH, L_HIP_SEEN },
    { "LeftShin", L_CALF, R_KNEE_SEEN }, { "RightShin", R_CALF, L_KNEE_SEEN }, { "LeftArm", L_UPPER_ARM, R_SHOULDER_SEEN }, { "RightArm", R_UPPER_ARM, L_SHOULDER_SEEN },
    { "LeftForeArm", L_FOREARM, R_ELBOW_SEEN }, { "RightForeArm", R_FOREARM, L_ELBOW_SEEN }, { "LeftHand", L_HAND, R_WRIST_SEEN }, { "RightHand", R_HAND, L_WRIST_SEEN },
    { "LeftFoot", L_FOOT, R_FOOT_SEEN }, { "RightFoot", R_FOOT, L_FOOT_SEEN }, { "LeftToeBase", L_TOE, R_BALL_SEEN }, { "LeftToeEnd", L_TOE, R_TIP_SEEN },
    { "RightToeBase", R_TOE, L_BALL_SEEN }, { "RightToeEnd", R_TOE, L_TIP_SEEN },
};
static float unsure[THREE][SEEN];                             /* 1: the AI model sees nothing of that joint in the picture */
static int unsure_from = 0, unsure_until = FRAMES - 1;       /* frames of the dance; only in these */
static int read_without_eyes = 0;                             /* as an AI model that knows none */
static float nearer[THREE];                                   /* m; so much nearer to the camera a dancer was read in space than they are; the picture is right */
static double read_aside = 0;                                 /* m; so far to one side of where they are all were read, as another reading may have them */
static float theirs[THREE][SEEN][FRAMES][3];                  /* m; of the dancers in the video, as seen from each one's mark */

_Static_assert(SEEN == 21, "as the shapes below say");
static void they_dance_the_same(void)
{
    for (int who = 0; who < THREE; who++) for (int i = 0; i < SEEN; i++) for (int f = 0; f < FRAMES; f++) for (int k = 0; k < 3; k++) theirs[who][i][f][k] = way[who][SEES[i].bone][f][k];
}

/* The camera may go to the right while it films, evenly between two frames of the video. The reading is what it saw then. */
static double goes_right = 0;                                 /* m */
enum { GOES_FROM = 360, GOES_UNTIL = 380 };                   /* frames of the video, which are those of the timeline */
static double camera_is_right(int video_frame) { return goes_right * min(max(video_frame - GOES_FROM, 0), GOES_UNTIL - GOES_FROM) / (GOES_UNTIL - GOES_FROM); }

/* mirrored: read from the picture turned left to right, so that her left is right. */
static void write_joints(int who, const wchar_t *name, int mirrored)
{
    static float camera[PICTURES][SEEN][3], points[PICTURES][SEEN][3];
    static uint32_t names[SEEN][18];
    memset(names, 0, sizeof names);
    for (int i = 0; i < SEEN; i++) for (int k = 0; SEES[i].name[k]; k++) names[i][k] = (uint32_t)SEES[i].name[k];
    if (read_without_eyes) names[L_EYE_SEEN][0] = names[R_EYE_SEEN][0] = '-';
    for (int p = 0; p < PICTURES; p++) for (int i = 0; i < SEEN; i++) {
        double f = min(max(p - picture_of_frame_0(), 0), FRAMES - 1), share = f - (int)f, at[3], seen[3];
        int before = (int)f, after = min(before + 1, FRAMES - 1), own = mirrored ? SEES[i].other_side : i;
        for (int k = 0; k < 3; k++) at[k] = theirs[who][own][before][k] * (1 - share) + theirs[who][own][after][k] * share;
        at[0] += MADE_UP[who].mark[0] + read_aside + camera_is_right(p + (int)lround(atof(READING_BEGINS) * 60));    /* seen from there, she is so much further to the left */
        at[2] += MADE_UP[who].mark[1];
        seen_by_camera(at, seen);
        if (mirrored) seen[0] = -seen[0];
        points[p][i][0] = (float)(seen[0] / seen[2] * FOCAL + (mirrored ? 1919 - MIDDLE[0] : MIDDLE[0]));
        points[p][i][1] = (float)(seen[1] / seen[2] * FOCAL + MIDDLE[1]);
        points[p][i][2] = f >= unsure_from && f <= unsure_until ? 1 - unsure[who][own] : 1;
        at[2] += nearer[who];
        seen_by_camera(at, seen);
        if (mirrored) seen[0] = -seen[0];
        for (int k = 0; k < 3; k++) camera[p][i][k] = (float)seen[k];
    }
    file_size = 0;
    put_array("names.npy", "<U18", "(21,)", names, sizeof names);
    put_array("points.npy", "<f4", "(520, 21, 3)", points, sizeof points);
    put_array("camera.npy", "<f4", "(520, 21, 3)", camera, sizeof camera);
    close_npz(HERE, name);
}
static void write_outlines(int damaged) { write_outlines_into(HERE, L"reading\\outlines.npz", damaged); }
static void write_camera(void) { write_camera_into(HERE); }
static const wchar_t *const JOINTS_OF[THREE] = { L"reading\\Eldreda-joints.npz", L"reading\\Lindverne-joints.npz", L"reading\\Dracaene-joints.npz" };
static void write_reading(void)
{
    for (int who = 0; who < THREE; who++) write_joints(who, JOINTS_OF[who], 0);
    write_joints(ELDREDA, L"reading\\Eldreda-mirror-joints.npz", 1);    /* she was read three ways, Dracaene two, Lindverne once */
    write_joints(ELDREDA, L"reading\\Eldreda-wide-joints.npz", 0);
    write_joints(DRACAENE, L"reading\\Dracaene-mirror-joints.npz", 1);
}

/* A second reading of the same video, in a folder of its own. */
static void write_reading_again(void)
{
    wchar_t name[MAX_PATH];
    swprintf_s(name, MAX_PATH, L"%ls\\again", HERE);
    CreateDirectoryW(name, NULL);
    for (int who = 0; who < THREE; who++) { swprintf_s(name, MAX_PATH, L"again%ls", wcschr(JOINTS_OF[who], L'\\')); write_joints(who, name, 0); }
    write_outlines_into(HERE, L"again\\outlines.npz", 0);
}

/* What the dance's text says of it all. The outlines are in another order than the dancers. */
#define STUDIO_LINE "studio camera.json\n"
#define FLOOR_LINE "studio-floor 1 0 5\n"                    /* the camera stands FAR_AWAY before the middle of the stage, and all are as large as their dancers */
#define READING_LINE "reading 30-510 " READING_BEGINS " reading outlines.npz\n"
/* The same as two readings, of which one ends with the first section and the other begins with the second. */
/* Another reading, in the folder of write_reading_again, from frame 350 of the dance on, in the middle of the second section. */
enum { JOINED_AT = 350 };
#define JOINED_READING_LINES "reading 30-379 " READING_BEGINS " reading outlines.npz\nreading 380-510 " READING_BEGINS " again outlines.npz\n"
#define TWO_READING_LINES "reading 30-269 " READING_BEGINS " reading outlines.npz\nreading 270-510 " READING_BEGINS " reading outlines.npz\n"
