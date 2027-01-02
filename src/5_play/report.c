/* report.c: writes down what the viewer shows, and tells why it stops.
 * In:     the folder of a hidden run, and lines of text
 * Out:    shown.txt in that folder, or a box on the screen; and lines on the console
 * Test:   tests/5_play/test_start.c */
#include "report.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *shown;
static void (*at_stop)(void);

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
    _lock_file(shown);    /* no other line gets into this one */
    va_start(values, format);
    vfprintf(shown, format, values);
    va_end(values);
    fputc('\n', shown);
    fflush(shown);
    _unlock_file(shown);
}

/* This is a program with a window, so it has no console. That of who started it is taken for this one line and let go of again: whoever closes it would end the viewer too. */
static void on_console(const char *line, DWORD length)
{
    if (!AttachConsole(ATTACH_PARENT_PROCESS)) return;
    HANDLE console = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    DWORD written;
    if (console != INVALID_HANDLE_VALUE) {
        WriteFile(console, line, length, &written, NULL);
        CloseHandle(console);
    }
    FreeConsole();
}
void report_say(const char *format, ...)
{
    char line[1024];
    va_list values;
    va_start(values, format);
    int length = _vsnprintf_s(line, sizeof line - 1, _TRUNCATE, format, values);
    va_end(values);
    if (length < 0) length = (int)strlen(line);
    line[length++] = '\n';
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD written, kind = out && out != INVALID_HANDLE_VALUE ? GetFileType(out) : FILE_TYPE_UNKNOWN;
    if (kind == FILE_TYPE_DISK || kind == FILE_TYPE_PIPE) WriteFile(out, line, (DWORD)length, &written, NULL);
    else on_console(line, (DWORD)length);
}

void report_leave(int code)
{
    fflush(NULL);
    TerminateProcess(GetCurrentProcess(), (UINT)code);
    abort();    /* never reached */
}

void report_at_stop(void (*do_this)(void)) { at_stop = do_this; }

void report_stop(const char *format, ...)
{
    char reason[1024];
    va_list values;
    va_start(values, format);
    _vsnprintf_s(reason, sizeof reason, _TRUNCATE, format, values);
    va_end(values);
    if (shown) report_line("stopped: %s", reason);
    else MessageBoxA(NULL, reason, PROGRAM_NAME, MB_OK | MB_ICONERROR);
    void (*const first)(void) = at_stop;
    at_stop = NULL;                        /* if it comes here itself, the program ends all the same */
    if (first) first();
    report_leave(1);
}
