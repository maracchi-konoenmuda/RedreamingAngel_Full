/* said.c: what a step said, in short.
 * In:     all that its program printed
 * Out:    the lines that somebody has to know, on the screen; which frames it worked on
 * Test:   tests/8_make/test_make.c */
#include "said.h"
#include "said_words.h"
#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

enum { TOLD = 3, WIDE = 150 };                               /* usual lines of a step, and letters of each: with that a section fits on a screen */
static const char *const MATTERS[] = { SAYS_STILL, SAYS_NOTHING, SAYS_STAYS, SAYS_BUT_FOR, SAYS_COMES_LATER, SAYS_GOES_EARLIER, SAYS_WAS_ANOTHER, SAYS_TOO_SHORT, SAYS_SLIDES, SAYS_BENT, SAYS_WITHOUT_CARD };

static bool holds(const char *line, size_t length, const char *what)
{
    size_t n = strlen(what);
    for (size_t i = 0; i + n <= length; i++) if (!strncmp(line + i, what, n)) return true;
    return false;
}

static bool was_said(const char *said, const char *line, size_t length)    /* the same line before; clear tells what is left once before the chest and once after it */
{
    for (const char *at = said; at < line; at += strcspn(at, "\n") + 1) if (!strncmp(at, line, length)) return true;
    return false;
}

void said_tell(const char *said, bool only_faults)
{
    int told = 0, left = 0;
    bool of_a_fault = false;
    for (const char *line = said; *line;) {
        size_t length = strcspn(line, "\r\n");
        bool indented = line[0] == ' ', matters = false;
        if (only_faults) {
            if (!indented) of_a_fault = isdigit((unsigned char)line[0]) && holds(line, length, SAYS_FAULT);
            matters = of_a_fault || (!indented && (holds(line, length, SAYS_FAULTS_AT_LAST) || holds(line, length, SAYS_WELL_AT_LAST)));
        } else for (int i = 0; i < _countof(MATTERS); i++) matters = matters || holds(line, length, MATTERS[i]);
        if (matters && !was_said(said, line, length)) printf("  %.*s\n", (int)length, line);
        else if (indented && !matters && !only_faults) {
            if (told++ < TOLD) printf("  %.*s%s\n", (int)min(length, WIDE), line, length > WIDE ? " ..." : "");
            else left++;
        }
        line += length;
        line += strspn(line, "\r\n");
    }
    if (left) printf("    ... and %d more line%s\n", left, left > 1 ? "s" : "");
}

struct frames said_frames(const char *said)
{
    struct frames f;
    for (const char *at = said; (at = strstr(at, ": frames ")) != NULL; at++) if (sscanf_s(at, ": frames %d to %d", &f.first, &f.last) == 2) return f;
    return (struct frames){ 0, -1 };
}
