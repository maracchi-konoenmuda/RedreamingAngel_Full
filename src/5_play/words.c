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

void words_start(const wchar_t *text, UINT dots_per_inch)
{
    if (!text[0]) return;
    edge = MulDiv(EDGE, (int)dots_per_inch, 96);
    HDC paper = CreateCompatibleDC(NULL);
    HFONT font = CreateFontW(-MulDiv(LETTER_HEIGHT, (int)dots_per_inch, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ old_font = SelectObject(paper, font);
    RECT area = { 0 };
    DrawTextW(paper, text, -1, &area, DT_CALCRECT | DT_NOPREFIX);
    panel_width = area.right + 2 * edge;
    panel_height = area.bottom + 2 * edge;

    BITMAPINFO about = { .bmiHeader = { sizeof(BITMAPINFOHEADER), panel_width, -panel_height, 1, 32 } };
    DWORD *pixels = NULL;
    HBITMAP bitmap = CreateDIBSection(paper, &about, DIB_RGB_COLORS, (void **)&pixels, NULL, 0);
    if (!bitmap) report_stop("Windows could not draw the words.");
    HGDIOBJ old_bitmap = SelectObject(paper, bitmap);
    SetTextColor(paper, RGB(255, 255, 255));
    SetBkMode(paper, TRANSPARENT);
    OffsetRect(&area, edge, edge);
    DrawTextW(paper, text, -1, &area, DT_NOPREFIX);
    GdiFlush();
    size_t count = (size_t)panel_width * panel_height;
    for (size_t i = 0; i < count; i++) pixels[i] &= 0xFF;    /* white on black: any color tells the coverage */

    letters = gpu_buffer(pixels, count * sizeof *pixels);
    pipeline = gpu_pipeline(words_vs, sizeof words_vs, words_ps, sizeof words_ps, GPU_BLENDED);
    SelectObject(paper, old_bitmap);
    SelectObject(paper, old_font);
    DeleteObject(bitmap);
    DeleteObject(font);
    DeleteDC(paper);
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
