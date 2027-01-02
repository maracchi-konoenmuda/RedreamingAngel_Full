/* words.c: Windows draws the letters once; words.hlsl lays them over every picture.
 * In:     text, and how large its letters are to be
 * Out:    the panel, drawn into the picture
 * Test:   tests/5_play/test_start.c */
#include "words.h"
#include "layout.h"
#include "report.h"
#include "words_vs.h"
#include "words_ps.h"

enum { MOST_COLUMNS = 2 };                 /* the list of keys has as many */

static const double UNITS_HIGH = 1080;      /* pixels, as most screens have; a higher window gets larger letters, as one sits farther from it */

static ID3D12PipelineState *pipeline;

HFONT paper_font(int height)
{
    return CreateFontW(-height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
}

struct paper paper_open(HFONT font, int width, int height)
{
    struct paper p = { .width = width, .height = height, .dc = CreateCompatibleDC(NULL) };
    BITMAPINFO about = { .bmiHeader = { sizeof(BITMAPINFOHEADER), width, -height, 1, 32 } };
    p.bitmap = CreateDIBSection(p.dc, &about, DIB_RGB_COLORS, (void **)&p.pixels, NULL, 0);
    if (!p.bitmap) report_stop("Windows could not draw the letters.");
    p.old_bitmap = SelectObject(p.dc, p.bitmap);
    p.old_font = SelectObject(p.dc, font);
    SetTextColor(p.dc, RGB(255, 255, 255));
    SetBkMode(p.dc, TRANSPARENT);
    return p;
}

void paper_close(struct paper *p)
{
    if (!p->dc) return;
    SelectObject(p->dc, p->old_bitmap);
    SelectObject(p->dc, p->old_font);
    DeleteObject(p->bitmap);
    DeleteDC(p->dc);
    *p = (struct paper){ 0 };
}

void words_start(void) { pipeline = gpu_pipeline(words_vs, sizeof words_vs, words_ps, sizeof words_ps, GPU_ON_WINDOW | GPU_BLENDED); }
void words_stop(void) { ID3D12PipelineState_Release(pipeline); }

struct words words_create(const wchar_t *const columns[], int count, int letter_height, int edge)
{
    HFONT font = paper_font(letter_height);
    struct words w = { .width = edge, .edge = edge };
    RECT areas[MOST_COLUMNS] = { 0 };
    struct paper p = paper_open(font, 1, 1);    /* only to measure */
    for (int i = 0; i < count; i++) {
        DrawTextW(p.dc, columns[i], -1, &areas[i], DT_CALCRECT | DT_NOPREFIX);
        OffsetRect(&areas[i], w.width, edge);
        w.width = areas[i].right + edge;
        w.height = max(w.height, areas[i].bottom + edge);
    }
    paper_close(&p);

    p = paper_open(font, w.width, w.height);
    for (int i = 0; i < count; i++) DrawTextW(p.dc, columns[i], -1, &areas[i], DT_NOPREFIX);
    GdiFlush();
    size_t pixels = (size_t)w.width * w.height;
    for (size_t i = 0; i < pixels; i++) p.pixels[i] &= 0xFF;    /* white on black: any color tells the coverage */
    w.letters = gpu_buffer(p.pixels, pixels * sizeof *p.pixels);
    paper_close(&p);
    DeleteObject(font);
    return w;
}

struct window_size window_size_of(HWND window)
{
    RECT inside;
    GetClientRect(window, &inside);
    return (struct window_size){ inside.right, inside.bottom, report_hidden() ? USER_DEFAULT_SCREEN_DPI : GetDpiForWindow(window) };
}

double words_unit(struct window_size w) { return max(w.dots_per_inch / (double)USER_DEFAULT_SCREEN_DPI, w.height / UNITS_HIGH); }

struct words words_that_fit(const wchar_t *const columns[], int count, int letters, int smallest, int edge, struct window_size window, int height)
{
    double unit = words_unit(window);
    bool narrow = false;
    for (;; letters--) {
        struct words w = words_create(columns, count, (int)(letters * unit), (int)(edge * unit));
        if (w.edge + w.width <= window.width && w.edge + w.height <= height) return w;
        if (letters <= smallest && !narrow) { narrow = true; edge /= 2; letters++; }    /* as small once more, with half the edge */
        else if (letters <= smallest) return w;
        words_free(&w);
    }
}

void words_draw(const struct words *w, ID3D12GraphicsCommandList *list, int width, int height)
{
    if (!w->letters) return;
    struct panel_values values = {
        .corner = { (float)w->edge, (float)w->edge }, .size = { (float)w->width, (float)w->height }, .picture = { (float)width, (float)height },
    };
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof values / 4, &values, 0);
    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_BUFFER, ID3D12Resource_GetGPUVirtualAddress(w->letters));
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, 1, 0, 0);
}

void words_free(struct words *w)
{
    if (w->letters) ID3D12Resource_Release(w->letters);
    *w = (struct words){ 0 };
}
