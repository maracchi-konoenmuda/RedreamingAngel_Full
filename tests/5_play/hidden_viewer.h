/* hidden_viewer.h: what the viewer's tests share: running it hidden by a script, and reading what it wrote.
 * In:     a script, and a made-up data folder
 * Out:    the text the viewer wrote, and its pictures
 * Every run must also be free of messages from Direct3D's debug layer. */
#pragma once
#include "made_up_dance.h"
#include "made_up_video.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const DWORD LONGEST_RUN = 120000;    /* ms; a run takes a second, so this one hangs */
static int passed, failed;
static char shown[1 << 22];         /* what the last run wrote in shown.txt: 4 MB, as test_swing.c has it write some 30 lines of 100 letters for each of up to 1000 pictures */
static wchar_t place[MAX_PATH];    /* the folder of the last run */

static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s\n", what); }
}

static int finish(void)
{
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}

/* Another dance than that of the data folder; without either, the viewer plays its own. */
static const wchar_t *dance_file;

/* Another copy of the viewer than that in build/. */
static const wchar_t *viewer = L"build\\RedreamingAngel.exe";

/* Where the viewer is started from; without it, from the repo's folder. */
static const wchar_t *started_in;

/* The timeline lies along the lower edge of every picture: pixels, on an ordinary screen and up to 1080 pixels high. */
enum { TIMELINE = 94 };

/* Runs the viewer in build/tests/<name>/ and gives back its exit code. */
static int run_viewer(const char *name, const wchar_t *data, const char *script)
{
    wchar_t path[MAX_PATH], command[8 * MAX_PATH];
    swprintf_s(place, MAX_PATH, L"build\\tests\\%hs", name);
    CreateDirectoryW(place, NULL);

    swprintf_s(path, MAX_PATH, L"%s\\script.txt", place);
    FILE *file = _wfopen(path, L"wb");
    if (!file) { check(0, "the script can be written"); return -1; }
    fputs(script, file);
    fclose(file);
    swprintf_s(path, MAX_PATH, L"%s\\shown.txt", place);
    file = _wfopen(path, L"wb");    /* emptied and not deleted: a test may close the folder to new files */
    if (file) fclose(file);

    wchar_t here[MAX_PATH] = L"";
    if (started_in) {    /* then every path has to be a whole one */
        GetCurrentDirectoryW(MAX_PATH, here);
        wcscat_s(here, MAX_PATH, L"\\");
    }
    swprintf_s(command, _countof(command), L"\"%s%s\" --hidden \"%s%s\\script.txt\" --out \"%s%s\" --data \"%s%s\"",
               here, viewer, here, place, here, place, here, data);
    swprintf_s(path, MAX_PATH, L"%s\\dance.txt", data);
    const wchar_t *dance = dance_file ? dance_file : GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES ? path : NULL;
    if (dance) {
        size_t used = wcslen(command);
        swprintf_s(command + used, _countof(command) - used, L" --dance \"%s\"", dance);
    }
    swprintf_s(path, MAX_PATH, L"%s\\shown.txt", place);
    STARTUPINFOW how = { .cb = sizeof how };
    PROCESS_INFORMATION made;
    if (!CreateProcessW(NULL, command, NULL, NULL, FALSE, 0, NULL, started_in, &how, &made)) {
        check(0, "the viewer starts");
        return -1;
    }
    DWORD code = 1;
    if (WaitForSingleObject(made.hProcess, LONGEST_RUN) != WAIT_OBJECT_0) {
        check(0, "the viewer ends by itself");
        TerminateProcess(made.hProcess, 1);
    } else GetExitCodeProcess(made.hProcess, &code);
    CloseHandle(made.hThread);
    CloseHandle(made.hProcess);

    shown[0] = 0;
    file = _wfopen(path, L"r");
    if (file) {
        shown[fread(shown, 1, sizeof shown - 1, file)] = 0;
        fclose(file);
    }
    return (int)code;
}

/* Whether show leaves the rehearsal video beside the dance. If not, F5 hides it before anything else, and the dance fills the window. */
static int with_video;

/* A run that has to go well. */
static void show(const char *name, const wchar_t *data, const char *script)
{
    static char hiding[1 << 20];
    sprintf_s(hiding, sizeof hiding, "%s%s", with_video ? "" : "0 key F5\n", script);
    int code = run_viewer(name, data, hiding);
    int clean = code == 0 && strstr(shown, "debug layer on\n") && strstr(shown, "direct3d messages 0\n");
    check(clean, "the run ends well, watched by Direct3D's debug layer, without a message");
    if (!clean) printf("%s ended with %d and wrote:\n%s\n", name, code, shown);
}

/* Where such words stand in shown.txt the nth time, counted from 0; NULL if they do not. */
static const char *nth_shown(const char *words, int nth)
{
    const char *at = strstr(shown, words);
    while (at && nth--) at = strstr(at + 1, words);
    return at;
}

/* How many samples each pixel of the ray-traced stage's picture had then; -1 on the plain floor. */
static int samples_written(int nth)
{
    int n = -1;
    const char *view = nth_shown("\nview ", nth);
    if (view) sscanf(view, "\nview ray-traced stage, %d samples", &n);
    return n;
}

/* The camera as written the nth time, counted from 0. */
struct seen_camera { double eye[3], target[3], view; };
static struct seen_camera camera_written(int nth)
{
    struct seen_camera c = { 0 };
    const char *at = nth_shown("camera eye ", nth);
    int read = at ? sscanf(at, "camera eye %lf %lf %lf target %lf %lf %lf view %lf",
        &c.eye[0], &c.eye[1], &c.eye[2], &c.target[0], &c.target[1], &c.target[2], &c.view) : 0;
    check(read == 7, "the camera is written down");
    return c;
}

struct picture { int width, height; unsigned char *pixels; };   /* blue, green, red; top row first */

static struct picture open_picture(const char *name)
{
    struct picture p = { 0 };
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%hs.bmp", place, name);
    FILE *file = _wfopen(path, L"rb");
    BITMAPFILEHEADER start;
    BITMAPINFOHEADER info;
    if (file && fread(&start, sizeof start, 1, file) && fread(&info, sizeof info, 1, file)
        && info.biBitCount == 24 && info.biHeight > 0) {
        int row = (info.biWidth * 3 + 3) & ~3;
        p.pixels = calloc((size_t)info.biHeight, (size_t)row);
        fseek(file, (long)start.bfOffBits, SEEK_SET);
        for (int y = info.biHeight - 1; p.pixels && y >= 0; y--) {
            unsigned char padded[4];
            if (fread(p.pixels + (size_t)y * info.biWidth * 3, 3, (size_t)info.biWidth, file) != (size_t)info.biWidth) break;
            fread(padded, 1, (size_t)(row - info.biWidth * 3), file);
        }
        p.width = info.biWidth;
        p.height = info.biHeight;
    }
    if (file) fclose(file);
    check(p.pixels != NULL, "the picture can be read");
    if (!p.pixels) { finish(); exit(1); }
    return p;
}

static const unsigned char *pixel(const struct picture *p, int x, int y)
{
    return p->pixels + ((size_t)y * p->width + x) * 3;
}

/* Where the dance is while the video is shown. */
static struct picture right_half(const struct picture *p)
{
    struct picture half = { p->width / 2, p->height, malloc((size_t)(p->width / 2) * p->height * 3) };
    for (int y = 0; half.pixels && y < p->height; y++) memcpy(half.pixels + (size_t)y * half.width * 3, pixel(p, half.width, y), (size_t)half.width * 3);
    return half;
}

/* Where a place on the stage lies in the picture, in pixels. Worked out here anew, not as the program does it. */
static void project(const struct picture *p, const struct seen_camera *c, const double at[3], double *right, double *down)
{
    double f[3], length = 0;
    for (int i = 0; i < 3; i++) { f[i] = c->target[i] - c->eye[i]; length += f[i] * f[i]; }
    for (int i = 0; i < 3; i++) f[i] /= sqrt(length);
    double level = sqrt(f[0] * f[0] + f[2] * f[2]), r[3] = { f[2] / level, 0, -f[0] / level };
    double u[3] = { f[1] * r[2] - f[2] * r[1], f[2] * r[0] - f[0] * r[2], f[0] * r[1] - f[1] * r[0] };
    double away = 0, across = 0, up = 0;
    for (int i = 0; i < 3; i++) { double d = at[i] - c->eye[i]; away += d * f[i]; across += d * r[i]; up += d * u[i]; }
    double pixels = p->height / (2 * tan(c->view * 3.14159265358979 / 360) * away);
    *right = p->width / 2.0 + across * pixels;
    *down = p->height / 2.0 - up * pixels;
}

static int same_picture(const struct picture *a, const struct picture *b)
{
    return a->width == b->width && a->height == b->height
        && !memcmp(a->pixels, b->pixels, (size_t)a->width * a->height * 3);
}

/* Written out again here on purpose, so that a name lost from the program is noticed.
 * A data folder in which every file is there: the three, their dance, the song and a tiny video are made up, the others empty.
 * They cannot be seen in it, so that a test sees the stage alone; write_character gives one who can. */
static const wchar_t *const PRIVATE_FILES[] = {
    L"1_source\\song.wav", L"1_source\\rehearsal.mp4",
    L"6_characters_and_dance\\Eldreda.character", L"19_build_1_by_the_dancers\\Eldreda.dance", L"6_characters_and_dance\\Eldreda.Moonlit.outfit", L"19_build_1_by_the_dancers\\Eldreda.Moonlit.dance",
    L"13_black_clothes\\Eldreda.Black.outfit",
    L"6_characters_and_dance\\Lindverne.character", L"19_build_1_by_the_dancers\\Lindverne.dance", L"6_characters_and_dance\\Lindverne.Moonlit.outfit", L"19_build_1_by_the_dancers\\Lindverne.Moonlit.dance",
    L"6_characters_and_dance\\Dracaene.character", L"19_build_1_by_the_dancers\\Dracaene.dance", L"6_characters_and_dance\\Dracaene.Moonlit.outfit", L"19_build_1_by_the_dancers\\Dracaene.Moonlit.dance",
};
enum { PRIVATE_COUNT = sizeof PRIVATE_FILES / sizeof *PRIVATE_FILES };

static const wchar_t REHEARSAL[] = L"1_source\\rehearsal.mp4";

static const wchar_t *made_up_data(const char *name)
{
    static wchar_t folder[MAX_PATH];
    wchar_t path[MAX_PATH];
    swprintf_s(folder, MAX_PATH, L"build\\tests\\%hs-data", name);
    CreateDirectoryW(folder, NULL);
    for (int i = 0; i < PRIVATE_COUNT; i++) {
        swprintf_s(path, MAX_PATH, L"%s\\%.*s", folder, (int)(wcschr(PRIVATE_FILES[i], L'\\') - PRIVATE_FILES[i]), PRIVATE_FILES[i]);
        CreateDirectoryW(path, NULL);
        swprintf_s(path, MAX_PATH, L"%s\\%s", folder, PRIVATE_FILES[i]);
        FILE *file = _wfopen(path, L"wb");
        if (file) fclose(file);
    }
    for (int who = 0; who < THREE; who++) write_character(folder, who, 0, NO_FAULT);
    write_dance(folder);
    write_song(folder, 0);
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, REHEARSAL);
    write_a_video(path, &(struct made_up_video){ .width = 128, .height = 72, .frames = 20, .rate = 60 });
    return folder;
}
