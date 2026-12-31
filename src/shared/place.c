/* place.c: where the project's folders and the dance's text file lie, wherever a program is started from.
 * In:     where the program itself lies, which is build/ or build/tools/
 * Out:    paths, or in plain words why there is none
 * Test:   tests/5_play/test_start.c */
#include "place.h"
#include <stdio.h>

bool place_beside(const wchar_t *what, wchar_t path[MAX_PATH], char why[REASON_ROOM])
{
    wchar_t program[MAX_PATH], beside[MAX_PATH + 64];
    DWORD length = GetModuleFileNameW(NULL, program, MAX_PATH);
    if (!length || length == MAX_PATH) return refuse(why, "The program's own path is too long.");
    *wcsrchr(program, L'\\') = 0;
    const wchar_t *folder = wcsrchr(program, L'\\');
    const bool is_tool = folder && !_wcsicmp(folder + 1, L"tools");    /* the tools lie one folder deeper than the viewer */
    _snwprintf_s(beside, _countof(beside), _TRUNCATE, L"%s\\..\\%s%s", program, is_tool ? L"..\\" : L"", what);
    length = GetFullPathNameW(beside, MAX_PATH, path, NULL);
    return (length && length < MAX_PATH) || refuse(why, "The path of %ls is too long.", what);
}

bool place_of_dance(wchar_t path[MAX_PATH], char why[REASON_ROOM])
{
    static const wchar_t ALL[] = L"\\*", ENDING[] = L".txt";
    wchar_t folder[MAX_PATH], all[MAX_PATH + _countof(ALL) + _countof(ENDING)];
    if (!place_beside(L"dances", folder, why)) return false;
    swprintf_s(all, _countof(all), L"%s%s%s", folder, ALL, ENDING);
    int count = 0;
    bool fits = true;
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(all, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = fits && FindNextFileW(search, &found)) {
        const wchar_t *ending = wcsrchr(found.cFileName, L'.');
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY || !ending || _wcsicmp(ending, ENDING)) continue;    /* Windows finds a.txt1 too */
        fits = _snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, found.cFileName) >= 0;
        count++;
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    if (!fits) return refuse(why, "The path of %ls is too long.", found.cFileName);
    if (!count) return refuse(why, "There is no dance's text file in %ls. --dance <file> names one that lies elsewhere.", folder);
    return count == 1 || refuse(why, "There are %d dances' text files in %ls. --dance <file> names the one to play.", count, folder);
}
