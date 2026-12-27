/* timeline.c: lays out the timeline and draws it. The large still part is made anew only when the window changes;
 *             the marker and the lit section are the shader's, and only the written line is made for each picture.
 * In:     a dance's text, the moment of the song, and where the mouse is
 * Out:    the timeline, drawn into the picture; the moment that a place on it stands for
 * Test:   tests/5_play/test_timeline.c */
#include "timeline.h"
#include "report.h"
#include "timeline_vs.h"
#include "timeline_ps.h"
#include <math.h>

/* In units: a pixel of an ordinary screen of 96 dots per inch. The rows follow one another from the top. */
enum { EDGE = 16, GAP = 8 };
enum { WRITING_TOP = 7, BARS_TOP = 30, SECTIONS_TOP = 46, ACCEPTED_TOP = 73, ACCEPTED_BOTTOM = 84, PANEL_HEIGHT = 94 };
enum { SECTIONS_BOTTOM = ACCEPTED_TOP - 3 };
enum { LETTERS = 15, SMALL_LETTERS = 13 };
enum { NAME_EDGE = 5 };                     /* between a section's rim and its name */
enum { MARKER_ABOVE = 4 };                  /* over the sections, and still below the bars' numbers */
enum { BARS_IN_A_GROUP = 4, TICK = 4, LEAST_BETWEEN_TICKS = 5 };
enum { SIGN = 22, LEGEND_FROM = 920 };      /* a sign's width in the legend; in narrower windows it would meet the writing */
static const double UNITS_HIGH = 1080;      /* a higher window gets larger letters, as one sits farther from it */
static const double FRAMES = 60;            /* a second */
static const double SAME_FRAME = 1e-4;      /* of a frame; the clock is not exact to the last digit */
static const double CLIP_SHARE = 0.75;      /* of the sign for an open way out; the spec does not say how long the way out is */

/* What lies at a pixel; as in timeline.hlsl. */
enum ground { PANEL, QUIET, SECTION, FINE_LINE, SIGN_OPEN, SIGN_OKAYISH, SIGN_ACCEPTED, NOTE };

static const char *const IN_WORDS[ACCEPTED_STATES] = { "open", "okayish", "accepted", "game's clip accepted, its way out open" };

static const struct dance_text *text;
static double length;
static ID3D12PipelineState *pipeline;

/* All that follows is for one size of the window. */
static struct timeline_window laid;
static double unit;                         /* pixels */
static HFONT letters, small_letters;
static wchar_t shortened[MOST_SECTIONS][TEXT_ROOM + 1];
static ID3D12Resource *still;               /* NULL until it is drawn */

struct paper { HDC dc; HBITMAP bitmap; HGDIOBJ old_bitmap, old_font; DWORD *pixels; int width, height; };
static struct paper line;                   /* for the written line and the note, picture after picture */

static int px(double units) { return (int)lround(units * unit); }

static struct paper paper_open(int width, int height)
{
    struct paper p = { .width = width, .height = height, .dc = CreateCompatibleDC(NULL) };
    BITMAPINFO about = { .bmiHeader = { sizeof(BITMAPINFOHEADER), width, -height, 1, 32 } };
    p.bitmap = CreateDIBSection(p.dc, &about, DIB_RGB_COLORS, (void **)&p.pixels, NULL, 0);
    if (!p.bitmap) report_stop("Windows could not draw the timeline.");
    p.old_bitmap = SelectObject(p.dc, p.bitmap);
    p.old_font = SelectObject(p.dc, letters);
    SetTextColor(p.dc, RGB(255, 255, 255));
    SetBkMode(p.dc, TRANSPARENT);
    return p;
}

static void paper_close(struct paper *p)
{
    if (!p->dc) return;
    SelectObject(p->dc, p->old_bitmap);
    SelectObject(p->dc, p->old_font);
    DeleteObject(p->bitmap);
    DeleteDC(p->dc);
    *p = (struct paper){ 0 };
}

static HFONT font(int units)
{
    return CreateFontW(-px(units), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
}

static int width_of(HDC dc, const wchar_t *words)
{
    SIZE size = { 0 };
    GetTextExtentPoint32W(dc, words, (int)wcslen(words), &size);
    return size.cx;
}

/* Leaves out letters at the end until the rest fits with three dots; nothing if not even one letter does. */
static void shorten(HDC dc, wchar_t *words, int room)
{
    if (width_of(dc, words) <= room) return;
    for (size_t count = wcslen(words); count; count--) {
        while (count && words[count - 1] == L' ') count--;
        if (count && IS_LOW_SURROGATE(words[count - 1])) count--;    /* never half a letter */
        if (!count) break;
        words[count] = L'\x2026';
        words[count + 1] = 0;
        if (width_of(dc, words) <= room) return;
    }
    words[0] = 0;
}

/* With room for the three dots. */
static void wide(const char *name, wchar_t to[TEXT_ROOM + 1])
{
    if (!MultiByteToWideChar(CP_UTF8, 0, name, -1, to, TEXT_ROOM)) to[0] = 0;
}

static void forget_layout(void)
{
    if (still) { gpu_finish(); ID3D12Resource_Release(still); }
    still = NULL;
    paper_close(&line);
    if (letters) DeleteObject(letters);
    if (small_letters) DeleteObject(small_letters);
    letters = small_letters = NULL;
}

static int place_of(double at)
{
    double left = px(EDGE), room = max(1, laid.width - 2 * px(EDGE));
    return (int)lround(left + room * min(max(at / length, 0), 1));
}

static int left_of(int section) { return place_of(dance_text_bar(text, text->sections[section].first)); }
static int right_of(int section)    /* a fine gap parts it from the next */
{
    int next = place_of(dance_text_bar(text, text->sections[section].last + 1));
    return max(left_of(section) + 1, next - max(1, px(1)));
}

static void lay_out(struct timeline_window window)
{
    if (!memcmp(&window, &laid, sizeof laid) && letters) return;
    forget_layout();
    laid = window;
    unit = max(window.dots_per_inch / 96.0, window.height / UNITS_HIGH);
    letters = font(LETTERS);
    small_letters = font(SMALL_LETTERS);
    line = paper_open(max(1, window.width), px(2 * (LETTERS + GAP) + GAP));
    SelectObject(line.dc, small_letters);
    for (int i = 0; i < text->section_count; i++) {
        wide(text->sections[i].name, shortened[i]);
        shorten(line.dc, shortened[i], right_of(i) - left_of(i) - 2 * px(NAME_EDGE));
    }
}

static void fill(struct paper *p, RECT r, enum ground ground)
{
    for (int y = max(0, r.top); y < min(p->height, r.bottom); y++)
        for (int x = max(0, r.left); x < min(p->width, r.right); x++)
            p->pixels[y * p->width + x] = (p->pixels[y * p->width + x] & 0xFF) | (DWORD)ground << 8;
}

static void outline(struct paper *p, RECT r, enum ground ground)
{
    int thick = max(1, px(1));
    fill(p, (RECT){ r.left, r.top, r.right, r.top + thick }, ground);
    fill(p, (RECT){ r.left, r.bottom - thick, r.right, r.bottom }, ground);
    fill(p, (RECT){ r.left, r.top, min(r.right, r.left + thick), r.bottom }, ground);
    fill(p, (RECT){ max(r.left, r.right - thick), r.top, r.right, r.bottom }, ground);
}

/* Told apart by form and not only by color: open is empty, okayish is striped, accepted is full. */
static void sign(struct paper *p, RECT r, enum accepted accepted)
{
    int stripe = max(2, px(3));
    if (accepted == OKAYISH) {
        for (int y = r.top; y < r.bottom; y++)
            for (int x = r.left; x < r.right; x++)
                if ((x + y) / stripe % 2) fill(p, (RECT){ x, y, x + 1, y + 1 }, SIGN_OKAYISH);
        outline(p, r, SIGN_OKAYISH);
        return;
    }
    if (accepted != ACCEPTED) outline(p, r, SIGN_OPEN);
    if (accepted == WAY_OUT_OPEN) r.right = r.left + (int)lround((r.right - r.left) * CLIP_SHARE);
    if (accepted != OPEN) fill(p, r, SIGN_ACCEPTED);
}

static void write(struct paper *p, HFONT with, const wchar_t *words, RECT r, UINT how)
{
    SelectObject(p->dc, with);
    DrawTextW(p->dc, words, -1, &r, how | DT_NOPREFIX | DT_SINGLELINE | DT_VCENTER);
}

static void draw_legend(struct paper *p)
{
    static const wchar_t *const WORDS[] = { L"accepted", L"okayish", L"open" };
    static const enum accepted STATES[] = { ACCEPTED, OKAYISH, OPEN };
    if (laid.width < px(LEGEND_FROM)) return;
    SelectObject(p->dc, small_letters);
    int right = laid.width - px(EDGE), middle = px((WRITING_TOP + BARS_TOP) / 2.0) - px(1), half = px(ACCEPTED_BOTTOM - ACCEPTED_TOP) / 2;
    for (int i = 0; i < _countof(WORDS); i++) {
        RECT words = { right - width_of(p->dc, WORDS[i]), px(WRITING_TOP), right, px(BARS_TOP) - px(2) };
        write(p, small_letters, WORDS[i], words, DT_LEFT);
        GdiFlush();
        fill(p, words, QUIET);
        RECT box = { words.left - px(SIGN + 6), middle - half, words.left - px(6), middle - half + px(ACCEPTED_BOTTOM - ACCEPTED_TOP) };
        sign(p, box, STATES[i]);
        right = box.left - px(EDGE);
    }
}

static void draw_still(void)
{
    struct paper p = paper_open(laid.width, px(PANEL_HEIGHT));
    int numbered_to = 0;    /* no bar's number begins before the last one's end */
    for (int i = 0; i < text->section_count; i++) {
        int left = left_of(i), right = right_of(i);
        wchar_t number[16];
        swprintf_s(number, _countof(number), L"%d", text->sections[i].first);
        SelectObject(p.dc, small_letters);
        RECT above = { left, px(BARS_TOP) - px(2), left + width_of(p.dc, number), px(SECTIONS_TOP) - px(2) };
        if (above.left >= numbered_to && above.right <= laid.width) {
            write(&p, small_letters, number, above, DT_LEFT | DT_NOCLIP);
            numbered_to = above.right + px(GAP) / 2;
        }
        RECT block = { left, px(SECTIONS_TOP), right, px(SECTIONS_BOTTOM) };
        RECT inside = { left + px(NAME_EDGE), block.top, right, block.bottom };
        write(&p, small_letters, shortened[i], inside, DT_LEFT);
    }
    GdiFlush();
    size_t count = (size_t)p.width * p.height;
    for (size_t i = 0; i < count; i++) p.pixels[i] &= 0xFF;    /* white on black: any color tells the coverage */
    fill(&p, (RECT){ 0, px(BARS_TOP) - px(2), p.width, px(SECTIONS_TOP) }, QUIET);

    int bars = text->sections[text->section_count - 1].last;
    int thick = max(1, px(1));
    if (place_of(dance_text_bar(text, 1 + BARS_IN_A_GROUP)) - place_of(dance_text_bar(text, 1)) >= px(LEAST_BETWEEN_TICKS))
        for (int bar = 1; bar <= bars; bar += BARS_IN_A_GROUP) {
            int x = place_of(dance_text_bar(text, bar));
            fill(&p, (RECT){ x, px(SECTIONS_TOP) - px(TICK) + px(1), x + thick, px(SECTIONS_TOP) }, FINE_LINE);
        }
    for (int i = 0; i < text->section_count; i++) {
        fill(&p, (RECT){ left_of(i), px(SECTIONS_TOP), right_of(i), px(SECTIONS_BOTTOM) }, SECTION);
        sign(&p, (RECT){ left_of(i), px(ACCEPTED_TOP), right_of(i), px(ACCEPTED_BOTTOM) }, text->sections[i].accepted);
    }
    draw_legend(&p);
    fill(&p, (RECT){ 0, 0, p.width, thick }, FINE_LINE);
    for (size_t i = 0; i < count; i++) p.pixels[i] &= 0xFFFF;
    still = gpu_buffer(p.pixels, count * sizeof *p.pixels);
    paper_close(&p);
}

void timeline_start(const struct dance_text *of, double seconds)
{
    text = of;
    length = seconds;
    pipeline = gpu_pipeline(timeline_vs, sizeof timeline_vs, timeline_ps, sizeof timeline_ps, 0);
}

void timeline_stop(void)
{
    forget_layout();
    ID3D12PipelineState_Release(pipeline);
}

enum timeline_part timeline_hit(struct timeline_window window, POINT place)
{
    lay_out(window);
    int down = place.y - (window.height - px(PANEL_HEIGHT));
    if (down < 0 || place.y >= window.height || place.x < 0 || place.x >= window.width) return TIMELINE_NOT;
    return down < px(BARS_TOP) ? TIMELINE_WRITING : TIMELINE_MOMENTS;
}

double timeline_moment(struct timeline_window window, int x)
{
    lay_out(window);
    double room = max(1, window.width - 2 * px(EDGE));
    return length * min(max((x - px(EDGE)) / room, 0), 1);
}

static int section_under(const POINT *mouse)    /* -1 for none */
{
    if (!mouse || timeline_hit(laid, *mouse) != TIMELINE_MOMENTS) return -1;
    double at = timeline_moment(laid, mouse->x);
    for (int i = 0; i < text->section_count; i++)
        if (at >= dance_text_bar(text, text->sections[i].first) && at < dance_text_bar(text, text->sections[i].last + 1)) return i;
    return -1;
}

static void time_in_words(double at, wchar_t to[16])
{
    long long hundredths = llround(at * 100);    /* rounded first, so that it never says 60 seconds */
    swprintf_s(to, 16, L"%lld:%02lld.%02lld", hundredths / 6000, hundredths / 100 % 60, hundredths % 100);
}

static int frame_of(double at) { return (int)floor(at * FRAMES + SAME_FRAME); }

static void draw_panel(ID3D12GraphicsCommandList *list, D3D12_GPU_VIRTUAL_ADDRESS pixels, RECT r, const float lit_and_marker[4])
{
    float constants[] = { (float)r.left, (float)r.top, (float)(r.right - r.left), (float)(r.bottom - r.top), (float)laid.width, (float)laid.height,
                          lit_and_marker[0], lit_and_marker[1], lit_and_marker[2], lit_and_marker[3], (float)unit };
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, _countof(constants), constants, 0);
    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_BUFFER, pixels);
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, 1, 0, 0);
}

/* The upper left part of the line's paper, laid at a place in the picture. */
static void draw_line(ID3D12GraphicsCommandList *list, int x, int y, int width, int height, enum ground ground)
{
    static const float NOTHING[4] = { 0, 0, -1, 0 };
    D3D12_GPU_VIRTUAL_ADDRESS place;
    GdiFlush();
    DWORD *to = gpu_for_this_picture((size_t)width * height * sizeof *to, &place);
    for (int row = 0; row < height; row++)
        for (int i = 0; i < width; i++) to[row * width + i] = (line.pixels[row * line.width + i] & 0xFF) | (DWORD)ground << 8;
    draw_panel(list, place, (RECT){ x, y, x + width, y + height }, NOTHING);
}

/* The numbers have fixed places, so that nothing in the line moves while they count. */
static void draw_writing(ID3D12GraphicsCommandList *list, double at, struct count c)
{
    static const wchar_t *const WIDEST[] = { L"Bar 000", L"Beat 0", L"0:00.00", L"Frame 00000" };
    wchar_t words[5][TEXT_ROOM + 64] = { L"Bar \x2013", L"Beat \x2013" };
    if (c.bar) {
        swprintf_s(words[0], _countof(words[0]), L"Bar %d", c.bar);
        swprintf_s(words[1], _countof(words[1]), L"Beat %d", c.beat);
    }
    time_in_words(at, words[2]);
    swprintf_s(words[3], _countof(words[3]), L"Frame %d", frame_of(at));
    if (c.section >= 0) {
        wchar_t name[TEXT_ROOM + 1];
        wide(text->sections[c.section].name, name);
        swprintf_s(words[4], _countof(words[4]), L"%s: %hs", name, IN_WORDS[text->sections[c.section].accepted]);
    }
    int height = px(BARS_TOP - 2) - px(WRITING_TOP), room = laid.width - px(EDGE), x = px(EDGE);
    PatBlt(line.dc, 0, 0, line.width, line.height, BLACKNESS);
    SelectObject(line.dc, letters);
    for (int i = 0; i < 5; i++) {
        write(&line, letters, words[i], (RECT){ x, 0, max(x, room), height }, DT_LEFT | DT_END_ELLIPSIS);
        x += i < 4 ? width_of(line.dc, WIDEST[i]) + px(EDGE) : width_of(line.dc, words[4]);
    }
    draw_line(list, 0, laid.height - px(PANEL_HEIGHT) + px(WRITING_TOP), min(laid.width, x), height, PANEL);
}

/* The whole name of the section under the mouse, above the timeline. */
static void draw_note(ID3D12GraphicsCommandList *list, int section)
{
    const struct section *s = &text->sections[section];
    wchar_t name[TEXT_ROOM + 1], time[16], about[128];
    wide(s->name, name);
    time_in_words(dance_text_bar(text, s->first), time);
    swprintf_s(about, _countof(about), L"Bars %d\x2013%d, from %s: %hs", s->first, s->last, time, IN_WORDS[s->accepted]);
    PatBlt(line.dc, 0, 0, line.width, line.height, BLACKNESS);
    SelectObject(line.dc, small_letters);
    int wide_about = width_of(line.dc, about);
    SelectObject(line.dc, letters);
    int width = min(laid.width, max(width_of(line.dc, name), wide_about) + 2 * px(GAP));
    int middle = line.height / 2;
    write(&line, letters, name, (RECT){ px(GAP), px(GAP) / 2, width - px(GAP), middle }, DT_LEFT | DT_END_ELLIPSIS);
    write(&line, small_letters, about, (RECT){ px(GAP), middle, width - px(GAP), line.height - px(GAP) / 2 }, DT_LEFT | DT_END_ELLIPSIS);
    int x = (left_of(section) + right_of(section) - width) / 2;
    x = max(0, min(x, laid.width - width));
    draw_line(list, x, laid.height - px(PANEL_HEIGHT) - line.height - px(GAP) / 2, width, line.height, NOTE);
}

void timeline_draw(ID3D12GraphicsCommandList *list, struct timeline_window window, double at, const POINT *mouse)
{
    lay_out(window);
    if (!still) draw_still();
    struct count c = dance_text_count(text, at);
    float lit_and_marker[4] = { 0, 0, (float)place_of(at), (float)(px(SECTIONS_TOP) - px(MARKER_ABOVE)) };
    if (c.section >= 0) {
        lit_and_marker[0] = (float)left_of(c.section);
        lit_and_marker[1] = (float)right_of(c.section);
    }
    draw_panel(list, ID3D12Resource_GetGPUVirtualAddress(still), (RECT){ 0, laid.height - px(PANEL_HEIGHT), laid.width, laid.height }, lit_and_marker);
    draw_writing(list, at, c);
    int under = section_under(mouse);
    if (under >= 0) draw_note(list, under);
}

void timeline_write_down(struct timeline_window window, double at, const POINT *mouse)
{
    lay_out(window);
    struct count c = dance_text_count(text, at);
    int under = section_under(mouse);
    wchar_t time[16];
    time_in_words(at, time);
    report_line("bar %d beat %d time %ls frame %d marker %d section %s", c.bar, c.beat, time, frame_of(at), place_of(at),
                c.section >= 0 ? text->sections[c.section].name : "none");
    report_line("under the mouse: %s", under >= 0 ? text->sections[under].name : "nothing");
}

void timeline_write_sections(struct timeline_window window)
{
    lay_out(window);
    report_line("timeline from %d", window.height - px(PANEL_HEIGHT));
    for (int i = 0; i < text->section_count; i++) {
        const struct section *s = &text->sections[i];
        char named[4 * TEXT_ROOM];
        WideCharToMultiByte(CP_UTF8, 0, shortened[i], -1, named, sizeof named, NULL, NULL);
        report_line("section %d-%d from %.4f at %d-%d %s: %s / %s", s->first, s->last, dance_text_bar(text, s->first),
                    left_of(i), right_of(i), IN_WORDS[s->accepted], s->name, named);
    }
}
