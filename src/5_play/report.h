/* report.h: how the viewer says what it shows, and why it stops.
 * In:     the folder of a hidden run, and lines of text
 * Out:    shown.txt in that folder; without one, only a reason to stop is told, in a box; and lines on the console
 * Test:   tests/5_play/test_start.c */
#pragma once
#include <stdbool.h>
#include <wchar.h>

#define PROGRAM_NAME "RedreamingAngel"    /* the program's own, not a dance's: it stands over the box, and Windows knows its windows by it */

void report_open(const wchar_t *folder);
bool report_hidden(void);                    /* true in a hidden run */
void report_line(const char *format, ...);   /* any thread may write one */
void report_say(const char *format, ...);    /* a line for whoever started the program from a console, or has its words go into a file; nobody else sees it. It is no part of shown.txt, as it may be another in each run */
__declspec(noreturn) void report_stop(const char *format, ...);
void report_at_stop(void (*do_this)(void));             /* what report_stop still does, once the reason is told: only what must not be left behind */
__declspec(noreturn) void report_leave(int code);    /* ends the program at once, whatever its threads are at. The usual end would take their locks from them and then wait for these, as the graphics card's library does */
