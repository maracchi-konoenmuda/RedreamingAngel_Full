/* main.c: the review room: opens the window, takes keys and mouse, and shows the stage.
 * In:     the private files in data/, keys and mouse; or, hidden, a script (see README.md in this folder)
 * Out:    the window; or, hidden, shown.txt and pictures
 * Test:   tests/5_play/test_start.c */
#include "axes.h"
#include "camera.h"
#include "dance.h"
#include "figure.h"
#include "floor.h"
#include "gpu.h"
#include "private_files.h"
#include "report.h"
#include "script.h"
#include "speaker.h"
#include "times.h"
#include "words.h"
#include <shellapi.h>
#include <stdlib.h>
#include <windowsx.h>

enum { WINDOW_WIDTH = 1280, WINDOW_HEIGHT = 720 };    /* the shape of the video, and fits on any screen */
enum { FRAME_DRAG_TIMER = 1 };
enum { KEY_WAS_DOWN = 1 << 30 };           /* in what Windows says of a key */
static const float GO_SPEED = 2;           /* m/s; across the stage in a few seconds */
static const double SCRIPT_RATE = 60;      /* pictures a second in a hidden run, however long each takes */
static const double LONGEST_STEP = 0.1;    /* s; after a halt the camera goes on from where it is, without a leap */

static struct camera camera;
static struct figure *figures[DANCERS];     /* NULL for one whose file is not there */
static bool held[256];                     /* by virtual key */
static UINT dragging;                      /* MK_LBUTTON or MK_RBUTTON, or 0 */
static POINT mouse;

static bool next_picture(HWND window);

static void begin_drag(HWND window, UINT button, LPARAM place)
{
    dragging = button;
    mouse = (POINT){ GET_X_LPARAM(place), GET_Y_LPARAM(place) };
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

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l)
{
    switch (message) {
    case WM_KEYDOWN:
        held[w & 0xFF] = true;
        if (w == VK_HOME) camera = CAMERA_START;
        if (l & KEY_WAS_DOWN) return 0;                           /* Windows repeats a key that is held */
        if (w == VK_F6) dance_begin();
        if (w == VK_SPACE) dance_pause_or_go_on();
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
    case WM_MOUSEMOVE: if (dragging) drag(window, l); return 0;
    case WM_LBUTTONUP: if (dragging == MK_LBUTTON) { dragging = 0; ReleaseCapture(); } return 0;
    case WM_RBUTTONUP: if (dragging == MK_RBUTTON) { dragging = 0; ReleaseCapture(); } return 0;
    case WM_CAPTURECHANGED: if ((HWND)l != window) dragging = 0; return 0;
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
    /* A hidden window has no frame, so that a script's sizes are exactly those of the pictures. */
    HWND window = CreateWindowExW(0, kind.lpszClassName, L"ReDreaming Angel", report_hidden() ? WS_POPUP : WS_OVERLAPPEDWINDOW,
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

/* In dots per inch. Hidden, it is the same on every computer. */
static UINT letter_size(HWND window) { return report_hidden() ? 96 : GetDpiForWindow(window); }

/* Gives back false when the window has no size, as while it is minimized. */
static bool draw(HWND window, const wchar_t *picture)
{
    RECT inside;
    GetClientRect(window, &inside);
    if (inside.right <= 0 || inside.bottom <= 0) return false;
    ID3D12GraphicsCommandList *list = gpu_begin(inside.right, inside.bottom, FLOOR_BACKGROUND);
    float width_by_height = (float)inside.right / (float)inside.bottom;
    struct camera_view view = camera_look(&camera);
    bool from_below = view.eye[1] < 0;    /* then the floor's dots are before her */
    if (!from_below) floor_draw(list, &camera, width_by_height);
    const struct pose *poses[DANCERS] = { 0 };
    for (int i = 0; i < DANCERS; i++) if (figures[i]) poses[i] = dance_pose(i);
    figures_draw(list, DANCERS, figures, poses, &camera, width_by_height);
    if (from_below) floor_draw(list, &camera, width_by_height);
    axes_draw(list, &camera, inside.right, inside.bottom, letter_size(window));
    words_draw(list, inside.right, inside.bottom);
    gpu_end(picture);
    return true;
}

static void write_down(double moment)
{
    struct camera_view v = camera_look(&camera);
    report_line("moment %.4f", moment);
    report_line("camera eye %.4f %.4f %.4f target %.4f %.4f %.4f view %.1f", v.eye[0], v.eye[1], v.eye[2],
                camera.target[0], camera.target[1], camera.target[2], CAMERA_VIEW_DEGREES);
    dance_write_down();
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

static void run_hidden(HWND window, const wchar_t *folder)
{
    double began = times_now();
    times_begin();
    for (int frame = 0; take_messages();) {
        double moment = frame / SCRIPT_RATE;
        char name[PICTURE_NAME];
        wchar_t path[MAX_PATH];
        switch (script_play(moment, window, name)) {
        case SCRIPT_END: return;
        case SCRIPT_WRITE: write_down(moment); break;
        case SCRIPT_TIMES: times_write_down(); break;
        case SCRIPT_PICTURE:
            if (_snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%hs.bmp", folder, name) < 0) report_stop("The path of picture %s is too long.", name);
            if (!draw(window, path)) report_stop("Picture %s: the window has no size.", name);
            report_line("picture %s", name);
            break;
        case SCRIPT_GO_ON:
            if (draw(window, NULL)) times_picture();
            go(1 / SCRIPT_RATE);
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
    wchar_t names[1024], text[4096] = L"";
    const wchar_t *unusable = private_files_unusable();
    int count = private_files_missing(data, names, _countof(names));
    if (count) _snwprintf_s(text, _countof(text), _TRUNCATE, L"Private files missing from %s:\n\n%s", data, names);
    size_t used = wcslen(text);
    if (unusable[0])
        _snwprintf_s(text + used, _countof(text) - used, _TRUNCATE, L"%sPrivate files in %s that cannot be used:\n\n%s", used ? L"\n\n" : L"", data, unusable);
    words_start(text, dpi);
    wchar_t *next = NULL;
    for (wchar_t *name = wcstok_s(names, L"\n", &next); name; name = wcstok_s(NULL, L"\n", &next)) report_line("missing %ls", name);
}

static void default_data(wchar_t data[MAX_PATH])    /* beside build/, in which the program lies */
{
    wchar_t program[MAX_PATH], beside[MAX_PATH + 16];
    DWORD length = GetModuleFileNameW(NULL, program, MAX_PATH);
    if (!length || length == MAX_PATH) report_stop("The program's own path is too long.");
    *wcsrchr(program, L'\\') = 0;
    _snwprintf_s(beside, _countof(beside), _TRUNCATE, L"%s\\..\\data", program);
    length = GetFullPathNameW(beside, MAX_PATH, data, NULL);
    if (!length || length >= MAX_PATH) report_stop("The path of the data folder is too long.");
}

int WINAPI wWinMain(HINSTANCE self, HINSTANCE before, PWSTR line, int how)
{
    (void)self; (void)before; (void)line; (void)how;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    int count;
    wchar_t **words = CommandLineToArgvW(GetCommandLineW(), &count);
    const wchar_t *script = NULL, *folder = NULL, *data = NULL;
    for (int i = 1; words && i < count; i += 2) {
        const wchar_t **option = !wcscmp(words[i], L"--hidden") ? &script : !wcscmp(words[i], L"--out") ? &folder
                               : !wcscmp(words[i], L"--data") ? &data : NULL;
        if (!option || i + 1 == count) report_stop("Options: --data <folder>, --hidden <script> --out <folder>.");
        *option = words[i + 1];
    }
    if (!script != !folder) report_stop("--hidden and --out belong together.");
    wchar_t beside[MAX_PATH];
    if (!data) { default_data(beside); data = beside; }

    if (folder) {
        report_open(folder);
        script_open(script);
        speaker_choose(CARD_MADE_UP, 1);
    }
    camera = CAMERA_START;
    HWND window = open_window();
    gpu_start(window, report_hidden());
    floor_start();
    axes_start();
    figure_start();
    dance_start(data);
    for (int i = 0; i < DANCERS; i++) if (dance_character(i)) figures[i] = figure_create(dance_character(i));
    say_what_is_wrong(data, letter_size(window));

    if (script) run_hidden(window, folder);
    else run_shown(window);

    gpu_finish();
    for (int i = 0; i < DANCERS; i++) figure_free(figures[i]);
    dance_stop();
    figure_stop();
    words_stop();
    axes_stop();
    floor_stop();
    gpu_stop();
    return 0;
}
