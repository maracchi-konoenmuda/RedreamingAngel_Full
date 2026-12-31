/* outlines.c: reads where the dancers are in the pictures of the video, by outlines that SAM 2.1 drew before.
 * In:     a folder of .npz files; outlines.h says what is in them
 * Out:    of each frame the box round all dancers, and which spots of the picture they cover
 * Test:   tests/1_maps/test_make_maps.c */
#include "outlines.h"
#include "memory.h"
#include "npz.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SIDE = 256, DRAWN = SIDE * SIDE, DANCERS = 3, MOST_FILES = 256 };
/* The part of the picture that the outlines were drawn in: left, top, width, height in pixels. The files do not say it; the program that made them had these. */
static const double WINDOW_LEFT = 240, WINDOW_TOP = 40, WINDOW_WIDE = 1440, WINDOW_HIGH = 1024;
static const double NEARLY = -4;                             /* half of what the model says at a clear edge, below it: a rim that is blurred still counts as dancer */
enum { NEAR_BY = 3 };                                        /* spots, each way, round a dancer: shadows, and the soft edge that a depth map has */

static void box_of(const int8_t *drawn, bool *any, struct box *to)    /* drawn: of all dancers in one frame */
{
    int left = SIDE, right = -1, top = SIDE, bottom = -1;
    for (int d = 0; d < DANCERS; d++) for (int y = 0; y < SIDE; y++) for (int x = 0; x < SIDE; x++) {
        if (drawn[(size_t)d * DRAWN + (size_t)y * SIDE + x] <= 0) continue;
        left = min(left, x), right = max(right, x), top = min(top, y), bottom = max(bottom, y);
    }
    *any = right >= 0;
    if (*any) *to = (struct box){ WINDOW_LEFT + left * WINDOW_WIDE / SIDE, WINDOW_TOP + top * WINDOW_HIGH / SIDE, WINDOW_LEFT + (right + 1) * WINDOW_WIDE / SIDE, WINDOW_TOP + (bottom + 1) * WINDOW_HIGH / SIDE };
}

static double between(const int8_t *one, double x, double y)    /* x, y: in it, the middle of its first number at 0; beyond its edge it goes on as at the edge */
{
    const int x0 = (int)floor(x), y0 = (int)floor(y);
    const double to_x = x - x0, to_y = y - y0;
    const int l = min(max(x0, 0), SIDE - 1), r = min(max(x0 + 1, 0), SIDE - 1), t = min(max(y0, 0), SIDE - 1), b = min(max(y0 + 1, 0), SIDE - 1);
    return (one[t * SIDE + l] * (1 - to_x) + one[t * SIDE + r] * to_x) * (1 - to_y) + (one[b * SIDE + l] * (1 - to_x) + one[b * SIDE + r] * to_x) * to_y;
}
static void cover(const int8_t *drawn, bool to[SPOTS])
{
    for (int j = 0; j < SPOTS_HIGH; j++) for (int i = 0; i < SPOTS_WIDE; i++) {
        const double x = (i * SPOT + SPOT / 2 + 0.5 - WINDOW_LEFT) * SIDE / WINDOW_WIDE - 0.5, y = (j * SPOT + SPOT / 2 + 0.5 - WINDOW_TOP) * SIDE / WINDOW_HIGH - 0.5;
        if (x < -0.5 || y < -0.5 || x > SIDE - 0.5 || y > SIDE - 0.5) continue;
        bool is = false;
        for (int d = 0; d < DANCERS && !is; d++) is = between(drawn + (size_t)d * DRAWN, x, y) > NEARLY;
        if (!is) continue;
        for (int v = max(j - NEAR_BY, 0); v <= min(j + NEAR_BY, SPOTS_HIGH - 1); v++) for (int u = max(i - NEAR_BY, 0); u <= min(i + NEAR_BY, SPOTS_WIDE - 1); u++) to[v * SPOTS_WIDE + u] = true;
    }
}

static bool take_file(const wchar_t *path, struct outlines *o, char *why)
{
    struct npz file;
    struct array frames = { 0 }, drawn = { 0 };
    char because[REASON_ROOM];
    bool right = npz_open(path, &file, because) && npz_take(&file, "frames.npy", "<i8", 1, &frames, because) && npz_take(&file, "logits.npy", "|i1", 4, &drawn, because)
              && ((drawn.shape[0] == frames.shape[0] && drawn.shape[1] == DANCERS && drawn.shape[2] == SIDE && drawn.shape[3] == SIDE) || refuse(because, "its outlines are not %d of %d by %d for each frame.", DANCERS, SIDE, SIDE));
    for (size_t i = 0; right && i < frames.shape[0]; i++) {
        int64_t frame;
        memcpy(&frame, frames.bytes + i * sizeof frame, sizeof frame);
        const int64_t at = (frame - o->first) / EACH_FRAME;
        if (frame < o->first || (frame - o->first) % EACH_FRAME || at >= o->count) continue;
        const int8_t *of = (const int8_t *)drawn.bytes + i * DANCERS * DRAWN;
        box_of(of, &o->any[at], &o->boxes[at]);
        if (o->covered) cover(of, o->covered[at]);
        o->there[at] = true;
    }
    array_free(&frames);
    array_free(&drawn);
    npz_close(&file);
    return right || refuse(why, "%ls: %s", path, because);
}

bool outlines_open(const wchar_t *folder, int first, int last, bool with_spots, struct outlines *o, char why[REASON_ROOM])
{
    static wchar_t paths[MOST_FILES][MAX_PATH];
    wchar_t pattern[MAX_PATH];
    WIN32_FIND_DATAW found;
    int files = 0;
    *o = (struct outlines){ .first = first, .count = (last - first) / EACH_FRAME + 1 };
    if (_snwprintf_s(pattern, MAX_PATH, _TRUNCATE, L"%s\\*.npz", folder) < 0) return refuse(why, "the path of %ls is too long.", folder);
    HANDLE search = FindFirstFileW(pattern, &found);
    for (bool more = search != INVALID_HANDLE_VALUE; more && files < MOST_FILES; more = FindNextFileW(search, &found)) if (_snwprintf_s(paths[files], MAX_PATH, _TRUNCATE, L"%s\\%s", folder, found.cFileName) > 0) files++;
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    if (!files) return refuse(why, "there are no outlines in %ls.", folder);
    o->there = room_for(o->count, sizeof *o->there);
    o->any = room_for(o->count, sizeof *o->any);
    o->boxes = room_for(o->count, sizeof *o->boxes);
    if (with_spots) o->covered = room_for(o->count, sizeof *o->covered);
    bool right = true;
    int i;
#pragma omp parallel for schedule(dynamic)
    for (i = 0; i < files; i++) {
        char because[REASON_ROOM];
        if (take_file(paths[i], o, because)) continue;
#pragma omp critical
        right = refuse(why, "%s", because);
    }
    for (i = 0; right && i < o->count; i++) if (!o->there[i]) right = refuse(why, "no file in %ls has an outline of frame %d.", folder, first + i * EACH_FRAME);
    if (!right) outlines_free(o);
    return right;
}

void outlines_free(struct outlines *o)
{
    free(o->there);
    free(o->any);
    free(o->boxes);
    free(o->covered);
    *o = (struct outlines){ 0 };
}
