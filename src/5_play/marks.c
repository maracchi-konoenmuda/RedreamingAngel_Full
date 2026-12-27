/* marks.c: lays out the lines and the numbers of the stage; marks.hlsl draws them.
 * In:     the camera, and the picture's size
 * Out:    lines and numbers, drawn into the picture
 * Test:   tests/5_play/test_marks.c */
#include "marks.h"
#include "report.h"
#include "words.h"
#include "mark_line_vs.h"
#include "mark_line_ps.h"
#include "mark_number_vs.h"
#include "mark_number_ps.h"
#include <math.h>

/* All of it has to lie outside of where the three dance. Over the whole song, measured five times a second at everything of them that is
 * shown in the default outfits, they reach from -2.47 to 2.62 m sideways, from 2.71 m behind the center to 1.39 m before it, and 2.09 m up.
 * So nobody steps over the front edge or through the wall, and no foot comes onto a number. */
#define SIDE 3.0f          /* m, to both sides */
#define FRONT 2.0f
#define WALL (-3.5f)       /* leaves half a metre and more for what swings behind them */
#define WALL_TOP 2.5f      /* half a metre above the highest hand */
#define STEP 0.5f          /* from one of the wall's lines to the next */

/* How light a line is laid over the stage: the wall's are faint, and every whole metre is easier to find. */
static const float HALF_METRE = 0.13f, METRE = 0.28f, CENTER = 0.42f, EDGE = 0.75f;
static const float THIN = 0.012f, THICK = 0.03f;    /* m */

enum { MOST_LINES = 32 };                  /* 21 are there */
static struct mark_line lines[MOST_LINES];
static int line_count;

/* Beside the front edge and the sides, where nobody dances. The audience sees +x at its left. */
#define BEFORE_EDGE (FRONT + 0.35f)
#define BESIDE (SIDE + 0.4f)
#define AT_WALL (SIDE + 0.4f)
static const struct number { const wchar_t *words; float place[3]; } NUMBERS[] = {
    { L"left 3 m", { 3, 0, BEFORE_EDGE } }, { L"left 2 m", { 2, 0, BEFORE_EDGE } }, { L"left 1 m", { 1, 0, BEFORE_EDGE } },
    { L"0", { 0, 0, BEFORE_EDGE } },
    { L"right 1 m", { -1, 0, BEFORE_EDGE } }, { L"right 2 m", { -2, 0, BEFORE_EDGE } }, { L"right 3 m", { -3, 0, BEFORE_EDGE } },
    { L"front 2 m", { BESIDE, 0, 2 } }, { L"front 2 m", { -BESIDE, 0, 2 } }, { L"front 1 m", { BESIDE, 0, 1 } }, { L"front 1 m", { -BESIDE, 0, 1 } },
    { L"0", { BESIDE, 0, 0 } }, { L"0", { -BESIDE, 0, 0 } },
    { L"back 1 m", { BESIDE, 0, -1 } }, { L"back 1 m", { -BESIDE, 0, -1 } }, { L"back 2 m", { BESIDE, 0, -2 } }, { L"back 2 m", { -BESIDE, 0, -2 } },
    { L"back 3 m", { BESIDE, 0, -3 } }, { L"back 3 m", { -BESIDE, 0, -3 } },
    { L"1 m high", { AT_WALL, 1, WALL } }, { L"1 m high", { -AT_WALL, 1, WALL } }, { L"2 m high", { AT_WALL, 2, WALL } }, { L"2 m high", { -AT_WALL, 2, WALL } },
};
enum { NUMBER_COUNT = _countof(NUMBERS) };

/* The letters are drawn once, large, one number below the other; the shader makes them smaller. */
enum { PAPER_LETTERS = 48, PAPER_ROW = 64, PAPER_WIDTH = 288 };    /* pixels; the longest number takes 220 */
static float widths[NUMBER_COUNT];         /* pixels of the paper */

/* They grow with the stage, but can always be read; and seen from very far away they get small, or they would lie on each other. */
static const float LETTERS = 0.13f;        /* m */
static const float SMALLEST = 15, LARGEST = 40;    /* pixels, on a screen of 96 dots per inch and up to 1080 pixels high */
static const float MOST_OF_A_METRE = 0.25f;
static const float FROM_SIDE = 4;          /* pixels; a number that would be cut off at the picture's side is moved in */

static ID3D12PipelineState *line_pipeline, *number_pipeline;
static ID3D12Resource *line_buffer, *paper;

static void add_line(float x0, float y0, float z0, float x1, float y1, float z1, float width, float light)
{
    if (line_count == MOST_LINES) report_stop("The stage has more than %d lines.", MOST_LINES);
    lines[line_count++] = (struct mark_line){ { x0, y0, z0 }, width, { x1, y1, z1 }, light };
}

static void lay_lines(void)
{
    line_count = 0;
    for (int i = 0; i * STEP <= WALL_TOP; i++) add_line(-SIDE, i * STEP, WALL, SIDE, i * STEP, WALL, THIN, i % 2 ? HALF_METRE : METRE);
    for (int i = 0; i * STEP <= 2 * SIDE; i++) add_line(i * STEP - SIDE, 0, WALL, i * STEP - SIDE, WALL_TOP, WALL, THIN, i % 2 ? HALF_METRE : METRE);
    add_line(0, 0, WALL, 0, 0, FRONT, THIN, CENTER);
    add_line(-SIDE, 0, FRONT, SIDE, 0, FRONT, THICK, EDGE);
}

static void draw_paper(void)
{
    HFONT font = paper_font(PAPER_LETTERS);
    struct paper p = paper_open(font, PAPER_WIDTH, PAPER_ROW * NUMBER_COUNT);
    for (int i = 0; i < NUMBER_COUNT; i++) {
        RECT area = { 0, i * PAPER_ROW, PAPER_WIDTH, (i + 1) * PAPER_ROW };
        SIZE size;
        GetTextExtentPoint32W(p.dc, NUMBERS[i].words, (int)wcslen(NUMBERS[i].words), &size);
        widths[i] = (float)min(size.cx, PAPER_WIDTH);
        DrawTextW(p.dc, NUMBERS[i].words, -1, &area, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    }
    GdiFlush();
    size_t pixels = (size_t)p.width * p.height;
    for (size_t i = 0; i < pixels; i++) p.pixels[i] &= 0xFF;
    paper = gpu_buffer(p.pixels, pixels * sizeof *p.pixels);
    paper_close(&p);
    DeleteObject(font);
}

void marks_start(void)
{
    line_pipeline = gpu_pipeline(mark_line_vs, sizeof mark_line_vs, mark_line_ps, sizeof mark_line_ps, GPU_BLENDED);
    number_pipeline = gpu_pipeline(mark_number_vs, sizeof mark_number_vs, mark_number_ps, sizeof mark_number_ps, GPU_BLENDED);
    lay_lines();
    line_buffer = gpu_buffer(lines, line_count * sizeof *lines);
    draw_paper();
}

void marks_stop(void)
{
    ID3D12PipelineState_Release(line_pipeline);
    ID3D12PipelineState_Release(number_pipeline);
    ID3D12Resource_Release(line_buffer);
    ID3D12Resource_Release(paper);
}

/* Where a number lies in the picture. Gives back false if its place is not seen. */
static bool place_number(int i, const struct camera *camera, struct marks_window window, struct mark_number *n)
{
    struct camera_view v = camera_look(camera);
    float seen[3], away = 0, right = 0, up = 0;
    for (int k = 0; k < 3; k++) seen[k] = NUMBERS[i].place[k] - v.eye[k];
    for (int k = 0; k < 3; k++) { away += seen[k] * v.forward[k]; right += seen[k] * v.right[k]; up += seen[k] * v.up[k]; }
    if (away < 0.1f) return false;
    float metre = window.height / (2 * camera_half_height() * away);    /* in pixels, there */
    float x = window.width / 2.0f + right * metre, y = window.height / 2.0f - up * metre;
    if (x < 0 || y < 0 || x > window.width || y > window.height) return false;

    float unit = max(window.dots_per_inch / 96.0f, window.height / 1080.0f);
    float letters = min(max(LETTERS * metre, SMALLEST * unit), min(LARGEST * unit, MOST_OF_A_METRE * metre));
    float smaller = letters / PAPER_LETTERS, width = widths[i] * smaller, height = PAPER_ROW * smaller;
    float inside = window.width - width / 2 - FROM_SIDE;
    x = max(min(x, inside), width / 2 + FROM_SIDE);
    *n = (struct mark_number){ .corner = { x - width / 2, y - height / 2 }, .size = { width, height }, .first_row = (float)(i * PAPER_ROW), .smaller = smaller };
    return true;
}

/* Those that are seen, and which they are. A number that would lie on one before it in the list is left out. */
static int place_numbers(const struct camera *camera, struct marks_window window, struct mark_number placed[NUMBER_COUNT], int which[NUMBER_COUNT])
{
    int count = 0;
    for (int i = 0; i < NUMBER_COUNT; i++) {
        struct mark_number n;
        bool free = place_number(i, camera, window, &n);
        for (int j = 0; free && j < count; j++) {
            const struct mark_number *other = &placed[j];
            float across = (n.corner.x + n.size.x / 2) - (other->corner.x + other->size.x / 2), down = (n.corner.y + n.size.y / 2) - (other->corner.y + other->size.y / 2);
            free = fabsf(across) >= (n.size.x + other->size.x) / 2 || fabsf(down) >= (n.smaller + other->smaller) * PAPER_LETTERS / 2;
        }
        if (!free) continue;
        placed[count] = n;
        which[count++] = i;
    }
    return count;
}

void marks_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, struct marks_window window)
{
    struct camera_values values = camera_values(camera, (float)window.width / (float)window.height);
    values.own_0 = (float)window.width;
    values.own_1 = (float)window.height;
    ID3D12GraphicsCommandList_SetPipelineState(list, line_pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof values / 4, &values, 0);
    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_BUFFER, ID3D12Resource_GetGPUVirtualAddress(line_buffer));
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, (UINT)line_count, 0, 0);

    D3D12_GPU_VIRTUAL_ADDRESS place;
    struct mark_number *numbers = gpu_for_this_picture(NUMBER_COUNT * sizeof *numbers, &place);
    struct mark_number placed[NUMBER_COUNT];
    int which[NUMBER_COUNT], count = place_numbers(camera, window, placed, which);
    memcpy(numbers, placed, count * sizeof *placed);
    if (!count) return;
    ID3D12GraphicsCommandList_SetPipelineState(list, number_pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_BUFFER, place);
    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_SECOND_BUFFER, ID3D12Resource_GetGPUVirtualAddress(paper));
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, (UINT)count, 0, 0);
}

void marks_write_down(const struct camera *camera, struct marks_window window)
{
    struct mark_number placed[NUMBER_COUNT];
    int which[NUMBER_COUNT], count = place_numbers(camera, window, placed, which);
    for (int i = 0; i < count; i++) {
        const struct mark_number *n = &placed[i];
        report_line("number %ls at %.1f %.1f size %.1f %.1f", NUMBERS[which[i]].words, n->corner.x + n->size.x / 2, n->corner.y + n->size.y / 2,
                    n->size.x, n->smaller * PAPER_LETTERS);
    }
}
