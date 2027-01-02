/* hall_pictures.c: reads the textures of the hall on several cores, and makes their smaller sizes.
 * In:     .png files
 * Out:    their pixels in all sizes, or in plain words why one cannot be used
 * Test:   tests/5_play/test_hall_files.c */
#include "hall_pictures.h"
#include "png.h"
#include <stdio.h>

enum { HANDS = 8 };                        /* cores; the dance may be playing meanwhile, and some 20 textures are not read quicker by more */
enum { LARGEST = 16384 };                  /* pixels to a side, as large as Direct3D takes one */

/* Each pixel of the next size is the mean of four. */
static void halve(const unsigned char *from, UINT wide, UINT high, unsigned char *to, UINT w, UINT h)
{
    for (UINT y = 0; y < h; y++) {
        const unsigned char *row = from + (size_t)min(2 * y, high - 1) * wide * 4, *next = from + (size_t)min(2 * y + 1, high - 1) * wide * 4;
        for (UINT x = 0; x < w; x++) {
            const size_t one = (size_t)min(2 * x, wide - 1) * 4, other = (size_t)min(2 * x + 1, wide - 1) * 4;
            for (int k = 0; k < 4; k++) *to++ = (unsigned char)((row[one + k] + row[other + k] + next[one + k] + next[other + k] + 2) / 4);
        }
    }
}

static bool read_one(struct hall_texture *t, const wchar_t *data, char why[REASON_ROOM])
{
    wchar_t path[2 * MAX_PATH];
    rgba *pixels = NULL;
    int wide = 0, high = 0;
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, t->name) < 0) return refuse(why, "%ls: its path is too long.", t->name);
    if (!png_read(path, &pixels, &wide, &high, why)) return refuse(why, "%ls: it cannot be read as a picture.", t->name);
    if (wide > LARGEST || high > LARGEST) { free(pixels); return refuse(why, "%ls: it is larger than %d pixels.", t->name, LARGEST); }
    size_t all = 0;
    t->sizes = 0;
    for (UINT w = (UINT)wide, h = (UINT)high;; w = max(w / 2, 1), h = max(h / 2, 1)) {
        all += (size_t)w * h * 4;
        t->sizes++;
        if (w == 1 && h == 1) break;
    }
    t->pixels = realloc(pixels, all);
    if (!t->pixels) { free(pixels); return refuse(why, "%ls: there is not enough memory for it.", t->name); }
    t->wide = (UINT)wide;
    t->high = (UINT)high;
    unsigned char *from = t->pixels;
    for (UINT w = t->wide, h = t->high; w > 1 || h > 1;) {
        unsigned char *to = from + (size_t)w * h * 4;
        const UINT half_w = max(w / 2, 1), half_h = max(h / 2, 1);
        halve(from, w, h, to, half_w, half_h);
        from = to; w = half_w; h = half_h;
    }
    return true;
}

bool hall_pictures_read(struct hall_texture *textures, int count, const wchar_t *data, char why[REASON_ROOM])
{
    bool all = true;
    int i;    /* OpenMP in C wants it declared before */
#pragma omp parallel for schedule(dynamic, 1) num_threads(HANDS)
    for (i = 0; i < count; i++) {
        char fault[REASON_ROOM];
        if (textures[i].pixels || read_one(&textures[i], data, fault)) continue;
#pragma omp critical
        if (all) { all = false; strcpy_s(why, REASON_ROOM, fault); }
    }
    return all;
}
