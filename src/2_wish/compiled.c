/* compiled.c: the code of a dance is compiled at once when somebody has changed it, so that a wish written there shows without build.cmd.
 * In:     the file with the code, or the_dance.c for all of its folder
 * Out:    its library, under a new name each time; or what the compiler says is wrong
 * Test:   tests/2_wish/test_wish_in_code.c
 *
 * Of a folder only the files are compiled that are newer than they were the last time, or all if one of its headers is. */
#include "compiled.h"
#include "dance_compile.h"
#include "dance_folder.h"
#include "place.h"
#include "result.h"
#include <omp.h>
#include <stdio.h>
#include <string.h>

/* What was compiled of a file or a folder. of: the time of the newest file in it; is_ours: made here, and not by build.cmd. */
static struct one { wchar_t source[MAX_PATH], library[MAX_PATH], objects[MAX_PATH]; FILETIME of, compiled; bool is_ours; } ones[MOST_FILES_OF_CODE];
static int count, made;
static double took;

static bool is_whole(const wchar_t *source)
{
    const wchar_t *file = wcsrchr(source, L'\\');
    return file && !_wcsicmp(file + 1, THE_DANCE_FILE);
}

/* Which of the sources have to be compiled anew: those written since, or all if a header was, or if none was compiled here yet. They come first then; how many these are is given back. */
static int newer_first(const struct one *one, const wchar_t *folder, wchar_t (*sources)[MAX_PATH], int all)
{
    static wchar_t kept[MOST_FILES_OF_CODE][MAX_PATH];
    FILETIME at, headers = { 0 };
    wchar_t which[MAX_PATH];
    WIN32_FIND_DATAW found;
    int newer = 0, others = 0;
    _snwprintf_s(which, MAX_PATH, _TRUNCATE, L"%s\\*.h", folder);
    HANDLE search = FindFirstFileW(which, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileW(search, &found)) if (CompareFileTime(&found.ftLastWriteTime, &headers) > 0) headers = found.ftLastWriteTime;
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    if (!one->is_ours || CompareFileTime(&headers, &one->compiled) > 0) return all;
    for (int i = 0; i < all; i++) {
        wchar_t object[2 * MAX_PATH], name[MAX_PATH];
        _wsplitpath_s(sources[i], NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
        swprintf_s(object, _countof(object), L"%s\\%s.obj", one->objects, name);
        const bool is_newer = !dance_file_written(sources[i], &at) || CompareFileTime(&at, &one->compiled) > 0 || !result_is_there(object);
        if (!is_newer) wcscpy_s(kept[others++], MAX_PATH, sources[i]);
        else if (newer++ != i) wcscpy_s(sources[newer - 1], MAX_PATH, sources[i]);
    }
    for (int i = 0; i < others; i++) wcscpy_s(sources[newer + i], MAX_PATH, kept[i]);
    return newer;
}

static bool compile(struct one *one, const wchar_t *source, const FILETIME *now, char *why)
{
    static wchar_t sources[MOST_FILES_OF_CODE][MAX_PATH];
    wchar_t wished[MAX_PATH], name[MAX_PATH], folder[MAX_PATH];
    int all = 1;
    wcsncpy_s(folder, MAX_PATH, source, wcsrchr(source, L'\\') - source);
    if (is_whole(source)) all = compile_sources(folder, sources); else wcscpy_s(sources[0], MAX_PATH, source);
    if (!all) return refuse(why, "it has more than %d files.", MOST_FILES_OF_CODE);
    _wsplitpath_s(is_whole(source) ? folder : source, NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
    if (!place_beside(L"build\\dances\\wished", wished, why)) return false;
    CreateDirectoryW(wished, NULL);
    if (_snwprintf_s(one->objects, MAX_PATH, _TRUNCATE, L"%s\\%s %lu", wished, name, GetCurrentProcessId()) < 0) return refuse(why, "its name is too long.");
    CreateDirectoryW(one->objects, NULL);
    const int newer = is_whole(source) ? newer_first(one, folder, sources, all) : all;
    if (newer && !compile_objects(sources, newer, one->objects, why)) return false;    /* those that were compiled before the one that is wrong are so once more the next time */
    wchar_t library[MAX_PATH];
    if (_snwprintf_s(library, MAX_PATH, _TRUNCATE, L"%s\\%s %lu %d.dll", wished, name, GetCurrentProcessId(), ++made) < 0) return refuse(why, "its name is too long.");
    if (!compile_library(sources, all, one->objects, library, why)) return false;
    if (one->is_ours) DeleteFileW(one->library);
    wcscpy_s(one->library, MAX_PATH, library);
    one->compiled = *now;
    one->is_ours = true;
    return true;
}

static bool find(const wchar_t *source, wchar_t library[MAX_PATH], char *why)
{
    int i = 0;
    wchar_t folder[MAX_PATH];
    char because[REASON_ROOM];
    FILETIME now;
    while (i < count && _wcsicmp(ones[i].source, source)) i++;
    wcsncpy_s(folder, MAX_PATH, source, wcsrchr(source, L'\\') - source);
    if (!(is_whole(source) ? dance_folder_newest(folder, &now) : dance_code_newest(source, &now))) return refuse(why, "there is no such file.");
    if (i < count && !CompareFileTime(&now, &ones[i].of)) { wcscpy_s(library, MAX_PATH, ones[i].library); return true; }
    if (i == MOST_FILES_OF_CODE) return refuse(why, "there are too many files with code.");
    struct one *one = &ones[i];
    if (i == count && dance_code_built(source, one->library, because)) one->is_ours = false;
    else {
        const double began = omp_get_wtime();
        if (!compile(one, source, &now, why)) return false;
        took += omp_get_wtime() - began;
    }
    if (i == count) count++;
    one->of = now;
    wcscpy_s(one->source, MAX_PATH, source);
    wcscpy_s(library, MAX_PATH, one->library);
    return true;
}

void compiled_begin(void) { dance_code_found_by(find); }

double compiled_took(void)
{
    const double so_long = took;
    took = 0;
    return so_long;
}

void compiled_end(void)
{
    for (int i = 0; i < MOST_FILES_OF_CODE; i++) {
        if (ones[i].is_ours) DeleteFileW(ones[i].library);
        if (ones[i].objects[0]) result_forget(ones[i].objects);
    }
}
