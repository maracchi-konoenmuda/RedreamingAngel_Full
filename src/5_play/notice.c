/* notice.c: a few words in the window's corner that go away by themselves.
 * In:     what is to be said
 * Out:    the words, for as long as it takes to read them
 * Test:   tests/5_play/test_screenshot.c */
#include "notice.h"
#include "report.h"
#include <stdio.h>
#include <string.h>

enum { LETTERS = 15, SMALLEST_LETTERS = 9, EDGE = 10 };    /* units, as the list of keys has them */
enum { LONGEST = 1200 };                   /* letters: a path and a sentence */
static const double SECONDS = 5;           /* long enough to read a path */

static struct words notice;
static double left;                        /* s */

struct words notice_in_corner(const wchar_t *what, struct window_size window)
{
    return words_that_fit((const wchar_t *const[]){ what }, 1, LETTERS, SMALLEST_LETTERS, EDGE, window, window.height);
}

void notice_stop(void)
{
    if (notice.letters) gpu_finish();
    words_free(&notice);
    left = 0;
}
void notice_end(void) { left = 0; }
const struct words *notice_words(void) { return notice.letters ? &notice : NULL; }

void notice_pass(double seconds)
{
    left -= seconds;
    if (notice.letters && left <= 0) notice_stop();
}

void notice_write_down(const char *as, const wchar_t *what, const char *between)
{
    char line[3 * LONGEST], in_utf8[3 * LONGEST];    /* a letter of 16 bits takes at most 3 bytes */
    size_t used = 0;
    WideCharToMultiByte(CP_UTF8, 0, what, -1, in_utf8, sizeof in_utf8, NULL, NULL);
    line[0] = 0;
    for (char *next = NULL, *piece = strtok_s(in_utf8, "\n", &next); piece; piece = strtok_s(NULL, "\n", &next))
        used += (size_t)max(0, _snprintf_s(line + used, sizeof line - used, _TRUNCATE, "%s%s", used ? between : "", piece));
    report_line("%s %s", as, line);
}

void notice_say(const wchar_t *what, struct window_size window)
{
    notice_stop();
    notice = notice_in_corner(what, window);
    left = SECONDS;
    notice_write_down("notice", what, " ");
}
