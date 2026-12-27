/* made_up_reading.h: what the AI models would have read of the made-up dancers in the rehearsal video, and the camera it was filmed with.
 * In:     where to write it, and where their joints are, picture by picture
 * Out:    camera.json; for each dancer a file of joints; the outlines of all three */
#pragma once
#include "made_up_steps.h"
#include "made_up_studio.h"

#define READING_BEGINS "0.3"                                 /* s of the song: picture 0 is 12.4 frames before the dance begins */
static double picture_of_frame_0(void) { return (atof(BEGINS) - atof(READING_BEGINS)) * 60; }
enum { HIPS_SEEN, HEAD_SEEN, L_FOOT_SEEN, R_FOOT_SEEN, L_BALL_SEEN, L_TIP_SEEN, R_BALL_SEEN, R_TIP_SEEN, SEEN };
static const char *const SEEN_NAMES[SEEN] = { "Hips", "Head", "LeftFoot", "RightFoot", "LeftToeBase", "LeftToeEnd", "RightToeBase", "RightToeEnd" };
static const enum bone SEEN_BONES[SEEN] = { PELVIS, HEAD, L_FOOT, R_FOOT, L_TOE, L_TOE, R_TOE, R_TOE };
static float theirs[THREE][SEEN][FRAMES][3];                  /* m; of the dancers in the video, as seen from each one's mark */

static void they_dance_the_same(void)
{
    for (int who = 0; who < THREE; who++) for (int i = 0; i < SEEN; i++) for (int f = 0; f < FRAMES; f++) for (int k = 0; k < 3; k++) theirs[who][i][f][k] = way[who][SEEN_BONES[i]][f][k];
}

/* mirrored: read from the picture turned left to right, so that her left is right. */
static void write_joints(int who, const wchar_t *name, int mirrored)
{
    static float camera[PICTURES][SEEN][3], points[PICTURES][SEEN][3];
    static uint32_t names[SEEN][18];
    memset(names, 0, sizeof names);
    for (int i = 0; i < SEEN; i++) for (int k = 0; SEEN_NAMES[i][k]; k++) names[i][k] = (uint32_t)SEEN_NAMES[i][k];
    for (int p = 0; p < PICTURES; p++) for (int i = 0; i < SEEN; i++) {
        double f = min(max(p - picture_of_frame_0(), 0), FRAMES - 1), share = f - (int)f, at[3], seen[3];
        int before = (int)f, after = min(before + 1, FRAMES - 1), own = mirrored && i >= L_FOOT_SEEN ? (i < L_BALL_SEEN ? L_FOOT_SEEN + R_FOOT_SEEN - i : (i + 2 - L_BALL_SEEN) % 4 + L_BALL_SEEN) : i;
        for (int k = 0; k < 3; k++) at[k] = theirs[who][own][before][k] * (1 - share) + theirs[who][own][after][k] * share;
        at[0] += MADE_UP[who].mark[0];
        at[2] += MADE_UP[who].mark[1];
        seen_by_camera(at, seen);
        if (mirrored) seen[0] = -seen[0];
        for (int k = 0; k < 3; k++) camera[p][i][k] = (float)seen[k];
        points[p][i][0] = (float)(seen[0] / seen[2] * FOCAL + (mirrored ? 1919 - MIDDLE[0] : MIDDLE[0]));
        points[p][i][1] = (float)(seen[1] / seen[2] * FOCAL + MIDDLE[1]);
        points[p][i][2] = 1;
    }
    file_size = 0;
    put_array("names.npy", "<U18", "(8,)", names, sizeof names);
    put_array("points.npy", "<f4", "(520, 8, 3)", points, sizeof points);
    put_array("camera.npy", "<f4", "(520, 8, 3)", camera, sizeof camera);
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

/* What the dance's text says of it all. The outlines are in another order than the dancers. */
#define STUDIO_LINE "studio camera.json\n"
#define READING_LINE "reading 30-510 " READING_BEGINS " reading outlines.npz\n"
