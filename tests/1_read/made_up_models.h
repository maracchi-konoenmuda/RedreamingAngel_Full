/* made_up_models.h: stands in for ffmpeg, SAM 3.1 and GEM-X, so that reading a section is tested without the models, the video or a graphics card.
 * The test copies its own program to where src/1_read looks for theirs, and that copy knows by its name whom it plays.
 * In:     what src/1_read gives them; MADE_UP_FAULT and MADE_UP_NOTES in the environment
 * Out:    what they would write, of two dancers who are made up; a line in the notes for each call */
#pragma once
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { WIDE = 960, HIGH = 540, PICTURE = 1920 * 1080 * 3, NAME = 64, VIDEO_FRAMES = 400 };
enum { ADA, BEA, REFLECTION, PEOPLE };
enum { HIDDEN_FROM = 176, HIDDEN_TO = 183, APART_FROM = 200, APART_TO = 205 };    /* frames of the video: Bea is hidden; the three ways do not agree on Ada */
enum { FOUND_AGAIN = 190 };                                                       /* from here on Ada is counted as somebody else */
static const double FOCAL = 1000, MIDDLE_X = 950, MIDDLE_Y = 540;

static const char *const JOINTS[] = { "Hips", "Spine1", "Spine2", "Chest", "Neck1", "Neck2", "Head", "HeadEnd",
    "LeftShoulder", "LeftArm", "LeftForeArm", "LeftHand", "LeftHandIndex1", "LeftHandIndexEnd", "RightShoulder", "RightArm", "RightForeArm", "RightHand", "RightHandIndex1", "RightHandIndexEnd" };
enum { JOINT_COUNT = sizeof JOINTS / sizeof *JOINTS, LEFT_ARM = 9, RIGHT_ARM = 15, HEAD = 6, LEFT_FOREARM = 10, LEFT_HAND = 11 };
static const int PARENTS[JOINT_COUNT] = { -1, 0, 1, 2, 3, 4, 5, 6, 3, 8, 9, 10, 11, 12, 3, 14, 15, 16, 17, 18 };
static const float BONES[JOINT_COUNT][3] = { { 0, -1, 0 }, { 0, -.1f, 0 }, { 0, -.1f, 0 }, { 0, -.1f, 0 }, { 0, -.1f, 0 }, { 0, -.05f, 0 }, { 0, -.05f, 0 }, { 0, -.2f, 0 },
    { .05f, -.05f, 0 }, { .1f, 0, 0 }, { .25f, 0, 0 }, { .25f, 0, 0 }, { .08f, 0, 0 }, { .08f, 0, 0 }, { -.05f, -.05f, 0 }, { -.1f, 0, 0 }, { -.25f, 0, 0 }, { -.25f, 0, 0 }, { -.08f, 0, 0 }, { -.08f, 0, 0 } };

/* Where the hips truly are. Each lies in the middle of her outline, so that joints and outlines belong together. */
static void true_hips(int who, double hips[3])
{
    hips[2] = who == ADA ? 4 : 5;
    hips[0] = ((who == ADA ? 660 : 1060) - MIDDLE_X) / FOCAL * hips[2];
    hips[1] = (500 - MIDDLE_Y) / FOCAL * hips[2];
}
/* How far the left arm is raised, about the axis that points away: it swings, and only the left one does. */
static double true_arm(int who, int frame) { return -0.6 + 0.4 * sin(frame * 0.1 + who); }

struct rectangle { int left, top, right, bottom; };
static struct rectangle outline_at(int who, int frame)
{
    static const struct rectangle ALL[PEOPLE] = { { 300, 150, 360, 350 }, { 500, 150, 560, 350 }, { 60, 150, 90, 350 } };
    struct rectangle r = ALL[who];
    if (who == BEA && frame >= HIDDEN_FROM && frame <= HIDDEN_TO) r.right = r.left + 12;    /* a fifth of her */
    return r;
}

static const wchar_t *after(int count, wchar_t **words, const wchar_t *option)
{
    for (int i = 1; i + 1 < count; i++) if (!wcscmp(words[i], option)) return words[i + 1];
    return L"";
}
static int fault_is(const char *name)
{
    char fault[64] = { 0 };
    GetEnvironmentVariableA("MADE_UP_FAULT", fault, sizeof fault);
    return !strcmp(fault, name);
}
static void note(const char *format, const wchar_t *what, int number)
{
    wchar_t path[MAX_PATH];
    GetEnvironmentVariableW(L"MADE_UP_NOTES", path, MAX_PATH);
    FILE *file = _wfopen(path, L"ab");
    if (!file) exit(9);
    fprintf(file, format, what, number);
    fputc('\n', file);
    fclose(file);
}

static uint32_t sum_of(const uint8_t *bytes, size_t size)    /* CRC-32, written again here on purpose */
{
    uint32_t sum = ~0u;
    for (size_t i = 0; i < size; i++) {
        sum ^= bytes[i];
        for (int bit = 0; bit < 8; bit++) sum = sum >> 1 ^ (sum & 1 ? 0xEDB88320u : 0);
    }
    return ~sum;
}

static uint8_t made[1 << 24];
static size_t used;
static void add(const void *from, size_t size) { if (used + size > sizeof made) exit(9); memcpy(made + used, from, size); used += size; }
static void add_number(int32_t number) { add(&number, sizeof number); }
static void begin_file(void) { used = 20; }
static void write_made(const wchar_t *path, const char mark[9], int cut)
{
    uint32_t head[3] = { 1, (uint32_t)used, sum_of(made + 20, used - 20) };
    memcpy(made, mark, 8);
    memcpy(made + 8, head, sizeof head);
    FILE *file = _wfopen(path, L"wb");
    if (!file || fwrite(made, 1, used - cut, file) != used - cut || fclose(file)) exit(9);
}

static void add_outline(struct rectangle r)
{
    int rows = r.bottom - r.top, wide = r.right - r.left;
    add_number(2 * rows + 1);
    add_number(r.top * WIDE + r.left);
    for (int y = 0; y < rows; y++) {
        add_number(wide);
        add_number(y + 1 < rows ? WIDE - wide : (HIGH - r.bottom) * WIDE + WIDE - r.right);
    }
}

/* A picture is no more than the number of its frame in the video. */
static int number_in(const wchar_t *folder, int picture)
{
    wchar_t path[MAX_PATH];
    int number = -1;
    swprintf_s(path, MAX_PATH, L"%s\\%05d.jpg", folder, picture);
    FILE *file = _wfopen(path, L"r");
    if (!file) return -1;
    if (fscanf(file, "%d", &number) != 1) number = -1;
    fclose(file);
    return number;
}

static int play_people(const wchar_t *pictures, const wchar_t *out)
{
    int count = 0, frame;
    begin_file();
    add_number(0);
    for (int p = 0; (frame = number_in(pictures, p)) >= 0; p++)
        for (int who = 0; who < PEOPLE; who++, count++) {
            add_number(who == ADA && frame >= FOUND_AGAIN ? 7 : who);
            add_number(p);
            add_outline(outline_at(who, frame));
        }
    memcpy(made + 20, &count, sizeof count);
    note("people %ls %d", L"", count / PEOPLE);
    write_made(out, "SUN PEOP", fault_is("people cut off") ? 100 : 0);
    return 0;
}

static void turn(const double t[4], const double v[3], double to[3])    /* by a quaternion x, y, z, w */
{
    double c[3] = { t[1] * v[2] - t[2] * v[1] + t[3] * v[0], t[2] * v[0] - t[0] * v[2] + t[3] * v[1], t[0] * v[1] - t[1] * v[0] + t[3] * v[2] };
    double d[3] = { t[1] * c[2] - t[2] * c[1], t[2] * c[0] - t[0] * c[2], t[0] * c[1] - t[1] * c[0] };
    for (int i = 0; i < 3; i++) to[i] = v[i] + 2 * d[i];
}

/* How each way is wrong, in its own manner: the arm by so much, and the hips by so much too far away along their line of sight. */
enum { FILMED, MIRROR, CROP };
static double arm_off;    /* what a test adds to the arm */
static const double ARM_OFF[3] = { 0.06, -0.02, -0.04 }, FARTHER[3] = { 1, 1.01, 1.05 };

/* Only the left arm turns, about one axis; so all that hangs on it has the same turn. */
static void pose_of(int who, int frame, int way, double places[][3], double turns[][4])
{
    double arm = true_arm(who, frame) + ARM_OFF[way] + arm_off, hips[3];
    if (who == ADA && way == CROP && frame >= APART_FROM && frame <= APART_TO) arm += 2;
    true_hips(who, hips);
    for (int i = 0; i < 3; i++) places[0][i] = hips[i] * FARTHER[way];
    for (int j = 0; j < JOINT_COUNT; j++) {
        int of_arm = j >= LEFT_ARM && j < LEFT_ARM + 5;
        double t[4] = { 0, 0, of_arm ? sin(arm / 2) : 0, of_arm ? cos(arm / 2) : 1 };
        memcpy(turns[j], t, sizeof t);
        if (!j) continue;
        double bone[3] = { BONES[j][0], BONES[j][1], BONES[j][2] }, there[3];
        turn(turns[PARENTS[j]], bone, there);
        for (int i = 0; i < 3; i++) places[j][i] = places[PARENTS[j]][i] + there[i];
    }
}

static int other_side(int j) { return j < 8 ? j : j < 14 ? j + 6 : j - 6; }

static int play_body(const wchar_t *pictures, const wchar_t *task, const wchar_t *out)
{
    static uint8_t bytes[1 << 24];
    static float places[VIDEO_FRAMES][JOINT_COUNT][3], against[VIDEO_FRAMES][JOINT_COUNT][3], points[VIDEO_FRAMES][JOINT_COUNT][3], still[JOINT_COUNT][3];
    FILE *file = _wfopen(task, L"rb");
    size_t size = file ? fread(bytes, 1, sizeof bytes, file) : 0;
    if (file) fclose(file);
    if (size < 44 || memcmp(bytes, "SUN TASK", 8) || sum_of(bytes + 20, size - 20) != *(uint32_t *)(bytes + 16)) return 8;
    int frames = *(int *)(bytes + 20), mirrored = *(int *)(bytes + 24);
    const float *lens = (const float *)(bytes + 28), *box = (const float *)(bytes + 44);
    int way = mirrored ? MIRROR : lens[3] > 1 ? CROP : FILMED;
    double middle = (box[0] + box[2]) / 2;
    int who = fabs((mirrored ? 1920 - middle : middle) - 660) < 100 ? ADA : BEA;
    if (lens[0] != (float)FOCAL || lens[1] != (float)(mirrored ? 1919 - MIDDLE_X : MIDDLE_X)) return 8;
    note("body %ls of %d", task, who * 3 + way);
    memset(against, 0, sizeof against);
    for (int f = 0; f < frames; f++) {
        double place[JOINT_COUNT][3], turns[JOINT_COUNT][4];
        pose_of(who, number_in(pictures, f), way, place, turns);
        for (int j = 0; j < JOINT_COUNT; j++) {
            int to = mirrored ? other_side(j) : j;
            double angle = j == LEFT_ARM ? 2 * atan2(turns[j][2], turns[j][3]) : 0;
            for (int i = 0; i < 3; i++) places[f][to][i] = (float)(mirrored && !i ? -place[j][i] : place[j][i]);
            if (angle) against[f][to][2] = (float)(mirrored ? -angle : angle);
            points[f][to][0] = (float)(lens[1] + FOCAL * places[f][to][0] / place[j][2]);
            points[f][to][1] = (float)(MIDDLE_Y + FOCAL * place[j][1] / place[j][2]);
            points[f][to][2] = 0.5f;
        }
    }
    begin_file();
    add_number(frames);
    add_number(JOINT_COUNT);
    for (int j = 0; j < JOINT_COUNT; j++) {
        char name[NAME] = { 0 };
        strcpy_s(name, NAME, JOINTS[j]);
        add(name, NAME);
        for (int i = 0; i < 3; i++) still[j][i] = BONES[j][i] + (j ? still[PARENTS[j]][i] : 0);
    }
    if (fault_is("turns that do not fit")) still[LEFT_HAND][0] += 0.05f;
    add(still, sizeof still);
    add(places, frames * sizeof *places);
    add(against, frames * sizeof *against);
    add(points, frames * sizeof *points);
    write_made(out, "SUN GEMX", 0);
    return 0;
}

static int play_ffmpeg(int count, wchar_t **words)
{
    const wchar_t *into = words[count - 1], *from = after(count, words, L"-i");
    int first = (int)floor(_wtof(after(count, words, L"-ss")) * 60 + 0.01), frames = _wtoi(after(count, words, L"-frames:v"));
    static uint8_t picture[PICTURE];
    if (!wcscmp(from, L"-")) {                              /* what is laid over the video: two pictures of it are kept */
        int all = 0;
        FILE *file = _wfopen(into, L"wb");
        _setmode(_fileno(stdin), _O_BINARY);
        while (fread(picture, 1, PICTURE, stdin) == PICTURE) {
            int frame = first + all++;
            if (file && (frame == HIDDEN_FROM - 20 || frame == HIDDEN_FROM + 2)) fwrite(picture, 1, PICTURE, file);
        }
        if (file) fclose(file);
        note("over %ls%d", L"", all);
        return 0;
    }
    note("pictures %ls %d", wcscmp(into, L"-") ? L"into files" : L"to be seen", frames);
    if (frames > VIDEO_FRAMES - first) frames = VIDEO_FRAMES - first;
    if (!wcscmp(into, L"-")) {
        memset(picture, 128, PICTURE);
        _setmode(_fileno(stdout), _O_BINARY);
        for (int i = 0; i < frames; i++) if (fwrite(picture, 1, PICTURE, stdout) != PICTURE) return 1;
        return 0;
    }
    for (int i = 0; i < frames; i++) {
        wchar_t path[MAX_PATH];
        swprintf_s(path, MAX_PATH, into, i);
        FILE *file = _wfopen(path, L"w");
        if (!file) return 1;
        fprintf(file, "%d", first + i);
        fclose(file);
        if (fault_is("pictures broken off") && i == 40) return 1;
    }
    return 0;
}

/* Plays its part if it was called by the name of another program; -1 if it is the test. */
static int play(int count, wchar_t **words)
{
    wchar_t own[MAX_PATH];
    GetModuleFileNameW(NULL, own, MAX_PATH);
    const wchar_t *name = wcsrchr(own, L'\\') + 1;
    if (!_wcsicmp(name, L"ffmpeg.exe")) return play_ffmpeg(count, words);
    if (_wcsicmp(name, L"python.exe")) return -1;
    if (count == 6 && !wcscmp(words[2], L"people")) return play_people(words[4], words[5]);
    if (count < 7 || wcscmp(words[2], L"bodies")) return 8;
    for (int i = 5; i + 1 < count; i += 2) {
        if (fault_is("bodies broken off") && i == 9) return 3;
        int code = play_body(words[4], words[i], words[i + 1]);
        if (code) return code;
    }
    return 0;
}
