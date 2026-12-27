/* reading.c: takes what the AI models read of the dancers in one stretch of the rehearsal video, and makes it ready for the checks.
 * In:     the files of joints, each dancer read once or three ways, the outlines, and the studio's camera
 * Out:    picture by picture: the head, both feet, and whether she is hidden; or why it cannot be used
 * Test:   tests/6_check/test_check.c */
#include "reading.h"
#include "even.h"
#include "memory.h"
#include "npz.h"
#include "studio.h"
#include <intrin.h>
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* As filmed, from the picture turned left to right, and with more of the picture round her. What only one has wrong counts a third. */
enum { AS_FILMED, MIRRORED, WIDE, WAYS };
static const wchar_t *const ENDINGS[WAYS] = { L"-joints.npz", L"-mirror-joints.npz", L"-wide-joints.npz" };
static const double LAST_COLUMN = 1919;            /* of the picture; the readings are all of 1920 pixels */

static const double BALL_OVER_FLOOR = 0.03;        /* m; so high is the ball of a foot in a shoe that stands */
static const double UP_IN_PICTURE = 1.5;           /* a way up the picture counts more, as the floor is seen at a slant */
static const double LEAST_SEEN = 0.45;             /* of her outline; if there is less than that of the most within a second before and after, she is hidden */
enum { SECOND_AROUND = 121, SHAKES = 5, ANKLE_SHAKES = 7 };    /* pictures; an ankle shakes more than the ball does in the picture */
static const double BALL_EVENED = 1.6, SPOT_EVENED = 2, ANKLE_EVENED = 2;    /* pictures; no more than takes the shaking away, or a quick step looks slow */

enum { HIPS, SKULL, ANKLES, BALLS = ANKLES + SIDES, TIPS = BALLS + SIDES, WANTED = TIPS + SIDES };    /* those of the left foot come first */
static const char *const JOINT_NAMES[WANTED] = { "Hips", "Head", "LeftFoot", "RightFoot", "LeftToeBase", "RightToeBase", "LeftToeEnd", "RightToeEnd" };

/* One reading of one dancer, turned back if it was mirrored. */
struct one_way { bool is_there; int pictures; double (*places)[WANTED][3], (*spots)[WANTED][2]; };    /* m, for the camera: right, down, away; pixels */

static int find_joint(const struct array *names, const char *name)
{
    size_t room = names->each / 4, length = strlen(name);
    for (size_t i = 0; i < names->shape[0]; i++) {
        const uint32_t *letters = (const uint32_t *)(names->bytes + i * names->each);
        size_t k = 0;
        while (k < length && k < room && letters[k] == (uint8_t)name[k]) k++;
        if (k == length && (k == room || !letters[k])) return (int)i;
    }
    return -1;
}

static bool take_joints(const struct npz *z, bool is_mirrored, struct one_way *w, char *why)
{
    struct array names = { 0 }, camera = { 0 }, points = { 0 };
    int at[WANTED];
    bool right = npz_take(z, "names.npy", "<U", 1, &names, why) && npz_take(z, "camera.npy", "<f4", 3, &camera, why) && npz_take(z, "points.npy", "<f4", 3, &points, why);
    if (right && (camera.shape[1] != names.shape[0] || camera.shape[2] != 3 || memcmp(camera.shape, points.shape, sizeof camera.shape)))
        right = refuse(why, "its names, places and points do not go together.");
    for (int i = 0; right && i < WANTED; i++) {
        /* In a mirror her left is her right. */
        int side = i >= ANKLES && is_mirrored ? ((i - ANKLES) ^ 1) + ANKLES : i;
        if ((at[i] = find_joint(&names, JOINT_NAMES[side])) < 0) right = refuse(why, "it has no joint \"%s\".", JOINT_NAMES[side]);
    }
    if (right) {
        w->pictures = (int)camera.shape[0];
        w->places = room_for(w->pictures, sizeof *w->places);
        w->spots = room_for(w->pictures, sizeof *w->spots);
        const float *place = (const float *)camera.bytes, *point = (const float *)points.bytes;
        for (int p = 0; p < w->pictures; p++, place += 3 * names.shape[0], point += 3 * names.shape[0]) for (int i = 0; i < WANTED; i++) {
            for (int k = 0; k < 3; k++) w->places[p][i][k] = k == 0 && is_mirrored ? -place[3 * at[i]] : place[3 * at[i] + k];
            w->spots[p][i][0] = is_mirrored ? LAST_COLUMN - point[3 * at[i]] : point[3 * at[i]];
            w->spots[p][i][1] = point[3 * at[i] + 1];
        }
    }
    array_free(&names);
    array_free(&camera);
    array_free(&points);
    return w->is_there = right;
}

static bool open_way(const wchar_t *folder, const char *name, int way, struct one_way *w, char *why)
{
    wchar_t path[2 * MAX_PATH], wide[TEXT_ROOM];
    struct npz z;
    char wrong[REASON_ROOM];
    MultiByteToWideChar(CP_UTF8, 0, name, -1, wide, TEXT_ROOM);
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s%s", folder, wide, ENDINGS[way]) < 0) return refuse(why, "as the path of a reading of hers is too long");
    if (way != AS_FILMED && GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) return true;    /* she was read only once */
    bool right = npz_open(path, &z, wrong) && take_joints(&z, way == MIRRORED, w, wrong);
    if (!right) refuse(why, "as %s%ls cannot be used: %s", name, ENDINGS[way], wrong);
    npz_close(&z);
    return right;
}

/* Where she is as a whole is taken as a way of sight and how far away; the rest against her hips, for a camera sees worst how far away somebody is. */
static void put_together(const struct one_way ways[WAYS], int p, double places[WANTED][3])
{
    double hips[3][WAYS], rest[WANTED][3] = { 0 }, root[3];
    int count = 0;
    for (int way = 0; way < WAYS; way++) {
        if (!ways[way].is_there) continue;
        const double (*at)[3] = ways[way].places[p];
        hips[0][count] = at[HIPS][0] / at[HIPS][2];
        hips[1][count] = at[HIPS][1] / at[HIPS][2];
        hips[2][count++] = at[HIPS][2];
        for (int i = 0; i < WANTED; i++) for (int k = 0; k < 3; k++) rest[i][k] += at[i][k] - at[HIPS][k];
    }
    for (int k = 0; k < 3; k++) root[k] = middle_of(hips[k], count);
    root[0] *= root[2];
    root[1] *= root[2];
    for (int i = 0; i < WANTED; i++) for (int k = 0; k < 3; k++) places[i][k] = root[k] + rest[i][k] / count;
}

/* The ball of a foot in the picture itself, in pixels: between the middle of the toes and their tips. */
static void ball_in_picture(const struct one_way ways[WAYS], int side, int axis, int pictures, double *ball)
{
    double *raw = room_for(pictures, sizeof *raw), *even = room_for(pictures, sizeof *even);
    for (int p = 0; p < pictures; p++) {
        double those[WAYS];
        int count = 0;
        for (int way = 0; way < WAYS; way++) if (ways[way].is_there) those[count++] = (ways[way].spots[p][BALLS + side][axis] + ways[way].spots[p][TIPS + side][axis]) / 2;
        raw[p] = middle_of(those, count);
    }
    even_shakes(raw, pictures, SHAKES, even);
    even_softly(even, pictures, BALL_EVENED, ball);
    free(raw);
    free(even);
}

static double faster(const double *row, int count, int i)    /* by how much it grows from picture to picture there */
{
    int before = max(i - 1, 0), after = min(i + 1, count - 1);
    return after > before ? (row[after] - row[before]) / (after - before) : 0;
}

/* Where a foot stands the picture is surer than the joints, as the studio's camera does not move; and on the floor, the line of sight tells surer than the joints where. */
static void take_foot(const struct one_way ways[WAYS], const struct studio *studio, int side, int pictures, struct foot_seen *foot)
{
    double *x = room_for(pictures, sizeof *x), *y = room_for(pictures, sizeof *y), *raw_x = room_for(pictures, sizeof *raw_x), *raw_z = room_for(pictures, sizeof *raw_z);
    *foot = (struct foot_seen){ room_for(pictures, sizeof *x), room_for(pictures, sizeof *x), room_for(pictures, sizeof *x), room_for(pictures, sizeof *x) };
    ball_in_picture(ways, side, 0, pictures, x);
    ball_in_picture(ways, side, 1, pictures, y);
    for (int p = 0; p < pictures; p++) {
        double pixel = ways[AS_FILMED].places[p][HIPS][2] / studio->focal;    /* m, at her distance */
        foot->speed[p] = hypot(faster(x, pictures, p) * pixel * FRAMES_A_SECOND, faster(y, pictures, p) * pixel * FRAMES_A_SECOND * UP_IN_PICTURE);
        studio_floor(studio, x[p], y[p], BALL_OVER_FLOOR, &raw_x[p], &raw_z[p]);
    }
    even_softly(raw_x, pictures, SPOT_EVENED, foot->x);
    even_softly(raw_z, pictures, SPOT_EVENED, foot->z);
    free(x);
    free(y);
    free(raw_x);
    free(raw_z);
}

static void take_dancer(const struct one_way ways[WAYS], const struct studio *studio, struct reading *r)
{
    int pictures = r->pictures = ways[AS_FILMED].pictures;
    double *aside = room_for(pictures, sizeof *aside), *away = room_for(pictures, sizeof *away), *ankles[SIDES], *even = room_for(pictures, sizeof *even);
    for (int side = 0; side < SIDES; side++) { take_foot(ways, studio, side, pictures, &r->feet[side]); ankles[side] = room_for(pictures, sizeof *ankles[side]); }
    r->head = room_for(pictures, sizeof *r->head);
    for (int p = 0; p < pictures; p++) {
        double places[WANTED][3];
        put_together(ways, p, places);
        aside[p] = places[SKULL][0] / places[SKULL][2];
        away[p] = places[SKULL][2];
        for (int side = 0; side < SIDES; side++) ankles[side][p] = studio_up(studio, places[ANKLES + side]);
    }
    double how_far = middle_of(away, pictures);    /* one for all: how far away she seems shakes */
    for (int p = 0; p < pictures; p++) r->head[p] = aside[p] * how_far;
    for (int side = 0; side < SIDES; side++) {
        even_shakes(ankles[side], pictures, ANKLE_SHAKES, even);
        even_softly(even, pictures, ANKLE_EVENED, r->feet[side].ankle);
        free(ankles[side]);
    }
    free(aside);
    free(away);
    free(even);
}

/* A picture in which hardly anything of her outline is left. outlines: pictures, dancers, rows, and bytes of eight dots each. */
static void take_hidden(const struct array *outlines, int which, struct reading *r)
{
    size_t size = outlines->shape[2] * outlines->shape[3];
    double *dots = room_for(r->pictures, sizeof *dots), *even = room_for(r->pictures, sizeof *even), *most = room_for(r->pictures, sizeof *most);
    r->hidden = room_for(r->pictures, sizeof *r->hidden);
    for (int p = 0; p < r->pictures; p++) {
        const uint8_t *at = outlines->bytes + (p * outlines->shape[1] + which) * size;
        size_t i = 0;
        long long count = 0;
        for (uint64_t eight; i + sizeof eight <= size; i += sizeof eight) { memcpy(&eight, at + i, sizeof eight); count += __popcnt64(eight); }
        for (; i < size; i++) count += __popcnt(at[i]);
        dots[p] = (double)count;
    }
    even_shakes(dots, r->pictures, SHAKES, even);
    largest_near(even, r->pictures, SECOND_AROUND, most);
    for (int p = 0; p < r->pictures; p++) r->hidden[p] = even[p] < LEAST_SEEN * most[p] || !(most[p] > 0);
    free(dots);
    free(even);
    free(most);
}

static bool open_dancer(const wchar_t *folder, const struct dancer_text *who, const struct studio *studio, const struct array *outlines, struct reading *r)
{
    struct one_way ways[WAYS] = { 0 };
    bool right = true;
    for (int way = 0; way < WAYS && right; way++) right = open_way(folder, who->name, way, &ways[way], r->why);
    for (int way = MIRRORED; way < WAYS && right; way++)
        if (ways[way].is_there && ways[way].pictures != ways[AS_FILMED].pictures) right = refuse(r->why, "as %s%ls has not as many pictures as the first reading.", who->name, ENDINGS[way]);
    if (right && !who->outline) right = refuse(r->why, "as the dance's text has no line \"outline\" for her");
    if (right && ((size_t)who->outline > outlines->shape[1] || outlines->shape[0] != (size_t)ways[AS_FILMED].pictures)) right = refuse(r->why, "as the outlines are not of these pictures and dancers");
    if (right) {
        take_dancer(ways, studio, r);
        take_hidden(outlines, who->outline - 1, r);
    }
    for (int way = 0; way < WAYS; way++) { free(ways[way].places); free(ways[way].spots); }
    return right;
}

/* What all dancers need: the camera and the outlines. */
static bool open_common(const struct dance_text *text, const struct reading_text *of, const wchar_t *data, struct studio *studio, struct npz *z, struct array *outlines, char *why)
{
    wchar_t path[2 * MAX_PATH];
    char wrong[REASON_ROOM];
    if (!text->studio[0]) return refuse(why, "as the dance's text has no line \"studio\"");
    _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, text->studio);
    if (!studio_open(path, studio, wrong)) return refuse(why, "as %ls cannot be used: %s", text->studio, wrong);
    _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s/%s", data, of->folder, of->outlines);
    if (!npz_open(path, z, wrong) || !npz_take(z, "masks.npy", "|u1", 4, outlines, wrong)) return refuse(why, "as %ls/%ls cannot be used: %s", of->folder, of->outlines, wrong);
    return true;
}

void readings_open(const struct dance_text *text, const struct reading_text *of, const wchar_t *data, struct reading *readings)
{
    struct studio studio;
    struct npz z = { 0 };
    struct array outlines = { 0 };
    char why[REASON_ROOM];
    wchar_t folder[2 * MAX_PATH];
    bool right = open_common(text, of, data, &studio, &z, &outlines, why);
    _snwprintf_s(folder, _countof(folder), _TRUNCATE, L"%s/%s", data, of->folder);
    for (int i = 0; i < text->dancer_count; i++) {
        readings[i] = (struct reading){ 0 };
        if (right) readings[i].is_there = open_dancer(folder, &text->dancers[i], &studio, &outlines, &readings[i]);
        else strcpy_s(readings[i].why, REASON_ROOM, why);
    }
    array_free(&outlines);
    npz_close(&z);
}

void readings_close(struct reading *readings, int count)
{
    for (int i = 0; i < count; i++) {
        struct reading *r = &readings[i];
        for (int side = 0; side < SIDES; side++) { free(r->feet[side].speed); free(r->feet[side].x); free(r->feet[side].z); free(r->feet[side].ankle); }
        free(r->head);
        free(r->hidden);
        *r = (struct reading){ 0 };
    }
}
