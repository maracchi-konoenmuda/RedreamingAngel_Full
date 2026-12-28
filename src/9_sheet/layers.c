/* layers.c: makes the layers of the sheet from the rows: the backdrop, and one figure on each, all as large as the sheet.
 * In:     the pictures of the figures on black and on white
 * Out:    the layers with color and cover; how high each figure is; and whether they give, laid over each other, what is drawn in one go
 * Test:   tests/9_sheet/test_sheet.c */
#include "layers.h"
#include "memory.h"
#include "on_pixels.h"
#include "png.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const uint8_t PAPER[3] = { 236, 237, 240 }, BOARD[3] = { 225, 227, 232 }, LINE[3] = { 206, 209, 216 }, FLOOR[3] = { 128, 133, 145 };
static const float LINES_EVERY = 0.5f;       /* m, up and aside from the middle of each row */
enum { FLOOR_THICK = 3, LINE_THICK = 2 };    /* pixels */
enum { MOST_OFF = 1 };                       /* level: what rounding to whole ones can do. More, and there is a shadow or a rest of somebody else */
enum { SEEN = 128 };                         /* of 255; how much of a pixel the top of a figure covers at least */
static const size_t CANVAS = (size_t)CANVAS_WIDE * CANVAS_HIGH;

static void fill(rgba *canvas, int left, int top, int right, int bottom, const uint8_t color[3])
{
    for (int y = top; y < bottom; y++) for (int x = left; x < right; x++) { uint8_t *p = canvas[(size_t)y * CANVAS_WIDE + x]; memcpy(p, color, 3); p[3] = 255; }
}

/* Nobody stands before it and nothing throws a shadow on it, so nothing of it is ever missing. */
static rgba *make_backdrop(void)
{
    rgba *canvas = room_for(CANVAS, sizeof *canvas);
    fill(canvas, 0, 0, CANVAS_WIDE, CANVAS_HIGH, PAPER);
    for (int i = 0; i < BANDS; i++) {
        const struct band *b = &SHEET_BANDS[i];
        const int right = b->left + BAND_WIDE(b->scale), bottom = b->top + BAND_HIGH(b->scale), floor = floor_of(b), middle = (b->left + right) / 2, step = (int)(LINES_EVERY * (float)b->scale + 0.5f);
        fill(canvas, b->left, b->top, right, bottom, BOARD);
        for (int y = floor - step; y > b->top; y -= step) fill(canvas, b->left, y - LINE_THICK / 2, right, y + LINE_THICK / 2, LINE);
        for (int x = middle % step; x < right; x += step) if (x > b->left) fill(canvas, x - LINE_THICK / 2, b->top, x + LINE_THICK / 2, bottom, LINE);
        fill(canvas, b->left, floor, right, floor + FLOOR_THICK, FLOOR);
    }
    return canvas;
}

static float height_in(const rgba *of_band, const struct band *b)
{
    const int wide = BAND_WIDE(b->scale), high = BAND_HIGH(b->scale);
    for (int y = 0; y < high; y++) for (int x = 0; x < wide; x++) if (of_band[(size_t)y * wide + x][3] >= SEEN) return (float)(floor_of(b) - b->top - y) / (float)b->scale;
    return 0;
}

/* Over the grey on which all stood together, the layers have to give that same picture. */
static void hold_against(const rgba *together, rgba *const *alone, int figures, int pixels, struct layers *l)
{
    int *apart = room_for((size_t)pixels, sizeof *apart), at;
    #pragma omp parallel for
    for (at = 0; at < pixels; at++) for (int k = 0; k < 3; k++) {
        int seen = GREY;
        for (int i = 0; i < figures; i++) seen = laid_over_by(seen, alone[i][at][k], alone[i][at][3]);
        apart[at] = max(apart[at], abs(seen - together[at][k]));
    }
    for (at = 0; at < pixels; at++) { l->off += apart[at] > 0; l->most_off = max(l->most_off, apart[at]); }
    free(apart);
}

bool layers_make(const struct row_pictures *rows, int figures, struct layers *to, char why[REASON_ROOM])
{
    *to = (struct layers){ .count = figures, .backdrop = make_backdrop() };
    for (int i = 0; i < figures; i++) to->figures[i] = room_for(CANVAS, sizeof(rgba));
    for (int k = 0; k < BANDS; k++) {
        const struct band *b = &SHEET_BANDS[k];
        const int wide = BAND_WIDE(b->scale), high = BAND_HIGH(b->scale);
        rgba *alone[SHEET_PLACES] = { 0 };
        for (int i = 0; i < figures; i++) {
            alone[i] = room_for((size_t)wide * high, sizeof *alone[i]);
            cover_of((const rgba *)rows->alone[i][k][ON_BLACK], (const rgba *)rows->alone[i][k][ON_WHITE], (size_t)wide * high, alone[i]);
            for (int y = 0; y < high; y++) memcpy(to->figures[i][(size_t)(b->top + y) * CANVAS_WIDE + b->left], alone[i][(size_t)y * wide], (size_t)wide * sizeof *alone[i]);
            if (!k) to->heights[i] = height_in((const rgba *)alone[i], b);
        }
        hold_against((const rgba *)rows->together[k], alone, figures, wide * high, to);
        for (int i = 0; i < figures; i++) free(alone[i]);
    }
    for (int i = 0; i < figures; i++) if (!(to->heights[i] > 0)) return refuse(why, "Nobody is seen in place %d from the left. If a file of hers is missing, the review room says so.", i + 1);
    return to->most_off <= MOST_OFF || refuse(why, "Laid over each other the layers are not what is drawn in one go: they are off by up to %d levels. Two of them may stand so near that one throws a shadow on the other.", to->most_off);
}

/* Packing one of them takes a second, so each is packed on a core of its own. */
bool layers_keep(const struct layers *l, const wchar_t *folder, const wchar_t names[SHEET_PLACES][PATH_ROOM], char why[REASON_ROOM])
{
    rgba *all = room_for(CANVAS, sizeof *all);
    struct { const wchar_t *name; const rgba *canvas; bool with_cover; HRESULT how; } files[2 + SHEET_PLACES] = { { BACKDROP_NAME, (const rgba *)l->backdrop }, { TOGETHER_NAME, (const rgba *)all } };
    const int count = 2 + l->count;
    int at, n;
    memcpy(all, l->backdrop, CANVAS * sizeof *all);
    for (int i = 0; i < l->count; i++) {
        #pragma omp parallel for
        for (at = 0; at < CANVAS_WIDE * CANVAS_HIGH; at++) if (l->figures[i][at][3]) for (int k = 0; k < 3; k++) all[at][k] = laid_over_by(all[at][k], l->figures[i][at][k], l->figures[i][at][3]);
        files[2 + i].name = names[i];
        files[2 + i].canvas = (const rgba *)l->figures[i];
        files[2 + i].with_cover = true;
    }
    #pragma omp parallel for schedule(dynamic)
    for (n = 0; n < count; n++) {
        wchar_t path[PATH_ROOM];
        files[n].how = _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s\\%s", folder, files[n].name) < 0 ? E_INVALIDARG
                     : (files[n].with_cover ? png_write_layer : png_write)(path, (const uint8_t *)files[n].canvas, CANVAS_WIDE, CANVAS_HIGH, CANVAS_WIDE * sizeof(rgba));
    }
    free(all);
    for (int i = 0; i < count; i++) if (FAILED(files[i].how)) return refuse(why, "%ls\\%ls cannot be written (0x%08lx).", folder, files[i].name, (unsigned long)files[i].how);
    return true;
}

void layers_free(struct layers *l)
{
    free(l->backdrop);
    for (int i = 0; i < SHEET_PLACES; i++) free(l->figures[i]);
    *l = (struct layers){ 0 };
}
