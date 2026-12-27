/* main.c: the review room: opens the window, takes keys and mouse, and shows the stage.
 * In:     a dance's text file, the private files in data/, keys and mouse; or, hidden, a script (see README.md in this folder)
 * Out:    the window; or, hidden, shown.txt and pictures
 * Test:   tests/5_play/test_start.c */
#include "axes.h"
#include "camera.h"
#include "dance.h"
#include "figure.h"
#include "floor.h"
#include "glow.h"
#include "gpu.h"
#include "keys.h"
#include "marks.h"
#include "picture.h"
#include "private_files.h"
#include "report.h"
#include "screenshot.h"
#include "script.h"
#include "song.h"
#include "speaker.h"
#include "timeline.h"
#include "times.h"
#include "words.h"
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <windowsx.h>

enum { WINDOW_WIDTH = 1280, WINDOW_HEIGHT = 720 };    /* the shape of the video, and fits on any screen */
static const wchar_t FIRST_DANCE[] = L"dances\\redreaming-angel.txt";    /* unless --dance names another */
enum { FRAME_DRAG_TIMER = 1 };
static const float GO_SPEED = 2;           /* m/s; across the stage in a few seconds */
static const double SCRIPT_RATE = 60;      /* pictures a second in a hidden run, however long each takes */
enum { FAULT_LETTERS = 20, FAULT_EDGE = 14 };    /* pixels, on a screen of 96 dots per inch */
enum { CORNER_LETTERS = 15, SMALLEST_LETTERS = 9, CORNER_EDGE = 10 };    /* units, as the list of keys has them: what a screenshot says of itself */
static const double NOTICE_SECONDS = 5;    /* long enough to read a path */
static const double LONGEST_STEP = 0.1;    /* s; after a halt the camera goes on from where it is, without a leap */

static struct camera camera;
static const struct dance_text *text;
static struct figure *figures[MOST_DANCERS][OUTFITS];    /* all of them from the start, so that a change halts nothing; NULL for one whose file is not there */
static struct words faults;                /* of the private files; nothing if there are none */
static bool held[256];                     /* by virtual key */
static UINT dragging;                      /* MK_LBUTTON or MK_RBUTTON, or 0; on the stage, and not on the timeline */
static bool choosing;                      /* a moment on the timeline, by dragging along it */
static struct words notice;                /* where the last screenshot was saved, for a moment */
static double notice_left;                 /* s */
static bool screenshot_wanted;
static wchar_t screenshots[MAX_PATH];      /* the folder for them */
static wchar_t said[SAID_ROOM];
static bool bare;                          /* only the stage and the dancers are shown, without any marking or writing */
static POINT mouse;
static bool mouse_is_here;

static bool next_picture(HWND window);

/* In dots per inch. Hidden, it is the same on every computer. */
static UINT letter_size(HWND window) { return report_hidden() ? 96 : GetDpiForWindow(window); }

static struct timeline_window for_timeline(HWND window)
{
    RECT inside;
    GetClientRect(window, &inside);
    return (struct timeline_window){ inside.right, inside.bottom, letter_size(window) };
}

static struct marks_window for_marks(HWND window)
{
    struct timeline_window whole = for_timeline(window);
    return (struct marks_window){ whole.width, whole.height, whole.dots_per_inch };
}

/* A drag belongs to where it began: along the timeline it leaves the camera alone, and on the stage the song. */
static void begin_drag(HWND window, UINT button, LPARAM place)
{
    POINT at = { GET_X_LPARAM(place), GET_Y_LPARAM(place) };
    if (choosing) return;
    enum timeline_part part = dragging || bare ? TIMELINE_NOT : timeline_hit(for_timeline(window), at);
    if (part != TIMELINE_NOT) {
        if (part != TIMELINE_MOMENTS || button != MK_LBUTTON) return;
        choosing = true;
        if (!report_hidden()) SetCapture(window);
        dance_go_to(timeline_moment(for_timeline(window), at.x), true);
        return;
    }
    dragging = button;
    mouse = at;
    if (!report_hidden()) SetCapture(window);    /* so that a drag may leave the window */
}

static void drag(HWND window, LPARAM place)
{
    POINT to = { GET_X_LPARAM(place), GET_Y_LPARAM(place) };
    float right = (float)(to.x - mouse.x), down = (float)(to.y - mouse.y);
    RECT inside;
    GetClientRect(window, &inside);
    mouse = to;
    if (dragging == MK_LBUTTON) camera_turn(&camera, right, down);
    else if (inside.bottom > 0) camera_slide(&camera, right, down, inside.bottom);
}

static void end_choosing(void)
{
    if (!choosing) return;
    choosing = false;
    dance_let_go();
}

static void move_mouse(HWND window, LPARAM place)
{
    if (dragging) { drag(window, place); return; }
    mouse = (POINT){ GET_X_LPARAM(place), GET_Y_LPARAM(place) };
    if (!mouse_is_here && !report_hidden()) {
        TRACKMOUSEEVENT leaves = { sizeof leaves, TME_LEAVE, window, 0 };
        TrackMouseEvent(&leaves);
    }
    mouse_is_here = true;
    if (choosing) dance_go_to(timeline_moment(for_timeline(window), mouse.x), true);
}

/* What chooses a moment itself ends a drag along the timeline. */
static void key_chooses(void)
{
    if (!choosing) return;
    end_choosing();
    ReleaseCapture();
}

static void begin_anew(void) { key_chooses(); dance_begin(); }
static void next_section(void) { key_chooses(); dance_go_to_section(1); }
static void section_before(void) { key_chooses(); dance_go_to_section(-1); }
static void frame_back(void) { key_chooses(); dance_step(-1); }
static void frame_on(void) { key_chooses(); dance_step(1); }
static void slower(void) { dance_change_speed(-1); }
static void faster(void) { dance_change_speed(1); }
static void change_first(void) { dance_change_outfit(0); }
static void change_second(void) { dance_change_outfit(1); }
static void change_third(void) { dance_change_outfit(2); }

static void show_or_hide_markings(void)
{
    notice_left = 0;
    key_chooses();    /* the timeline goes away under the mouse */
    bare = !bare;
}

/* While the markings are hidden, F1 brings them back with the list: who does not remember H finds it there. */
static void show_or_hide_list(void)
{
    notice_left = 0;
    if (!bare || !keys_shown()) keys_show_or_not();
    bare = false;
}

static void want_screenshot(void) { screenshot_wanted = true; }    /* of the picture that is seen now */
static void camera_home(void) { camera = CAMERA_START; }

/* What F2 to F4 say in the list. Empty for one who is not in this dance or has no other outfit: no line then. */
static wchar_t changes[3][2 * TEXT_ROOM];
static void name_who_changes(void)
{
    for (int i = 0; i < min(text->dancer_count, _countof(changes)); i++) {
        wchar_t name[TEXT_ROOM];
        if (text->dancers[i].outfit && MultiByteToWideChar(CP_UTF8, 0, text->dancers[i].name, -1, name, TEXT_ROOM))
            swprintf_s(changes[i], _countof(changes[i]), L"changes %s into Moonlit, or back", name);
    }
}

/* All keys and mouse moves there are, in the order of the program's own list. A new key needs one line here, and nothing else but what it does. */
static const struct key KEYS[] = {
    { L"F1", L"shows this list, and hides it", VK_F1, show_or_hide_list },
    { L"F6", L"begins dance and song from the beginning", VK_F6, begin_anew },
    { L"Space", L"stops both, and goes on with both", VK_SPACE, dance_pause_or_go_on },
    { L"F7", L"goes to the next section", VK_F7, next_section, KEY_ALONE },
    { L"Shift+F7", L"goes to the section before", VK_F7, section_before, KEY_WITH_SHIFT },
    { L", (comma)", L"stops, and goes one frame back; held down, on and on", VK_OEM_COMMA, frame_back, KEY_GOES_ON },
    { L". (full stop)", L"stops, and goes one frame on; held down, on and on", VK_OEM_PERIOD, frame_on, KEY_GOES_ON },
    { L"-", L"slows down to half and to a quarter; the song is silent then", VK_OEM_MINUS, slower },
    { L"=", L"goes faster again, up to full speed", VK_OEM_PLUS, faster },
    { L"R", L"repeats the section, until it is pressed again", 'R', dance_repeat_or_not },
    { L"V", L"changes all dancers into Moonlit; if all wear it already, back", 'V', dance_change_outfits },
    { L"F2", changes[0], VK_F2, change_first },
    { L"F3", changes[1], VK_F3, change_second },
    { L"F4", changes[2], VK_F4, change_third },
    { L"H", L"hides all lines, numbers and writing, and brings them back", 'H', show_or_hide_markings },
    { L"F12", L"saves a screenshot, with time, section, bar and camera in its corner", VK_F12, want_screenshot },
    { L"Click or drag on the timeline", L"goes to that moment; the song is silent while you drag" },
    { L"Mouse over a section", L"tells its whole name, and what is accepted" },
    { L"Drag with the left button", L"turns the camera round the point it looks at" },
    { L"Drag with the right button", L"moves the camera sideways, up and down" },
    { L"Wheel", L"brings the camera closer, or takes it away" },
    { L"Arrow keys", L"move the camera forwards, back, left and right, while held" },
    { L"Page Up, Page Down", L"move the camera up and down, while held" },
    { L"Home", L"takes the camera back to where it began", VK_HOME, camera_home },
};

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l)
{
    switch (message) {
    case WM_KEYDOWN:
        held[w & 0xFF] = true;
        keys_press(w, held[VK_SHIFT], l & KEY_WAS_DOWN);
        return 0;
    case WM_KEYUP: held[w & 0xFF] = false; return 0;
    case WM_SYSKEYUP: held[w & 0xFF] = false; break;              /* a key let go while Alt is held */
    case WM_SYSCOMMAND:                                           /* Alt alone would open a menu and halt the picture */
        if ((w & 0xFFF0) == SC_KEYMENU && !l) return 0;
        break;
    /* While the window is dragged by its frame, Windows runs a loop of its own; a timer goes on drawing in it. */
    case WM_ENTERSIZEMOVE: SetTimer(window, FRAME_DRAG_TIMER, USER_TIMER_MINIMUM, NULL); return 0;
    case WM_EXITSIZEMOVE: KillTimer(window, FRAME_DRAG_TIMER); return 0;
    case WM_TIMER: next_picture(window); return 0;
    case WM_KILLFOCUS: memset(held, 0, sizeof held); return 0;    /* their release would go to another window */
    case WM_LBUTTONDOWN: begin_drag(window, MK_LBUTTON, l); return 0;
    case WM_RBUTTONDOWN: begin_drag(window, MK_RBUTTON, l); return 0;
    case WM_MOUSEMOVE: move_mouse(window, l); return 0;
    case WM_MOUSELEAVE: mouse_is_here = false; return 0;
    case WM_LBUTTONUP:
        if (choosing) { end_choosing(); ReleaseCapture(); }
        if (dragging == MK_LBUTTON) { dragging = 0; ReleaseCapture(); }
        return 0;
    case WM_RBUTTONUP: if (dragging == MK_RBUTTON) { dragging = 0; ReleaseCapture(); } return 0;
    case WM_CAPTURECHANGED: if ((HWND)l != window) { dragging = 0; end_choosing(); } return 0;
    case WM_MOUSEWHEEL: camera_closer(&camera, (float)GET_WHEEL_DELTA_WPARAM(w) / WHEEL_DELTA); return 0;
    case WM_DPICHANGED: {
        const RECT *wanted = (const RECT *)l;
        SetWindowPos(window, NULL, wanted->left, wanted->top, wanted->right - wanted->left, wanted->bottom - wanted->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(window, message, w, l);
}

static HWND open_window(void)
{
    WNDCLASSW kind = { .lpfnWndProc = on_message, .hInstance = GetModuleHandleW(NULL),
                       .hCursor = LoadCursorW(NULL, IDC_ARROW), .lpszClassName = L"RedreamingAngel" };
    RegisterClassW(&kind);
    wchar_t title[TEXT_ROOM];
    if (!MultiByteToWideChar(CP_UTF8, 0, text->name, -1, title, _countof(title))) title[0] = 0;
    /* A hidden window has no frame, so that a script's sizes are exactly those of the pictures. */
    HWND window = CreateWindowExW(0, kind.lpszClassName, title, report_hidden() ? WS_POPUP : WS_OVERLAPPEDWINDOW,
                                  CW_USEDEFAULT, CW_USEDEFAULT, WINDOW_WIDTH, WINDOW_HEIGHT, NULL, NULL, kind.hInstance, NULL);
    if (!window) report_stop("Windows could not open a window.");
    if (report_hidden()) return window;

    UINT dpi = GetDpiForWindow(window);
    RECT size = { 0, 0, MulDiv(WINDOW_WIDTH, (int)dpi, 96), MulDiv(WINDOW_HEIGHT, (int)dpi, 96) };
    AdjustWindowRectExForDpi(&size, WS_OVERLAPPEDWINDOW, FALSE, 0, dpi);
    SetWindowPos(window, NULL, 0, 0, size.right - size.left, size.bottom - size.top, SWP_NOMOVE | SWP_NOZORDER);
    return window;
}

static void go(double seconds)
{
    float way = GO_SPEED * (float)seconds;
    camera_go(&camera, way * (float)(held[VK_RIGHT] - held[VK_LEFT]), way * (float)(held[VK_PRIOR] - held[VK_NEXT]),
              way * (float)(held[VK_UP] - held[VK_DOWN]));
}

static const POINT *mouse_on_window(void) { return mouse_is_here && !dragging && !bare ? &mouse : NULL; }

/* What lies over the stage and the dancers. corner: in a screenshot, in place of the list and of all that is said to the one at the window. */
static void draw_writing(ID3D12GraphicsCommandList *list, HWND window, int width, int height, const struct words *corner)
{
    axes_draw(list, &camera, width, height, letter_size(window));
    struct timeline_window whole = for_timeline(window);
    if (!corner && keys_shown() && !notice.letters) keys_draw(list, width, timeline_top(whole), width, height, letter_size(window));
    timeline_draw(list, whole, (struct timeline_now){ song_at(), dance_speed()->name, dance_repeats(), mouse_on_window() });
    /* All of these begin in the same corner; one at a time can be read. */
    if (corner) words_draw(corner, list, width, height);
    else if (!keys_shown() && !notice.letters) words_draw(&faults, list, width, height);
}

struct writing { HWND window; int width, height; const struct words *corner; };

static void write_over(ID3D12GraphicsCommandList *list, const void *with)
{
    const struct writing *w = with;
    if (!bare) draw_writing(list, w->window, w->width, w->height, w->corner);
    if (!w->corner) words_draw(&notice, list, w->width, w->height);
}

static void draw_all(HWND window, RECT inside, const struct words *corner)
{
    const struct pose *poses[MOST_DANCERS] = { 0 };
    struct figure *worn[MOST_DANCERS] = { 0 };
    for (int i = 0; i < text->dancer_count; i++) if ((worn[i] = figures[i][dance_outfit(i)]) != NULL) poses[i] = dance_pose(i);
    struct writing writing = { window, inside.right, inside.bottom, corner };
    picture_draw(&(struct picture){
        .width = inside.right, .height = inside.bottom, .camera = &camera, .dancers = text->dancer_count, .figures = worn, .poses = poses,
        .with_marks = !bare, .marks = for_marks(window), .write = write_over, .with = &writing,
    });
}

/* Gives back false when the window has no size, as while it is minimized. */
static bool has_size(HWND window, RECT *inside)
{
    GetClientRect(window, inside);
    return inside->right > 0 && inside->bottom > 0;
}

static bool draw(HWND window, const wchar_t *picture)
{
    RECT inside;
    if (!has_size(window, &inside)) return false;
    draw_all(window, inside, NULL);
    gpu_end(picture);
    return true;
}

static void end_notice(void)
{
    if (notice.letters) gpu_finish();
    words_free(&notice);
    notice_left = 0;
}

static void pass_notice(double seconds)
{
    notice_left -= seconds;
    if (notice.letters && notice_left <= 0) end_notice();
}

static void report_words(const char *what, const wchar_t *words, const char *between)    /* in one line */
{
    char line[3 * SAID_ROOM], in_utf8[3 * SAID_ROOM];
    size_t used = 0;
    WideCharToMultiByte(CP_UTF8, 0, words, -1, in_utf8, sizeof in_utf8, NULL, NULL);
    line[0] = 0;
    for (char *next = NULL, *piece = strtok_s(in_utf8, "\n", &next); piece; piece = strtok_s(NULL, "\n", &next))
        used += (size_t)max(0, _snprintf_s(line + used, sizeof line - used, _TRUNCATE, "%s%s", used ? between : "", piece));
    report_line("%s %s", what, line);
}

static void take_pixels(const unsigned char *pixels, int width, int height, UINT row_bytes)
{
    screenshot_save(screenshots, text, song_at(), pixels, width, height, row_bytes, said);
}

/* Draws what is seen once more, with the corner's words, and does not show that in the window. Without markings there are no words. */
static void save_screenshot(HWND window)
{
    RECT inside;
    if (!screenshot_wanted || !has_size(window, &inside)) return;
    screenshot_wanted = false;
    wchar_t about[ABOUT_ROOM];
    screenshot_about(text, song_at(), &camera, about);
    double unit = words_unit(inside.bottom, letter_size(window));
    struct words corner = words_that_fit((const wchar_t *const[]){ about }, 1, CORNER_LETTERS, SMALLEST_LETTERS, CORNER_EDGE, unit, inside.right, inside.bottom);
    draw_all(window, inside, &corner);
    gpu_end_unseen(take_pixels);
    gpu_finish();
    words_free(&corner);
    if (!bare) report_words("screenshot says", about, " | ");

    end_notice();
    notice = words_that_fit((const wchar_t *const[]){ said }, 1, CORNER_LETTERS, SMALLEST_LETTERS, CORNER_EDGE, unit, inside.right, inside.bottom);
    notice_left = NOTICE_SECONDS;
    report_words("notice", said, " ");
}

static void write_down(HWND window, double moment)
{
    struct camera_view v = camera_look(&camera);
    report_line("moment %.4f", moment);
    if (script_in_real_time()) report_line("clock %.4f", times_now());
    report_line("camera eye %.4f %.4f %.4f target %.4f %.4f %.4f view %.1f", v.eye[0], v.eye[1], v.eye[2],
                camera.target[0], camera.target[1], camera.target[2], CAMERA_VIEW_DEGREES);
    wchar_t title[TEXT_ROOM];
    char in_utf8[3 * TEXT_ROOM];    /* a letter of 16 bits takes at most 3 bytes */
    GetWindowTextW(window, title, _countof(title));
    WideCharToMultiByte(CP_UTF8, 0, title, -1, in_utf8, sizeof in_utf8, NULL, NULL);
    report_line("title %s", in_utf8);
    dance_write_down();
    timeline_write_down(for_timeline(window), song_at(), mouse_on_window());
    report_line("keys %s", keys_shown() && !bare ? "shown" : "hidden");
    report_line("markings %s", bare ? "hidden" : "shown");
}

static bool take_messages(void)    /* false once the window is closed */
{
    MSG message;
    while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) return false;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return true;
}

static void in_folder(const wchar_t *folder, const char *name, const wchar_t *kind, wchar_t path[MAX_PATH])
{
    if (_snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%hs.%s", folder, name, kind) < 0) report_stop("The path of %s is too long.", name);
}

static void run_hidden(HWND window, const wchar_t *folder)
{
    double began = times_now();
    times_begin();
    for (int frame = 0; take_messages();) {
        double moment = frame / SCRIPT_RATE;
        char name[SCRIPT_NAME];
        wchar_t path[MAX_PATH];
        enum script_step step = script_play(moment, window, name);
        save_screenshot(window);
        switch (step) {
        case SCRIPT_END: return;
        case SCRIPT_WRITE: write_down(window, moment); break;
        case SCRIPT_KEYS: keys_write_down(); break;
        case SCRIPT_NUMBERS: marks_write_down(&camera, for_marks(window)); break;
        case SCRIPT_SECTIONS: timeline_write_sections(for_timeline(window)); break;
        case SCRIPT_TIMES: times_write_down(); break;
        case SCRIPT_RECORD:
            in_folder(folder, name, L"raw", path);
            speaker_record(path);
            break;
        case SCRIPT_PICTURE:
            in_folder(folder, name, L"bmp", path);
            if (!draw(window, path)) report_stop("Picture %s: the window has no size.", name);
            report_line("picture %s", name);
            break;
        case SCRIPT_GO_ON:
            if (draw(window, NULL)) times_picture();
            go(1 / SCRIPT_RATE);
            pass_notice(1 / SCRIPT_RATE);
            frame++;
            double since = times_now();
            while (script_in_real_time() && times_now() - began < frame / SCRIPT_RATE) Sleep(1);
            times_waited(since);
            dance_pass(1 / SCRIPT_RATE);
        }
    }
}

/* Moves the camera and the dance by the time since the last picture, and draws the next. */
static bool next_picture(HWND window)
{
    static double last;
    double now = times_now(), seconds = last ? now - last : 0;
    last = now;
    save_screenshot(window);
    pass_notice(seconds);
    go(min(seconds, LONGEST_STEP));
    dance_pass(seconds);
    return draw(window, NULL);
}

static void run_shown(HWND window)
{
    ShowWindow(window, SW_SHOWDEFAULT);
    while (take_messages())
        if (!next_picture(window)) WaitMessage();
}

static void say_what_is_wrong(const wchar_t *data, UINT dpi)
{
    wchar_t names[MOST_FILES * (FILE_ROOM + 1)], says[4096] = L"";
    const wchar_t *unusable = private_files_unusable();
    int count = private_files_missing(data, text, names, _countof(names));
    if (count) _snwprintf_s(says, _countof(says), _TRUNCATE, L"Private files missing from %s:\n\n%s", data, names);
    size_t used = wcslen(says);
    if (unusable[0])
        _snwprintf_s(says + used, _countof(says) - used, _TRUNCATE, L"%sPrivate files in %s that cannot be used:\n\n%s", used ? L"\n\n" : L"", data, unusable);
    if (says[0]) faults = words_create((const wchar_t *const[]){ says }, 1, MulDiv(FAULT_LETTERS, (int)dpi, 96), MulDiv(FAULT_EDGE, (int)dpi, 96));
    wchar_t *next = NULL;
    for (wchar_t *name = wcstok_s(names, L"\n", &next); name; name = wcstok_s(NULL, L"\n", &next)) report_line("missing %ls", name);
}

/* Beside build/, in which the program lies, wherever it is started from. */
static void find_beside(const wchar_t *what, wchar_t path[MAX_PATH])
{
    wchar_t program[MAX_PATH], beside[MAX_PATH + 64];
    DWORD length = GetModuleFileNameW(NULL, program, MAX_PATH);
    if (!length || length == MAX_PATH) report_stop("The program's own path is too long.");
    *wcsrchr(program, L'\\') = 0;
    _snwprintf_s(beside, _countof(beside), _TRUNCATE, L"%s\\..\\%s", program, what);
    length = GetFullPathNameW(beside, MAX_PATH, path, NULL);
    if (!length || length >= MAX_PATH) report_stop("The path of %ls is too long.", what);
}

int WINAPI wWinMain(HINSTANCE self, HINSTANCE before, PWSTR line, int how)
{
    (void)self; (void)before; (void)line; (void)how;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    int count;
    wchar_t **words = CommandLineToArgvW(GetCommandLineW(), &count);
    const wchar_t *script = NULL, *folder = NULL, *data = NULL, *dance = NULL;
    for (int i = 1; words && i < count; i += 2) {
        const wchar_t **option = !wcscmp(words[i], L"--hidden") ? &script : !wcscmp(words[i], L"--out") ? &folder
                               : !wcscmp(words[i], L"--data") ? &data : !wcscmp(words[i], L"--dance") ? &dance : NULL;
        if (!option || i + 1 == count) report_stop("Options: --dance <file>, --data <folder>, --hidden <script> --out <folder>.");
        *option = words[i + 1];
    }
    if (!script != !folder) report_stop("--hidden and --out belong together.");
    wchar_t own_data[MAX_PATH], own_dance[MAX_PATH];
    if (!data) { find_beside(L"data", own_data); data = own_data; }
    if (!dance) { find_beside(FIRST_DANCE, own_dance); dance = own_dance; }

    if (!folder) find_beside(L"screenshots", screenshots);
    else if (!GetFullPathNameW(folder, _countof(screenshots), screenshots, NULL)) report_stop("The path of %ls is not valid.", folder);
    if (folder) {
        report_open(folder);
        script_open(script);
        speaker_choose(CARD_MADE_UP, 1);
    }
    text = dance_text_open(dance);
    camera = CAMERA_START;
    name_who_changes();
    keys_start(KEYS, _countof(KEYS));
    HWND window = open_window();
    gpu_start(window, report_hidden(), FLOOR_BACKGROUND);
    floor_start();
    glow_start();
    marks_start();
    axes_start();
    words_start();
    figure_start();
    dance_start(text, data);
    timeline_start(text, dance_length());
    for (int i = 0; i < text->dancer_count; i++)
        for (int k = 0; k < OUTFITS; k++)
            if (dance_character(i, k)) figures[i][k] = figure_create(dance_character(i, k), k == OUTFIT_DEFAULT ? NULL : figures[i][OUTFIT_DEFAULT]);
    say_what_is_wrong(data, letter_size(window));

    if (script) run_hidden(window, folder);
    else run_shown(window);

    gpu_finish();
    for (int i = 0; i < text->dancer_count; i++)
        for (int k = 0; k < OUTFITS; k++) figure_free(figures[i][k]);
    dance_stop();
    figure_stop();
    timeline_stop();
    keys_stop();
    words_free(&faults);
    words_free(&notice);
    words_stop();
    axes_stop();
    marks_stop();
    glow_stop();
    floor_stop();
    gpu_stop();
    return 0;
}
