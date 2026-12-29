/* script.c: plays the script of a hidden run, line by line.
 * In:     a text file; README.md in this folder lists its words
 * Out:    the same window messages that a hand would cause
 * Test:   tests/5_play/test_start.c */
#include "script.h"
#include "controls.h"
#include "dance.h"
#include "film.h"
#include "gpu.h"
#include "report.h"
#include "speaker.h"
#include <stdio.h>
#include <string.h>

static const double SAME_MOMENT = 1e-6;    /* s; moments such as 0.1 are not exact in binary */
enum { DRAG_START = 100 };                 /* pixels from the corner; only the way from here counts */
enum { FURTHEST_DRAG = 10000 };            /* pixels; a mouse message holds 16 bits */

/* Letters, digits and F1 to F24 need no line here. */
static const struct { const char *name; WPARAM key; } KEYS[] = {
    { "Up", VK_UP }, { "Down", VK_DOWN }, { "Left", VK_LEFT }, { "Right", VK_RIGHT },
    { "PageUp", VK_PRIOR }, { "PageDown", VK_NEXT }, { "Home", VK_HOME }, { "Alt", VK_MENU },
    { "Shift", VK_SHIFT }, { "Ctrl", VK_CONTROL }, { "Space", VK_SPACE },
    { ",", VK_OEM_COMMA }, { ".", VK_OEM_PERIOD }, { "-", VK_OEM_MINUS }, { "=", VK_OEM_PLUS },
};

static FILE *script;
static int number;            /* of the line that was read last */
static double due;            /* its moment */
static char word[16], rest[128];
static bool real_time;
static double rate = 60;      /* pictures a second, until a script says otherwise: as many as an ordinary screen shows, and frames of the dance */
static bool waiting, ended;   /* the line is read, but not played yet; there are no more */

void script_open(const wchar_t *path)
{
    script = _wfopen(path, L"r");
    if (!script) report_stop("Cannot open the script %ls.", path);
}

static bool read_line(void)
{
    char line[256];
    while (fgets(line, sizeof line, script)) {
        number++;
        char first = line[strspn(line, " \t\r\n")];
        if (!first || first == '#') continue;
        double moment;
        rest[0] = 0;
        if (sscanf(line, "%lf %15s %127[^\r\n]", &moment, word, rest) < 2)
            report_stop("Script, line %d: a moment and a word are needed.", number);
        if (!(moment >= due)) report_stop("Script, line %d: its moment is before that of the line above.", number);
        due = moment;
        return true;
    }
    return false;
}

static WPARAM key_named(const char *name)
{
    for (int i = 0; i < _countof(KEYS); i++)
        if (!strcmp(KEYS[i].name, name)) return KEYS[i].key;
    if (!name[1] && (name[0] >= 'A' && name[0] <= 'Z' || name[0] >= '0' && name[0] <= '9')) return name[0];    /* Windows numbers these as their letters */
    int number_of_f;
    char after;
    if (sscanf(name, "F%d%c", &number_of_f, &after) == 1 && number_of_f >= 1 && number_of_f <= 24) return VK_F1 + number_of_f - 1;
    report_stop("Script, line %d: there is no key \"%s\".", number, name);
}

static void send_key(HWND window, bool down)
{
    static bool alt;            /* while it is held, Windows sends every key by another message */
    static bool is_down[256];
    WPARAM key = key_named(rest);
    if (key == VK_MENU) alt = down;
    bool with_alt = alt || key == VK_MENU;
    SendMessageW(window, down ? with_alt ? WM_SYSKEYDOWN : WM_KEYDOWN : with_alt ? WM_SYSKEYUP : WM_KEYUP, key,
                 down && is_down[key] ? KEY_WAS_DOWN : 0);
    is_down[key] = down;
}

static void drag(HWND window)
{
    char button[8];
    int right, down;
    if (sscanf(rest, "%7s %d %d", button, &right, &down) != 3 || (strcmp(button, "left") && strcmp(button, "right"))
        || abs(right) > FURTHEST_DRAG || abs(down) > FURTHEST_DRAG)
        report_stop("Script, line %d: drag needs left or right, and how many pixels right and down.", number);
    bool left = !strcmp(button, "left");
    WPARAM held = left ? MK_LBUTTON : MK_RBUTTON;
    LPARAM from = MAKELPARAM(DRAG_START, DRAG_START), to = MAKELPARAM(DRAG_START + right, DRAG_START + down);
    SendMessageW(window, left ? WM_LBUTTONDOWN : WM_RBUTTONDOWN, held, from);
    SendMessageW(window, WM_MOUSEMOVE, held, to);
    SendMessageW(window, left ? WM_LBUTTONUP : WM_RBUTTONUP, 0, to);
}

static void move_mouse(HWND window)
{
    static bool down;    /* the left button */
    char what[8];
    int x, y;
    if (sscanf(rest, "%7s %d %d", what, &x, &y) != 3 || (strcmp(what, "to") && strcmp(what, "down") && strcmp(what, "up"))
        || abs(x) > FURTHEST_DRAG || abs(y) > FURTHEST_DRAG)
        report_stop("Script, line %d: mouse needs to, down or up, and a place in pixels.", number);
    SendMessageW(window, WM_MOUSEMOVE, down ? MK_LBUTTON : 0, MAKELPARAM(x, y));
    if (!strcmp(what, "to")) return;
    down = !strcmp(what, "down");
    SendMessageW(window, down ? WM_LBUTTONDOWN : WM_LBUTTONUP, down ? MK_LBUTTON : 0, MAKELPARAM(x, y));
}

static void resize(HWND window)
{
    int width, height;
    if (sscanf(rest, "%d %d", &width, &height) != 2) report_stop("Script, line %d: size needs a width and a height.", number);
    SetWindowPos(window, NULL, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static void choose_card(void)
{
    double runs = 1;
    bool real = !strcmp(rest, "real"), none = !strcmp(rest, "none");
    if (!real && !none && (sscanf(rest, "%lf", &runs) != 1 || !(runs > 0)))
        report_stop("Script, line %d: card needs real, none, or how fast a made-up one runs.", number);
    speaker_choose(real ? CARD_REAL : none ? CARD_NONE : CARD_MADE_UP, runs);
    real_time = real;
}

static void choose_rate(void)
{
    if (sscanf(rest, "%lf", &rate) != 1 || !(rate >= 1)) report_stop("Script, line %d: rate needs how many pictures a second there are, 1 or more.", number);
}
double script_rate(void) { return rate; }

bool script_in_real_time(void) { return real_time; }

static void set_stage(void)
{
    float color[4] = { 0, 0, 0, 1 };
    if (sscanf(rest, "%f %f %f", &color[0], &color[1], &color[2]) != 3) report_stop("Script, line %d: stage needs red, green and blue from 0 to 1.", number);
    film_stage(color);
    gpu_ground(color);
}

static void set_effects(void)
{
    struct film_look look;
    if (sscanf(rest, "%f %f %f %d", &look.strength, &look.aperture, &look.focus, &look.samples) != 4 || look.focus <= 0 || look.samples < 1)
        report_stop("Script, line %d: effects needs a strength, the lens's opening and focus in metres, and a number of pictures.", number);
    film_look(look);
}

static void set_only(void)
{
    unsigned dancers = 0;
    for (const char *at = rest; ; ) {
        int who, read;
        if (sscanf(at, "%d%n", &who, &read) != 1) break;
        if (who < 1 || who > 31) report_stop("Script, line %d: only needs the places of dancers, from 1 on, or nothing for all.", number);
        dancers |= 1u << (who - 1);
        at += read;
    }
    film_only(dancers);
}

static void set_lens(void)
{
    float v[8];
    if (sscanf(rest, "%f %f %f %f %f %f %f %f", v, v + 1, v + 2, v + 3, v + 4, v + 5, v + 6, v + 7) != 8)
        report_stop("Script, line %d: lens needs eye, target, height of the view and roll.", number);
    controls_lens(v);
}

enum script_step script_play(double moment, HWND window, char name[SCRIPT_NAME])
{
    for (;;) {
        if (!waiting && !ended) { waiting = read_line(); ended = !waiting; }
        if (ended) return SCRIPT_END;
        if (due > moment + SAME_MOMENT) return SCRIPT_GO_ON;
        waiting = false;

        if (!strcmp(word, "press")) send_key(window, true);
        else if (!strcmp(word, "release")) send_key(window, false);
        else if (!strcmp(word, "key")) {
            send_key(window, true);
            send_key(window, false);
        } else if (!strcmp(word, "drag")) drag(window);
        else if (!strcmp(word, "mouse")) move_mouse(window);
        else if (!strcmp(word, "wheel")) {
            int notches;
            if (sscanf(rest, "%d", &notches) != 1 || abs(notches) > SHRT_MAX / WHEEL_DELTA)
                report_stop("Script, line %d: wheel needs a number of notches.", number);
            SendMessageW(window, WM_MOUSEWHEEL, MAKEWPARAM(0, notches * WHEEL_DELTA), 0);
        } else if (!strcmp(word, "size")) resize(window);
        else if (!strcmp(word, "lens")) set_lens();
        else if (!strcmp(word, "stage")) set_stage();
        else if (!strcmp(word, "effects")) set_effects();
        else if (!strcmp(word, "only")) set_only();
        else if (!strcmp(word, "joints")) dance_write_joints();
        else if (!strcmp(word, "card")) choose_card();
        else if (!strcmp(word, "write")) return SCRIPT_WRITE;
        else if (!strcmp(word, "feet")) return SCRIPT_FEET;
        else if (!strcmp(word, "swing")) return SCRIPT_SWING;
        else if (!strcmp(word, "chests")) return SCRIPT_CHESTS;
        else if (!strcmp(word, "rate")) choose_rate();
        else if (!strcmp(word, "keys")) return SCRIPT_KEYS;
        else if (!strcmp(word, "numbers")) return SCRIPT_NUMBERS;
        else if (!strcmp(word, "sections")) return SCRIPT_SECTIONS;
        else if (!strcmp(word, "times")) return SCRIPT_TIMES;
        else if (!strcmp(word, "sheet")) {
            strncpy_s(name, SCRIPT_NAME, rest, _TRUNCATE);
            return SCRIPT_SHEET;
        }
        else if (!strcmp(word, "picture") || !strcmp(word, "record")) {
            if (sscanf_s(rest, "%s", name, SCRIPT_NAME) != 1 || strpbrk(name, "\\/:")) report_stop("Script, line %d: %s needs a name.", number, word);
            return !strcmp(word, "picture") ? SCRIPT_PICTURE : SCRIPT_RECORD;
        } else report_stop("Script, line %d: there is no word \"%s\".", number, word);
    }
}
