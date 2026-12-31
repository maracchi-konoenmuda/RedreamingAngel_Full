/* main.c: the review room: opens the window and shows the stage, picture after picture.
 * In:     a dance's text file, the private files in data/, keys and mouse; or, hidden, a script (see README.md in this folder)
 * Out:    the window; or, hidden, shown.txt and pictures
 * Test:   tests/5_play/test_start.c */
#include "areas.h"
#include "axes.h"
#include "cleaned.h"
#include "controls.h"
#include "dance.h"
#include "figure.h"
#include "film.h"
#include "floor.h"
#include "glow.h"
#include "gpu.h"
#include "hall.h"
#include "keys.h"
#include "marks.h"
#include "memory.h"
#include "notice.h"
#include "picture.h"
#include "place.h"
#include "private_files.h"
#include "report.h"
#include "script.h"
#include "sheet.h"
#include "shutter.h"
#include "song.h"
#include "speaker.h"
#include "timeline.h"
#include "times.h"
#include "video.h"
#include "words.h"
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>

enum { WINDOW_WIDTH = 1280, WINDOW_HEIGHT = 720 };    /* the shape of the video, and fits on any screen */
enum { FRAME_DRAG_TIMER = 1 };
enum { FAULT_LETTERS = 20, FAULT_EDGE = 14 };    /* pixels, on a screen of 96 dots per inch */
enum { PICTURES_BEFORE_A_FILM = 8 };       /* twice as many as it takes until a jump is no longer seen */
enum { MOST_WAITS = 3 };                   /* for the rehearsal video, for one picture. The second is for what the song went on by during the first, so its frame is
                                              nearly always there; a third for a computer that is busy. Then the moment waited for last is shown, or this could go on for ever */

static const struct dance_text *text;
static struct figure *figures[MOST_DANCERS][OUTFITS_WORN];    /* all of them from the start, so that a change halts nothing; NULL for one whose file is not there */
static struct words faults;                /* of the private files; nothing if there are none */
static wchar_t missing[MOST_FILES * (FILE_ROOM + 1)];    /* a line for each */
static const wchar_t *data;                /* the folder of the private files */

static bool next_picture(HWND window);

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l)
{
    if (controls_message(window, message, w, l)) return 0;
    switch (message) {
    case WM_SYSCOMMAND:                                           /* Alt alone would open a menu and halt the picture */
        if ((w & 0xFFF0) == SC_KEYMENU && !l) return 0;
        break;
    /* While the window is dragged by its frame, Windows runs a loop of its own; a timer goes on drawing in it. */
    case WM_ENTERSIZEMOVE: SetTimer(window, FRAME_DRAG_TIMER, USER_TIMER_MINIMUM, NULL); return 0;
    case WM_EXITSIZEMOVE: KillTimer(window, FRAME_DRAG_TIMER); return 0;
    case WM_TIMER: next_picture(window); return 0;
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
                       .hCursor = LoadCursorW(NULL, IDC_ARROW), .lpszClassName = L"" PROGRAM_NAME };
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

/* What lies over the stage and the dancers. corner: in a screenshot, in place of the list and of all that is said to the one at the window. */
static void draw_writing(ID3D12GraphicsCommandList *list, struct window_size window, const struct words *corner)
{
    if (!hall_shown()) axes_draw(list, controls_camera(), window);
    if (!corner && keys_shown() && !notice_words()) keys_draw(list, window, timeline_top(window));
    timeline_draw(list, window, (struct timeline_now){ song_at(), dance_speed()->name, dance_repeats(), controls_mouse(), controls_camera()->lens });
    /* All of these begin in the same corner; one at a time can be read. */
    if (corner) words_draw(corner, list, window.width, window.height);
    else if (!keys_shown() && !notice_words()) words_draw(&faults, list, window.width, window.height);
}

struct writing { struct window_size window; const struct words *corner; };

static void write_over(ID3D12GraphicsCommandList *list, const void *with)
{
    const struct writing *w = with;
    if (!controls_bare()) draw_writing(list, w->window, w->corner);
    if (!w->corner && notice_words()) words_draw(notice_words(), list, w->window.width, w->window.height);
}

/* So that each hidden run gives the same pictures. Who looks at the window does not wait: there the chests begin to give way while the dance goes on, and so they do where a run keeps real time. */
static void wait_for_chests(void)
{
    if (!report_hidden() || script_in_real_time()) return;
    const double since = times_now();
    dance_wait_for_chests();
    times_waited(since);
}

/* The same for the ray-traced stage: only who looks at the window goes on without it until it is read. */
static void go_on_with_hall(HWND window)
{
    const struct window_size size = window_size_of(window);
    if (size.width > 0 && size.height > 0) hall_pass(size, report_hidden() && !script_in_real_time());
}

static void draw_all(struct window_size window, const struct words *corner)
{
    wait_for_chests();
    const struct pose *poses[MOST_DANCERS] = { 0 };
    const struct dent *dents[MOST_DANCERS] = { 0 };
    struct figure *worn[MOST_DANCERS] = { 0 };
    for (int i = 0; i < text->dancer_count; i++) {
        if ((worn[i] = figures[i][dance_outfit(i)]) == NULL) continue;
        poses[i] = dance_pose(i);
        dents[i] = dance_dent(i, poses[i]);
    }
    if (sheet_is_chosen()) {
        uint32_t bones[MOST_DANCERS] = { 0 };
        for (int i = 0; i < text->dancer_count; i++) if (worn[i]) bones[i] = dance_character(i, dance_outfit(i))->bone_count;
        sheet_draw(window, text, worn, poses, dents, bones);
        return;
    }
    struct writing writing = { window, corner };
    const struct areas areas = areas_of(window);
    const bool in_hall = hall_fits(window, areas_picture(areas));
    picture_draw(&(struct picture){
        .window = window, .areas = areas, .camera = controls_camera(), .dancers = text->dancer_count, .figures = worn, .poses = poses, .dents = dents,
        .in_hall = in_hall, .beat = hall_beat_at(text, song_at()), .with_marks = !controls_bare(), .write = write_over, .with = &writing,
    });
}

/* Gives back false when the window has no size, as while it is minimized. */
static bool has_size(struct window_size w) { return w.width > 0 && w.height > 0; }

static bool draw(struct window_size window, const wchar_t *picture)
{
    if (!has_size(window)) return false;
    draw_all(window, NULL);
    gpu_end(picture);
    return true;
}

static void take_screenshot(HWND window)    /* if one is wanted */
{
    struct window_size size = window_size_of(window);
    if (has_size(size)) shutter_take(size, controls_camera(), controls_bare(), draw_all);
}

static void write_down(HWND window, double moment)
{
    struct camera_view v = camera_look(controls_camera());
    const float *target = controls_camera()->target;
    report_line("moment %.4f", moment);
    if (script_in_real_time()) report_line("clock %.4f", times_now());
    report_line("camera eye %.4f %.4f %.4f target %.4f %.4f %.4f view %.4f", v.eye[0], v.eye[1], v.eye[2],
                target[0], target[1], target[2], camera_degrees(controls_camera(), areas_picture_in(window_size_of(window))));
    wchar_t title[TEXT_ROOM];
    char in_utf8[3 * TEXT_ROOM];    /* a letter of 16 bits takes at most 3 bytes */
    GetWindowTextW(window, title, _countof(title));
    WideCharToMultiByte(CP_UTF8, 0, title, -1, in_utf8, sizeof in_utf8, NULL, NULL);
    report_line("title %s", in_utf8);
    dance_write_down();
    cleaned_write_down();
    hall_write_down();
    timeline_write_down(window_size_of(window), song_at(), controls_mouse());
    video_write_down();
    report_line("keys %s", keys_shown() && !controls_bare() ? "shown" : "hidden");
    report_line("markings %s", controls_bare() ? "hidden" : "shown");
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

static void find_missing(void)
{
    const wchar_t *end;
    private_files_missing(data, text, missing, _countof(missing));
    for (const wchar_t *name = missing; *name; name = *end ? end + 1 : end) {
        end = name + wcscspn(name, L"\n");
        report_line("missing %.*ls", (int)(end - name), name);
    }
}

static void say_what_is_wrong(HWND window)
{
    UINT dpi = window_size_of(window).dots_per_inch;
    wchar_t says[4096] = L"";
    const wchar_t *unusable = private_files_unusable();
    if (missing[0]) _snwprintf_s(says, _countof(says), _TRUNCATE, L"Private files missing from %s:\n\n%s", data, missing);
    size_t used = wcslen(says);
    if (unusable[0])
        _snwprintf_s(says + used, _countof(says) - used, _TRUNCATE, L"%sPrivate files in %s that cannot be used:\n\n%s", used ? L"\n\n" : L"", data, unusable);
    if (says[0]) faults = words_create((const wchar_t *const[]){ says }, 1, MulDiv(FAULT_LETTERS, (int)dpi, 96), MulDiv(FAULT_EDGE, (int)dpi, 96));
}

/* Waits for the rehearsal video's frame of the song's moment. The song goes on meanwhile, so then its moment is taken anew: dance and video always
 * show the same one. last: when the song's moment was taken; NULL in a hidden run, whose time stands still meanwhile, unless a real sound card says how far
 * the song has come. */
static void wait_for_frame(HWND window, double *last)
{
    enum video_wait came = VIDEO_READY;
    for (int waits = 1; (came = video_wait_for(song_at(), dance_repeated())) == VIDEO_WAITED && waits < MOST_WAITS; waits++) {
        double now = times_now();
        dance_pass(last ? now - *last : 0);
        if (last) *last = now;
    }
    if (came != VIDEO_BROKEN) return;
    gpu_finish();    /* the words may still be under way to the window */
    words_free(&faults);
    say_what_is_wrong(window);
}

/* Its first picture has no others before it to build on: so on the ray-traced stage light is gathered first, while the dance is stopped there. */
static void begin_film(HWND window, const char *what)
{
    const struct window_size size = window_size_of(window);
    film_begin(what, size.width, size.height);
    wait_for_frame(window, NULL);
    for (int i = 0; hall_shown() && i < PICTURES_BEFORE_A_FILM; i++) draw(size, NULL);
    film_roll();
}

/* The next picture of a film, if one is being made. */
static bool draw_for_film(struct window_size window)
{
    if (!film_runs() || !has_size(window)) return false;
    draw_all(window, NULL);
    gpu_end_unseen(film_take);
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
    double moment = 0, rate = script_rate(), rate_began = 0;    /* the last: the moment from which on there are so many pictures a second */
    int at_rate = 0;    /* pictures since then */
    bool drawn = false;    /* this moment, for a picture that is kept: drawn once more, it would build on itself, and be cleaner than when nobody keeps one */
    while (take_messages()) {
        char name[SCRIPT_NAME];
        wchar_t path[MAX_PATH];
        enum script_step step = script_play(moment, window, name);
        go_on_with_hall(window);
        wait_for_frame(window, NULL);
        take_screenshot(window);
        switch (step) {
        case SCRIPT_WRITE: write_down(window, moment); break;
        case SCRIPT_FEET: dance_write_feet(); break;
        case SCRIPT_SWING: dance_write_swing(); break;
        case SCRIPT_CHESTS:
            wait_for_chests();
            dance_write_chests();
            break;
        case SCRIPT_KEYS: keys_write_down(); break;
        case SCRIPT_NUMBERS: if (!hall_shown()) marks_write_down(controls_camera(), window_size_of(window)); break;
        case SCRIPT_SECTIONS: timeline_write_sections(window_size_of(window)); break;
        case SCRIPT_TIMES:
            times_write_down();
            report_line("holds %.1f MB of the card's memory", (double)gpu_holds() / (1 << 20));
            break;
        case SCRIPT_SHEET:
            if (!sheet_choose(name, text->dancer_count)) report_stop("\"sheet %s\": it needs \"off\", or how bright the ground is, who stands where and which side is seen, such as \"255 -2- behind\".", name);
            break;
        case SCRIPT_FILM: begin_film(window, name); break;
        case SCRIPT_RECORD:
            in_folder(folder, name, L"raw", path);
            speaker_record(path);
            break;
        case SCRIPT_PICTURE:
            in_folder(folder, name, L"bmp", path);
            if (!draw(window_size_of(window), path)) report_stop("Picture %s: the window has no size.", name);
            drawn = true;
            report_line("picture %s", name);
            break;
        case SCRIPT_END:
            if (!film_runs()) return;    /* a film is made to its end */
            /* fall through */
        case SCRIPT_GO_ON:
            if (draw_for_film(window_size_of(window)) || drawn || draw(window_size_of(window), NULL)) times_picture();
            drawn = false;
            if (rate != script_rate()) { rate = script_rate(); rate_began = moment; at_rate = 0; }
            controls_pass(1 / rate);
            notice_pass(1 / rate);
            moment = rate_began + ++at_rate / rate;    /* not added up picture by picture, so that it stays exact */
            double since = times_now();
            while (script_in_real_time() && times_now() - began < moment) Sleep(1);
            times_waited(since);
            dance_pass(1 / rate);
        }
    }
}

/* Moves the camera and the dance by the time since the last picture, and draws the next. */
static bool next_picture(HWND window)
{
    static double last;
    if (!last) last = times_now();
    go_on_with_hall(window);
    wait_for_frame(window, &last);
    take_screenshot(window);
    double now = times_now(), seconds = now - last;
    last = now;
    notice_pass(seconds);
    controls_pass(min(seconds, LONGEST_STEP));
    dance_pass(seconds);
    wait_for_frame(window, &last);
    return draw(window_size_of(window), NULL);
}

static void run_shown(HWND window)
{
    ShowWindow(window, SW_SHOWDEFAULT);
    while (take_messages())
        if (!next_picture(window)) WaitMessage();
}

static void without_memory(void) { report_stop("There is not enough memory."); }

int WINAPI wWinMain(HINSTANCE self, HINSTANCE before, PWSTR line, int how)
{
    (void)self; (void)before; (void)line; (void)how;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    memory_ends_by(without_memory);

    int count;
    wchar_t **words = CommandLineToArgvW(GetCommandLineW(), &count);
    const wchar_t *script = NULL, *folder = NULL, *dance = NULL;
    for (int i = 1; words && i < count; i += 2) {
        const wchar_t **option = !wcscmp(words[i], L"--hidden") ? &script : !wcscmp(words[i], L"--out") ? &folder
                               : !wcscmp(words[i], L"--data") ? &data : !wcscmp(words[i], L"--dance") ? &dance : NULL;
        if (!option || i + 1 == count) report_stop("Options: --dance <file>, --data <folder>, --hidden <script> --out <folder>.");
        *option = words[i + 1];
    }
    if (!script != !folder) report_stop("--hidden and --out belong together.");
    wchar_t own_data[MAX_PATH], own_dance[MAX_PATH], screenshots[MAX_PATH];
    char why[REASON_ROOM];
    if (!data) {
        if (!place_beside(L"data", own_data, why)) report_stop("%s", why);
        data = own_data;
    }

    if (!folder && !place_beside(L"screenshots", screenshots, why)) report_stop("%s", why);
    if (folder && !GetFullPathNameW(folder, _countof(screenshots), screenshots, NULL)) report_stop("The path of %ls is not valid.", folder);
    if (folder) {
        report_open(folder);
        script_open(script);
        speaker_choose(CARD_MADE_UP, 1);
    }
    if (!dance) {                       /* after report_open, so that a hidden run opens no box */
        if (!place_of_dance(own_dance, why)) report_stop("%s", why);
        dance = own_dance;
    }
    text = dance_text_open(dance, why);
    if (!text) report_stop("The dance's text file: %s (%ls)", why, dance);    /* the path last, as it may be long */
    shutter_start(text, screenshots);
    film_start(text, screenshots);
    controls_start(text);
    HWND window = open_window();
    gpu_start(window, report_hidden(), FLOOR_BACKGROUND);
    floor_start();
    glow_start();
    marks_start();
    axes_start();
    words_start();
    figure_start();
    dance_start(text, data);
    cleaned_start(text, data);
    hall_start(text, data, figures);
    timeline_start(text, dance_length());
    for (int i = 0; i < text->dancer_count; i++)
        for (int k = 0; k < OUTFITS_WORN; k++)
            if (dance_character(i, k)) figures[i][k] = figure_create(dance_character(i, k), k == OUTFIT_DEFAULT ? NULL : figures[i][OUTFIT_DEFAULT]);
    video_start(text, data);
    find_missing();
    say_what_is_wrong(window);
    dance_begin_chests();

    if (script) run_hidden(window, folder);
    else run_shown(window);

    gpu_finish();
    hall_stop();
    for (int i = 0; i < text->dancer_count; i++)
        for (int k = 0; k < OUTFITS_WORN; k++) figure_free(figures[i][k]);
    video_stop();
    const bool all_left = dance_stop();
    figure_stop();
    timeline_stop();
    keys_stop();
    words_free(&faults);
    notice_stop();
    words_stop();
    axes_stop();
    marks_stop();
    glow_stop();
    floor_stop();
    gpu_stop();
    if (!all_left) {
        report_line("left while a chest was still being worked out");
        report_leave(0);
    }
    return 0;
}
