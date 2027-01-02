/* controls.c: the table of all keys, what each does, and what the mouse does.
 * In:     the window's messages of keys and mouse
 * Out:    where the camera is, what is hidden, and the dance told where to go on, and who is driven where
 * Test:   tests/5_play/test_review.c */
#include "controls.h"
#include "areas.h"
#include "cleaned.h"
#include "dance.h"
#include "hall.h"
#include "keys.h"
#include "notice.h"
#include "report.h"
#include "script.h"
#include "shutter.h"
#include "song.h"
#include "timeline.h"
#include "video.h"
#include <stdio.h>
#include <windowsx.h>

static const float GO_SPEED = 2;           /* m/s; across the stage in a few seconds */

static const float LENS_PER_NOTCH = 1.08f;    /* some 35 notches from the shortest to the longest */
static const float LENS_FOLLOWS = 0.08f;      /* s; in this time it does two thirds of the way to the lens that is asked for */
static const float SAME_LENS = 0.01f;         /* mm */

static struct camera camera;
static float asked_lens;                   /* mm; the camera's own glides there */
static bool bare;
static bool held[256];                     /* by virtual key */
static UINT dragging;                      /* MK_LBUTTON or MK_RBUTTON, or 0; on the stage, and not on the timeline */
static bool choosing;                      /* a moment on the timeline, by dragging along it */
static POINT mouse;
static int chosen = -1;                    /* the dancer whom the keys drive; -1 for none */
static bool mouse_is_here;

const struct camera *controls_camera(void) { return &camera; }
bool controls_bare(void) { return bare; }
const POINT *controls_mouse(void) { return mouse_is_here && !dragging && !bare ? &mouse : NULL; }

/* A drag belongs to where it began: along the timeline it leaves the camera alone, and on the stage the song. */
static void begin_drag(HWND window, UINT button, LPARAM place)
{
    POINT at = { GET_X_LPARAM(place), GET_Y_LPARAM(place) };
    if (choosing) return;
    enum timeline_part part = dragging || bare ? TIMELINE_NOT : timeline_hit(window_size_of(window), at);
    if (part != TIMELINE_NOT) {
        if (part != TIMELINE_MOMENTS || button != MK_LBUTTON) return;
        choosing = true;
        if (!report_hidden()) SetCapture(window);
        dance_go_to(timeline_moment(window_size_of(window), at.x), true);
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
    struct window_size size = window_size_of(window);
    mouse = to;
    if (dragging == MK_LBUTTON) camera_turn(&camera, right, down);
    else if (size.width > 0 && size.height > 0) camera_slide(&camera, right, down, areas_picture_in(size).view_height);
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
    if (choosing) dance_go_to(timeline_moment(window_size_of(window), mouse.x), true);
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

static const struct asked NOTHING = { 0 };
static void choose(int dancer)
{
    if (song_state() == SONG_PLAYS || chosen == dancer) return;
    if (chosen >= 0) dance_ask(chosen, NOTHING);    /* she stops where she is */
    chosen = dancer;
}
static void choose_first(void) { choose(0); }
static void choose_second(void) { choose(1); }
static void choose_third(void) { choose(2); }

static void show_or_hide_markings(void)
{
    notice_end();
    key_chooses();    /* the timeline goes away under the mouse */
    bare = !bare;
}

/* While the markings are hidden, F1 brings them back with the list: who does not remember H finds it there. */
static void show_or_hide_list(void)
{
    notice_end();
    if (!bare || !keys_shown()) keys_show_or_not();
    bare = false;
}

static void camera_home(void) { camera = CAMERA_START; asked_lens = camera.lens; }
void controls_lens(const float eye[3], const float target[3], float degrees, float roll) { camera_set(&camera, eye, target, degrees, roll); asked_lens = camera.lens; }

/* In whole mm, so that one that was liked can be had again. */
static void ask_lens(float lens) { asked_lens = min(max(roundf(lens), CAMERA_SHORTEST_LENS), CAMERA_LONGEST_LENS); }
static void lens_shorter(void) { ask_lens(asked_lens - 1); }
static void lens_longer(void) { ask_lens(asked_lens + 1); }

static void turn_wheel(float notches, bool with_control)
{
    if (with_control) ask_lens(asked_lens * powf(LENS_PER_NOTCH, notches));
    else camera_closer(&camera, notches);
}

/* What F2 to F4 say in the list. Empty for one who is not in this dance or has no other outfit: no line then. And one line for the keys that choose. */
static wchar_t changes[3][3 * TEXT_ROOM], choosing_keys[16], chooses[4 * TEXT_ROOM];
static void name_the_dancers(const struct dance_text *text)
{
    int count = min(text->dancer_count, _countof(changes));
    wcscpy_s(chooses, _countof(chooses), L"while the dance is stopped: chooses");
    for (int i = 0; i < count; i++) {
        wchar_t name[TEXT_ROOM];
        if (!MultiByteToWideChar(CP_UTF8, 0, text->dancers[i].name, -1, name, TEXT_ROOM)) continue;
        const struct dancer_text *who = &text->dancers[i];
        const wchar_t *into = !who->further_outfit ? L"Moonlit, or back" : who->outfit ? L"Moonlit, then into her further outfit, then back" : L"her other outfit, or back";
        if (who->outfit || who->further_outfit) swprintf_s(changes[i], _countof(changes[i]), L"changes %s into %s", name, into);
        size_t keys_used = wcslen(choosing_keys), used = wcslen(chooses);
        swprintf_s(choosing_keys + keys_used, _countof(choosing_keys) - keys_used, L"%s%d", i ? L", " : L"", i + 1);
        swprintf_s(chooses + used, _countof(chooses) - used, L"%s %s", !i ? L"" : i == count - 1 ? L" or" : L",", name);
    }
    wcscat_s(chooses, _countof(chooses), L", to drive her");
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
    { L"C", L"shows the clothes' colors as the game has them; again, and they are the cleaned ones", 'C', cleaned_show_or_not },
    { choosing_keys, chooses, '1', choose_first },
    { L"", L"", '2', choose_second },
    { L"", L"", '3', choose_third },
    { L"W, A, S, D", L"drive her away from the camera, left, towards it and right: she runs. With Ctrl she walks, with Shift she sprints" },
    { L"F5", L"hides the rehearsal video, so that the dance fills the window; and brings it back", VK_F5, video_show_or_not },
    { L"F8", L"shows the ray-traced stage, a concert hall; and brings the plain floor back", VK_F8, hall_show_or_not },
#ifdef WITH_DLSS
    { L"F9", L"has NVIDIA DLSS clean the ray-traced stage: fast; again, and fine; again, and it is our own cleaning", VK_F9, hall_clean_otherwise },
#endif
    { L"H", L"hides all lines, numbers and writing, and brings them back", 'H', show_or_hide_markings },
    { L"F12", L"saves a screenshot, with time, section, bar and camera in its corner", VK_F12, shutter_press },
    { L"Click or drag on the timeline", L"goes to that moment; the song is silent while you drag" },
    { L"Mouse over a section", L"tells its whole name, and what is accepted" },
    { L"Drag with the left button", L"turns the camera round the point it looks at" },
    { L"Drag with the right button", L"moves the camera sideways, up and down" },
    { L"Wheel", L"brings the camera closer, or takes it away; with Ctrl it changes the lens, from 14 to 200 mm" },
    { L"[ and ]", L"a shorter lens and a longer one, by 1 mm; held down, on and on. All stays as large, only the depth changes", VK_OEM_4, lens_shorter, KEY_GOES_ON },
    { L"", L"", VK_OEM_6, lens_longer, KEY_GOES_ON },
    { L"Arrows, Page Up, Page Down", L"move the camera forwards, back, left and right, and up and down, while held" },
    { L"Home", L"takes the camera back to where it began, and to its first lens", VK_HOME, camera_home },
};

void controls_start(const struct dance_text *text)
{
    camera_home();
    name_the_dancers(text);
    keys_start(KEYS, _countof(KEYS));
}

bool controls_message(HWND window, UINT message, WPARAM w, LPARAM l)
{
    switch (message) {
    case WM_KEYDOWN:
        held[w & 0xFF] = true;
        keys_press(w, held[VK_SHIFT], l & KEY_WAS_DOWN);
        return true;
    case WM_KEYUP: held[w & 0xFF] = false; return true;
    case WM_SYSKEYUP: held[w & 0xFF] = false; return false;       /* a key let go while Alt is held; Windows sees to the rest */
    case WM_KILLFOCUS: memset(held, 0, sizeof held); return true;    /* their release would go to another window */
    case WM_LBUTTONDOWN: begin_drag(window, MK_LBUTTON, l); return true;
    case WM_RBUTTONDOWN: begin_drag(window, MK_RBUTTON, l); return true;
    case WM_MOUSEMOVE: move_mouse(window, l); return true;
    case WM_MOUSELEAVE: mouse_is_here = false; return true;
    case WM_LBUTTONUP:
        if (choosing) { end_choosing(); ReleaseCapture(); }
        if (dragging == MK_LBUTTON) { dragging = 0; ReleaseCapture(); }
        return true;
    case WM_RBUTTONUP: if (dragging == MK_RBUTTON) { dragging = 0; ReleaseCapture(); } return true;
    case WM_CAPTURECHANGED: if ((HWND)l != window) { dragging = 0; end_choosing(); } return true;
    case WM_MOUSEWHEEL: turn_wheel((float)GET_WHEEL_DELTA_WPARAM(w) / WHEEL_DELTA, held[VK_CONTROL] || GET_KEYSTATE_WPARAM(w) & MK_CONTROL); return true;
    }
    return false;
}

/* W is away from the camera, and D to its right. */
static void drive_by_keys(void)
{
    if (chosen < 0) return;
    int right = held['D'] - held['A'], away = held['W'] - held['S'];
    struct asked asked = { .goes = right || away, .pace = held[VK_CONTROL] ? PACE_WALK : held[VK_SHIFT] ? PACE_SPRINT : PACE_RUN };
    float sine = sinf(camera.turn), cosine = cosf(camera.turn);
    if (asked.goes) asked.way = atan2f((float)-right * cosine - (float)away * sine, (float)right * sine - (float)away * cosine);
    dance_ask(chosen, asked);
}

static void follow_lens(float seconds)
{
    if (camera.lens == asked_lens) return;
    const float there = camera.lens * powf(asked_lens / camera.lens, 1 - expf(-seconds / LENS_FOLLOWS));
    camera_change_lens(&camera, fabsf(there - asked_lens) < SAME_LENS ? asked_lens : there);
}

void controls_pass(double seconds)
{
    float way = GO_SPEED * (float)seconds;
    follow_lens((float)seconds);
    drive_by_keys();
    camera_go(&camera, way * (float)(held[VK_RIGHT] - held[VK_LEFT]), way * (float)(held[VK_PRIOR] - held[VK_NEXT]),
              way * (float)(held[VK_UP] - held[VK_DOWN]));
}
