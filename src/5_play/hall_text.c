/* hall_text.c: reads a file of the stage as one text.
 * In:     the folder of the stage's files, and a name in it
 * Out:    its text, or in plain words why there is none
 * Test:   tests/5_play/test_hall_files.c */
#include "hall_text.h"
#include "memory.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

enum { LARGEST = 256 << 20 };    /* bytes; the game's own are below 2 MB */

char *hall_text(const wchar_t *folder, const char *name, char why[REASON_ROOM])
{
    wchar_t path[2 * MAX_PATH];
    LARGE_INTEGER size = { 0 };
    DWORD read = 0;
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%hs", folder, name) < 0) { refuse(why, "%s: its path is too long.", name); return NULL; }
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    char *text = file != INVALID_HANDLE_VALUE && GetFileSizeEx(file, &size) && size.QuadPart < LARGEST ? room_if_any((size_t)size.QuadPart + 1, 1) : NULL;
    bool whole = text && ReadFile(file, text, (DWORD)size.QuadPart, &read, NULL) && read == size.QuadPart;
    if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    if (whole) return text;
    free(text);
    refuse(why, "%s: it cannot be read.", name);
    return NULL;
}
