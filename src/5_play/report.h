/* report.h: how the viewer says what it shows, and why it stops.
 * In:     the folder of a hidden run, and lines of text
 * Out:    shown.txt in that folder; without one, only a reason to stop is told, in a box
 * Test:   tests/5_play/test_start.c */
#pragma once
#include <stdbool.h>
#include <wchar.h>

#define PROGRAM_NAME "RedreamingAngel"    /* the program's own, not a dance's: it stands over the box, and Windows knows its windows by it */

void report_open(const wchar_t *folder);
bool report_hidden(void);                    /* true in a hidden run */
void report_line(const char *format, ...);
__declspec(noreturn) void report_stop(const char *format, ...);
