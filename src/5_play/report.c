/* report.c: writes down what the viewer shows, and tells why it stops.
 * In:     the folder of a hidden run, and lines of text
 * Out:    shown.txt in that folder, or a box on the screen
 * Test:   tests/5_play/test_start.c */
#include "report.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static FILE *shown;

void report_open(const wchar_t *folder)
{
    wchar_t path[MAX_PATH];
    if (_snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\shown.txt", folder) < 0) report_stop("The path of --out is too long.");
    CreateDirectoryW(folder, NULL);
    shown = _wfopen(path, L"wb");
    if (!shown) report_stop("Cannot write %ls.", path);
}

bool report_hidden(void) { return shown != NULL; }

void report_line(const char *format, ...)
{
    if (!shown) return;
    va_list values;
    va_start(values, format);
    vfprintf(shown, format, values);
    va_end(values);
    fputc('\n', shown);
    fflush(shown);
}

void report_stop(const char *format, ...)
{
    char reason[1024];
    va_list values;
    va_start(values, format);
    _vsnprintf_s(reason, sizeof reason, _TRUNCATE, format, values);
    va_end(values);
    if (shown) report_line("stopped: %s", reason);
    else MessageBoxA(NULL, reason, "ReDreaming Angel", MB_OK | MB_ICONERROR);
    exit(1);
}
