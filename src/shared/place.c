/* place.c: where the project's folders and the dance lie, wherever a program is started from.
 * In:     where the program itself lies, which is build/ or build/tools/
 * Out:    paths, or in plain words why there is none
 * Test:   tests/5_play/test_start.c */
#include "place.h"
#include "dance_folder.h"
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

/* Whether what was found in dances/ is a dance: a text, or a folder with the_dance.c in it. */
static bool is_a_dance(const wchar_t *folder, const WIN32_FIND_DATAW *found)
{
    wchar_t inside[2 * MAX_PATH];
    const wchar_t *ending = wcsrchr(found->cFileName, L'.');
    if (!(found->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) return ending && !_wcsicmp(ending, L".txt");
    if (!wcscmp(found->cFileName, L".") || !wcscmp(found->cFileName, L"..")) return false;
    _snwprintf_s(inside, _countof(inside), _TRUNCATE, L"%s\\%s\\%s", folder, found->cFileName, THE_DANCE_FILE);
    return GetFileAttributesW(inside) != INVALID_FILE_ATTRIBUTES;
}

bool place_of_dance(wchar_t path[MAX_PATH], char why[REASON_ROOM])
{
    static const wchar_t ALL[] = L"\\*";
    wchar_t folder[MAX_PATH], all[MAX_PATH + _countof(ALL)];
    if (!place_beside(L"dances", folder, why)) return false;
    swprintf_s(all, _countof(all), L"%s%s", folder, ALL);
    int count = 0;
    bool fits = true;
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(all, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = fits && FindNextFileW(search, &found)) {
        if (!is_a_dance(folder, &found)) continue;
        fits = _snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, found.cFileName) >= 0;
        count++;
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    if (!fits) return refuse(why, "The path of %ls is too long.", found.cFileName);
    if (!count) return refuse(why, "There is no dance in %ls: neither a folder with a file %ls nor a text file. --dance <folder or file> names one that lies elsewhere.", folder, THE_DANCE_FILE);
    return count == 1 || refuse(why, "There are %d dances in %ls. --dance <folder or file> names the one to play.", count, folder);
}
