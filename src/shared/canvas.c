/* canvas.c: draws lines, rings and words into a picture in memory, and saves it as a .png.
 * In:     its size, or the bytes of a picture of the video
 * Out:    a .png
 * Test:   tests/6_check/test_place.c */
#include "canvas.h"
#include "memory.h"
#include "png.h"
#include <windows.h>
#include <math.h>

#pragma comment(lib, "gdi32.lib")

enum { BYTES = 4, WORDS_ROOM = 512 };    /* of a pixel; letters */

void canvas_open(int wide, int high, struct color paper, struct canvas *c)
{
    BITMAPINFO how = { .bmiHeader = { .biSize = sizeof how.bmiHeader, .biWidth = wide, .biHeight = -high, .biPlanes = 1, .biBitCount = 8 * BYTES, .biCompression = BI_RGB } };
    void *pixels = NULL;
    *c = (struct canvas){ .wide = wide, .high = high, .screen = CreateCompatibleDC(NULL) };
    c->bitmap = CreateDIBSection(c->screen, &how, DIB_RGB_COLORS, &pixels, NULL, 0);
    if (!c->screen || !c->bitmap) stop_for_memory();
    c->pixels = pixels;
    SelectObject(c->screen, c->bitmap);
    SetBkMode(c->screen, TRANSPARENT);
    for (int i = 0; i < wide * high; i++) { c->pixels[BYTES * i] = paper.red; c->pixels[BYTES * i + 1] = paper.green; c->pixels[BYTES * i + 2] = paper.blue; }
}

void canvas_close(struct canvas *c)
{
    DeleteDC(c->screen);
    DeleteObject(c->bitmap);
    *c = (struct canvas){ 0 };
}

bool canvas_save(const struct canvas *c, const wchar_t *path, char why[REASON_ROOM])
{
    HRESULT how = png_write(path, c->pixels, c->wide, c->high, (UINT)c->wide * BYTES);
    return SUCCEEDED(how) || refuse(why, "%ls cannot be written (Windows calls the reason %08lX).", path, how);
}

void canvas_darken(struct canvas *c, int first_row, int rows, double light)
{
    uint8_t *at = c->pixels + (size_t)first_row * c->wide * BYTES;
    for (size_t i = 0; i < (size_t)rows * c->wide * BYTES; i++) at[i] = (uint8_t)(at[i] * light + 0.5);
}

static void blend(uint8_t *pixel, struct color color, double much)
{
    const uint8_t to[3] = { color.red, color.green, color.blue };
    for (int k = 0; k < 3; k++) pixel[k] = (uint8_t)(pixel[k] + (to[k] - pixel[k]) * much + 0.5);
}

/* All that is within half its width of the line, and even at its edges. radius: how far from the line that is measured from, for a ring. */
static void draw(struct canvas *c, const double a[2], const double b[2], double radius, double half, struct color color)
{
    double along[2] = { b[0] - a[0], b[1] - a[1] }, length = along[0] * along[0] + along[1] * along[1], out = radius + half + 1;
    int left = (int)fmax(0, fmin(a[0], b[0]) - out), right = (int)fmin(c->wide - 1, fmax(a[0], b[0]) + out);
    int top = (int)fmax(0, fmin(a[1], b[1]) - out), bottom = (int)fmin(c->high - 1, fmax(a[1], b[1]) + out);
    for (int y = top; y <= bottom; y++)
        for (int x = left; x <= right; x++) {
            double t = length > 0 ? fmin(fmax(((x - a[0]) * along[0] + (y - a[1]) * along[1]) / length, 0), 1) : 0;
            double within = half + 0.5 - fabs(hypot(x - a[0] - t * along[0], y - a[1] - t * along[1]) - radius);
            if (within > 0) blend(c->pixels + ((size_t)y * c->wide + x) * BYTES, color, fmin(within, 1));
        }
}

void canvas_line(struct canvas *c, const double from[2], const double to[2], double wide, struct color color) { draw(c, from, to, 0, wide / 2, color); }
void canvas_ring(struct canvas *c, const double middle[2], double radius, double wide, struct color color) { draw(c, middle, middle, radius, wide / 2, color); }

void canvas_arrow(struct canvas *c, const double from[2], const double to[2], double wide, struct color color)
{
    static const double HEAD = 4;    /* so many times as long as the line is wide */
    double way[2] = { to[0] - from[0], to[1] - from[1] }, by = HEAD * wide / fmax(hypot(way[0], way[1]), 1);
    canvas_line(c, from, to, wide, color);
    for (int side = -1; side <= 1; side += 2) canvas_line(c, to, (double[]){ to[0] - by * (way[0] + side * 0.6 * way[1]), to[1] - by * (way[1] - side * 0.6 * way[0]) }, wide, color);
}

void canvas_words(struct canvas *c, double x, double y, int high, enum stands stands, struct color color, const char *words)
{
    wchar_t wide[WORDS_ROOM];
    HFONT font = CreateFontW(-high, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, FIXED_PITCH, L"Consolas");
    HGDIOBJ before = SelectObject(c->screen, font);
    SIZE size = { 0 };
    int letters = MultiByteToWideChar(CP_UTF8, 0, words, -1, wide, WORDS_ROOM) - 1;
    if (letters > 0) {
        GetTextExtentPoint32W(c->screen, wide, letters, &size);
        SetTextColor(c->screen, RGB(color.blue, color.green, color.red));    /* Windows takes our red for its blue */
        TextOutW(c->screen, (int)lrint(stands == ROUND_THERE ? x - size.cx / 2.0 : x), (int)lrint(y - size.cy / 2.0), wide, letters);
        GdiFlush();
    }
    SelectObject(c->screen, before);
    DeleteObject(font);
}
