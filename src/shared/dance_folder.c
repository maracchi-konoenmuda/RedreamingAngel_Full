/* dance_folder.c: where the code of a dance lies, whichever way it was named: by its folder, by the_dance.c in it, or by the record beside a made dance.
 * In:     what --dance said, a whole path
 * Out:    the folder, and the library that was made of all its .c files; or in plain words why there is none
 * Test:   tests/shared/test_whole_dance.c */
#include "dance_folder.h"
#include "bytes.h"
#include "dance_code.h"
#include "dance_record.h"
#include "place.h"
#include <stdio.h>
#include <string.h>

const wchar_t THE_DANCE_FILE[] = L"the_dance.c", RECORD_ENDING[] = L".made";
static const wchar_t LIBRARY[] = L"the_dance.dll";

static const wchar_t *name_in(const wchar_t *path)    /* what stands behind its last \ or / */
{
    const wchar_t *name = path + wcslen(path);
    while (name > path && !wcschr(L"\\/", name[-1])) name--;
    return name;
}
static bool ends_with(const wchar_t *path, const wchar_t *ending)
{
    const size_t length = wcslen(path), of = wcslen(ending);
    return length > of && !_wcsicmp(path + length - of, ending);
}
static bool is_folder(const wchar_t *path)
{
    const DWORD is = GetFileAttributesW(path);
    return is != INVALID_FILE_ATTRIBUTES && is & FILE_ATTRIBUTE_DIRECTORY;
}

bool dance_folder_of(const wchar_t *dance, enum dance_named *named, wchar_t folder[MAX_PATH], char why[REASON_ROOM])
{
    folder[0] = 0;
    *named = is_folder(dance) || !_wcsicmp(name_in(dance), THE_DANCE_FILE) ? NAMED_BY_ITS_FOLDER : ends_with(dance, RECORD_ENDING) ? NAMED_BY_A_RECORD : NAMED_BY_A_TEXT;
    if (*named == NAMED_BY_A_TEXT) return true;
    wchar_t whole[MAX_PATH];
    const DWORD length = GetFullPathNameW(dance, MAX_PATH, whole, NULL);
    if (!length || length >= MAX_PATH) return refuse(why, "the path of %ls is too long.", dance);
    if (*named == NAMED_BY_A_RECORD) return dance_record_folder(whole, folder, why);
    if (!is_folder(whole)) *(wchar_t *)name_in(whole) = 0;
    for (size_t last = wcslen(whole); last > 3 && wcschr(L"\\/", whole[last - 1]); last--) whole[last - 1] = 0;
    wcscpy_s(folder, MAX_PATH, whole);
    return true;
}

/* ---- The files in it ---- */

bool dance_file_written(const wchar_t *path, FILETIME *at)
{
    WIN32_FILE_ATTRIBUTE_DATA is;
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &is)) return false;
    *at = is.ftLastWriteTime;
    return true;
}

typedef bool takes_file(const wchar_t *path, const wchar_t *name, void *with);
static bool each_file(const wchar_t *folder, const wchar_t *which, takes_file *take, void *with)    /* false as soon as one could not be taken */
{
    wchar_t all[MAX_PATH], path[MAX_PATH];
    WIN32_FIND_DATAW found = { 0 };
    bool right = _snwprintf_s(all, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, which) >= 0;
    HANDLE search = right ? FindFirstFileW(all, &found) : INVALID_HANDLE_VALUE;
    for (BOOL more = search != INVALID_HANDLE_VALUE; right && more; more = FindNextFileW(search, &found)) {
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        right = _snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, found.cFileName) >= 0 && take(path, found.cFileName, with);
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return right;
}

struct newest { FILETIME at; bool is_there; };
static bool take_time(const wchar_t *path, const wchar_t *name, void *with)
{
    struct newest *n = with;
    FILETIME at;
    (void)name;
    if (dance_file_written(path, &at) && (!n->is_there || CompareFileTime(&at, &n->at) > 0)) *n = (struct newest){ at, true };
    return true;
}
bool dance_folder_newest(const wchar_t *folder, FILETIME *written)
{
    struct newest n = { 0 };
    each_file(folder, L"*.c", take_time, &n);
    if (!n.is_there) return false;
    each_file(folder, L"*.h", take_time, &n);
    *written = n.at;
    return true;
}

/* A made dance is called as the one in dances\ that it came from: so each goes by its own library, and never by that of the other. */
bool dance_folder_library(const wchar_t *folder, wchar_t library[MAX_PATH], char why[REASON_ROOM])
{
    static const wchar_t *const GROUPS[] = { L"dances", L"outfits" };    /* what an outfit is made of lies and is compiled in the same way */
    wchar_t of[MAX_PATH], own[MAX_PATH], beside[MAX_PATH];
    for (int i = 0; i < _countof(GROUPS); i++) {
        if (_snwprintf_s(of, MAX_PATH, _TRUNCATE, L"%s\\%s", GROUPS[i], name_in(folder)) < 0 || !place_beside(of, own, why)) return refuse(why, "the path of %ls is too long.", folder);
        if (!_wcsicmp(own, folder)) return _snwprintf_s(beside, MAX_PATH, _TRUNCATE, L"build\\%s.dll", of) >= 0 && place_beside(beside, library, why);
    }
    return _snwprintf_s(library, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, LIBRARY) >= 0 || refuse(why, "the path of %ls is too long.", folder);
}

bool dance_folder_built(const wchar_t *folder, wchar_t library[MAX_PATH], char why[REASON_ROOM])
{
    static const char HOW[] = "run build.cmd, or build\\tools\\into_code.exe --compile with this folder.";
    FILETIME source_at, library_at;
    if (!dance_folder_newest(folder, &source_at)) return refuse(why, "there is no code of a dance in %ls.", folder);
    if (!dance_folder_library(folder, library, why)) return false;
    if (!dance_file_written(library, &library_at)) return refuse(why, "the code in %ls was not compiled yet: %s", folder, HOW);
    return CompareFileTime(&source_at, &library_at) <= 0 || refuse(why, "the code in %ls was changed after it was compiled: %s", folder, HOW);
}

/* ---- Beside a made dance ---- */

void dance_record_name(const wchar_t *dance, wchar_t name[MAX_PATH])
{
    enum dance_named named;
    wchar_t folder[MAX_PATH];
    char why[REASON_ROOM];
    wcscpy_s(name, MAX_PATH, name_in(dance));
    if (ends_with(dance, RECORD_ENDING) || !dance_folder_of(dance, &named, folder, why) || named != NAMED_BY_ITS_FOLDER) return;
    swprintf_s(name, MAX_PATH, L"%s%s", name_in(folder), RECORD_ENDING);
}

/* The same file under a second name where that is enough: what is only passed on is read and deleted, and nobody writes into it. */
static bool copy(const wchar_t *from, const wchar_t *folder, const wchar_t *name, char *why)
{
    wchar_t to[MAX_PATH];
    if (_snwprintf_s(to, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, name) < 0) return refuse(why, "the path of %ls in %ls is too long.", name, folder);
    if (is_passed_on() && CreateHardLinkW(to, from, NULL)) return true;
    return CopyFileW(from, to, TRUE) || refuse(why, "%ls cannot be copied (error %lu).", from, GetLastError());    /* a copy keeps the time at which it was written: so its library is still the newer one */
}
struct going { const wchar_t *to; char *why; };
static bool take_along(const wchar_t *path, const wchar_t *name, void *with) { const struct going *g = with; return copy(path, g->to, name, g->why); }

bool dance_folder_goes_along(const wchar_t *folder, const wchar_t *library, const wchar_t *to, char why[REASON_ROOM])
{
    static const wchar_t *const ALL_BUT_LIBRARIES[] = { L"*.c", L"*.h", L"*.txt" };    /* .txt: lines that are no code yet */
    struct going going = { to, why };
    refuse(why, "the path of %ls is too long.", folder);     /* what else may be wrong says so itself */
    if (!CreateDirectoryW(to, NULL)) return refuse(why, "%ls cannot be made (error %lu).", to, GetLastError());
    for (int i = 0; i < _countof(ALL_BUT_LIBRARIES); i++) if (!each_file(folder, ALL_BUT_LIBRARIES[i], take_along, &going)) return false;
    return copy(library, to, LIBRARY, why);
}
