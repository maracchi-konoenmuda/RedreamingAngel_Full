/* words.c: Windows draws the letters once; words.hlsl lays them over every picture.
 * In:     text, and how large the screen draws letters
 * Out:    the panel, drawn into the picture
 * Test:   tests/5_play/test_start.c */
#include "words.h"
#include "layout.h"
#include "report.h"
#include "words_vs.h"
#include "words_ps.h"

enum { LETTER_HEIGHT = 20, EDGE = 14 };    /* pixels, on a screen of 96 dots per inch */

static ID3D12PipelineState *pipeline;
static ID3D12Resource *letters;            /* NULL while there is nothing to say */
static int panel_width, panel_height, edge;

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

void words_start(const wchar_t *text, UINT dots_per_inch)
{
    if (!text[0]) return;
    edge = MulDiv(EDGE, (int)dots_per_inch, 96);
    HFONT font = paper_font(MulDiv(LETTER_HEIGHT, (int)dots_per_inch, 96));
    RECT area = { 0 };
    struct paper p = paper_open(font, 1, 1);    /* only to measure */
    DrawTextW(p.dc, text, -1, &area, DT_CALCRECT | DT_NOPREFIX);
    paper_close(&p);
    panel_width = area.right + 2 * edge;
    panel_height = area.bottom + 2 * edge;

    p = paper_open(font, panel_width, panel_height);
    OffsetRect(&area, edge, edge);
    DrawTextW(p.dc, text, -1, &area, DT_NOPREFIX);
    GdiFlush();
    size_t count = (size_t)panel_width * panel_height;
    for (size_t i = 0; i < count; i++) p.pixels[i] &= 0xFF;    /* white on black: any color tells the coverage */

    letters = gpu_buffer(p.pixels, count * sizeof *p.pixels);
    pipeline = gpu_pipeline(words_vs, sizeof words_vs, words_ps, sizeof words_ps, GPU_BLENDED);
    paper_close(&p);
    DeleteObject(font);
}

void words_draw(ID3D12GraphicsCommandList *list, int width, int height)
{
    if (!letters) return;
    struct panel_values values = {
        .corner = { (float)edge, (float)edge }, .size = { (float)panel_width, (float)panel_height }, .picture = { (float)width, (float)height },
    };
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof values / 4, &values, 0);
    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_BUFFER, ID3D12Resource_GetGPUVirtualAddress(letters));
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, 1, 0, 0);
}

void words_stop(void)
{
    if (!letters) return;
    ID3D12Resource_Release(letters);
    ID3D12PipelineState_Release(pipeline);
}
