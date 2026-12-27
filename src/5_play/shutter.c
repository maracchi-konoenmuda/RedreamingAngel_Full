/* shutter.c: takes a screenshot when F12 is pressed, and says for a moment where it is.
 * In:     that F12 is pressed, and how to draw what is seen
 * Out:    the screenshot, with words in its corner; a notice for the window
 * Test:   tests/5_play/test_screenshot.c */
#include "shutter.h"
#include "report.h"
#include "screenshot.h"
#include "song.h"
#include <stdio.h>
#include <string.h>

enum { LETTERS = 15, SMALLEST_LETTERS = 9, EDGE = 10 };    /* units, as the list of keys has them */
static const double NOTICE_SECONDS = 5;    /* long enough to read a path */

static const struct dance_text *text;
static const wchar_t *folder;
static bool pressed;
static struct words notice;                /* where the last screenshot was saved */
static double notice_left;                 /* s */
static wchar_t said[SAID_ROOM];

void shutter_start(const struct dance_text *of, const wchar_t *into) { text = of; folder = into; }
void shutter_press(void) { pressed = true; }

static struct words in_corner(const wchar_t *what, struct window_size window)
{
    return words_that_fit((const wchar_t *const[]){ what }, 1, LETTERS, SMALLEST_LETTERS, EDGE, window, window.height);
}

static void end_notice(void)
{
    if (notice.letters) gpu_finish();
    words_free(&notice);
    notice_left = 0;
}
void shutter_stop(void) { end_notice(); }
void shutter_end_notice(void) { notice_left = 0; }
const struct words *shutter_notice(void) { return notice.letters ? &notice : NULL; }

void shutter_pass(double seconds)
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
    screenshot_save(folder, text, song_at(), pixels, width, height, row_bytes, said);
}

/* Without markings there are no words in the corner. */
void shutter_take(struct window_size window, const struct camera *camera, bool bare, void (*draw)(struct window_size window, const struct words *corner))
{
    if (!pressed) return;
    pressed = false;
    wchar_t about[ABOUT_ROOM];
    screenshot_about(text, song_at(), camera, about);
    struct words corner = in_corner(about, window);
    draw(window, &corner);
    gpu_end_unseen(take_pixels);
    gpu_finish();
    words_free(&corner);
    if (!bare) report_words("screenshot says", about, " | ");

    end_notice();
    notice = in_corner(said, window);
    notice_left = NOTICE_SECONDS;
    report_words("notice", said, " ");
}
