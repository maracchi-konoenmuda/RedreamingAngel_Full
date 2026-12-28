/* work.c: the programs of the steps, started one after another: each is given what the one before it made, which is deleted as soon as nobody needs it.
 *         The large files of what is on the way lie in memory (src/shared/in_memory.h), and only the texts beside them in a folder.
 * In:     a step's program and options; the dance's text it all begins with
 * Out:    what the program said, how long it took and how much of that the graphics card; at the end one folder with the result, and none of those on the way
 * Test:   tests/8_make/test_make.c */
#include "work.h"
#include "bytes.h"
#include "in_memory.h"
#include "memory.h"
#include "run.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const wchar_t ROOM[] = L"on the way", KEPT[] = L"before the changes", READ_AGAIN[] = L"read again", PART[] = L".part", LOG[] = L"said.log";
enum { COMMAND_ROOM = 4 * PATH_ROOM };

/* A folder with all that is in it. */
static void delete_folder(const wchar_t *folder)
{
    wchar_t path[2 * PATH_ROOM];
    WIN32_FIND_DATAW found;
    swprintf_s(path, _countof(path), L"%s\\*", folder);
    HANDLE search = FindFirstFileW(path, &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        if (!wcscmp(found.cFileName, L".") || !wcscmp(found.cFileName, L"..")) continue;
        if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s\\%s", folder, found.cFileName) < 0) continue;
        if (found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue;    /* what lies behind it is not ours */
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) delete_folder(path); else DeleteFileW(path);
    } while (FindNextFileW(search, &found));
    FindClose(search);
    RemoveDirectoryW(folder);
}

static void delete_with_part(const wchar_t *folder)
{
    wchar_t part[PATH_ROOM];
    swprintf_s(part, PATH_ROOM, L"%s%s", folder, PART);
    in_memory_drop(folder);
    in_memory_drop(part);
    delete_folder(folder);
    delete_folder(part);
}

static void name_beside(const struct work *w, const wchar_t *what, int nth, wchar_t path[PATH_ROOM])
{
    if (nth) swprintf_s(path, PATH_ROOM, L"%s, %s %d", w->into, what, nth + 1); else swprintf_s(path, PATH_ROOM, L"%s, %s", w->into, what);
}

static bool is_free_folder(const wchar_t *path, char *why)
{
    wchar_t part[PATH_ROOM];
    if (_snwprintf_s(part, PATH_ROOM, _TRUNCATE, L"%s%s", path, PART) < 0) return refuse(why, "the path of %ls is too long.", path);
    if (result_is_there(path)) return refuse(why, "%ls is there already, and nothing is written over. Choose another folder by --into.", path);
    return !result_is_there(part) || refuse(why, "%ls is left from a run that was broken off, or another one is at work there. If none is, delete that folder.", part);
}

bool work_begin(struct work *w, const wchar_t *data, const wchar_t *dance, const wchar_t *into, int kept, int readings, char *why)
{
    wchar_t room[PATH_ROOM], path[PATH_ROOM];
    if (!result_path(into, w->into, why)) return false;
    wcscpy_s(w->data, _countof(w->data), data);
    wcscpy_s(w->dance, PATH_ROOM, dance);
    const wchar_t *file = wcsrchr(dance, L'\\');
    wcscpy_s(w->file, _countof(w->file), file ? file + 1 : dance);
    GetModuleFileNameW(NULL, w->programs, _countof(w->programs));
    *wcsrchr(w->programs, L'\\') = 0;
    if (!is_free_folder(w->into, why)) return false;
    for (int i = 0; i < kept; i++) { name_beside(w, KEPT, i, path); if (!is_free_folder(path, why)) return false; }
    for (int i = 0; i < readings; i++) { name_beside(w, READ_AGAIN, i, path); if (!is_free_folder(path, why)) return false; }
    swprintf_s(room, PATH_ROOM, L"%s, %s", w->into, ROOM);
    if (!result_path(room, w->room, why) || !result_begin(w->into, w->room, why)) return false;
    swprintf_s(w->log, PATH_ROOM, L"%s\\%s", w->room, LOG);
    return w->begun = true;
}

static long long log_size(const struct work *w)
{
    WIN32_FILE_ATTRIBUTE_DATA is;
    return GetFileAttributesExW(w->log, GetFileExInfoStandard, &is) ? (long long)is.nFileSizeHigh << 32 | is.nFileSizeLow : 0;
}
static void take_said(struct work *w, long long from)
{
    long long size = log_size(w) - from;
    free(w->said);
    w->said = room_for((size_t)size + 1, 1);
    FILE *file = _wfopen(w->log, L"rb");
    if (file && !_fseeki64(file, from, SEEK_SET)) w->said[fread(w->said, 1, (size_t)size, file)] = 0;
    if (file) fclose(file);
}
static void last_words(const char *said, char last[REASON_ROOM])
{
    size_t end = strlen(said), from;
    while (end && strchr("\r\n ", said[end - 1])) end--;
    for (from = end; from && said[from - 1] != '\n';) from--;
    strncpy_s(last, REASON_ROOM, said + from, min(end - from, REASON_ROOM / 2));    /* more is said around it */
}

bool work_folder(struct work *w, enum comes_out what, wchar_t to[PATH_ROOM], char *why)
{
    if (what == IT_IS_THE_RESULT) wcscpy_s(to, PATH_ROOM, w->into);
    else if (what == IT_IS_KEPT) name_beside(w, KEPT, w->kept, to);
    else if (what == IT_IS_A_READING) name_beside(w, READ_AGAIN, w->readings, to);
    else swprintf_s(to, PATH_ROOM, L"%s\\%d", w->room, w->steps + 1);
    if (!is_free_folder(to, why)) return false;              /* somebody else may have come meanwhile */
    w->steps += what == IT_IS_PASSED_ON;
    w->kept += what == IT_IS_KEPT;
    w->readings += what == IT_IS_A_READING;
    w->result_is_ours |= what == IT_IS_THE_RESULT;
    return true;
}

void work_hand_on(struct work *w, enum comes_out what, const wchar_t *to)
{
    if (what == IT_IS_A_READING) { wcscpy_s(w->reading, PATH_ROOM, to); return; }
    if (w->on_the_way[0]) delete_with_part(w->on_the_way);
    wcscpy_s(w->on_the_way, PATH_ROOM, what == IT_IS_PASSED_ON ? to : L"");
    swprintf_s(w->dance, PATH_ROOM, L"%s\\%s", to, w->file);
    w->done = what == IT_IS_THE_RESULT;
}

bool work_do(struct work *w, const wchar_t *program, const wchar_t *options, const char *section, enum comes_out what, char *why)
{
    wchar_t command[COMMAND_ROOM], to[PATH_ROOM] = L"", into[PATH_ROOM + 16] = L"";
    char because[REASON_ROOM], last[REASON_ROOM];
    LARGE_INTEGER began, ended, each;
    w->ran = false;
    if (what != NOTHING_COMES_OUT && !work_folder(w, what, to, why)) return false;
    if (to[0]) swprintf_s(into, _countof(into), L" --into \"%s\"", to);
    if (_snwprintf_s(command, COMMAND_ROOM, _TRUNCATE, L"\"%s\\%s.exe\"%s --data \"%s\" --dance \"%s\"%s \"%hs\"", w->programs, program, options, w->data, w->dance, into, section) < 0) return refuse(why, "the paths are too long for a command.");
    SetEnvironmentVariableW(PASSED_ON, what == IT_IS_PASSED_ON ? L"1" : NULL);
    long long from = log_size(w);
    double card = in_memory_card_seconds();
    struct program p;
    QueryPerformanceCounter(&began);
    bool right = program_start(&p, command, w->log, NO_PIPE, because);
    if (!right) return refuse(why, "%ls: %s", program, because);
    right = program_end(&p, because);
    QueryPerformanceCounter(&ended);
    QueryPerformanceFrequency(&each);
    w->ran = true;
    w->seconds = (double)(ended.QuadPart - began.QuadPart) / each.QuadPart;
    w->card_seconds = in_memory_card_seconds() - card;
    w->code = p.code;
    take_said(w, from);
    if (!right) { last_words(w->said, last); return refuse(why, "%ls failed at \"%s\": %s", program, section, last[0] ? last : because); }
    if (to[0]) work_hand_on(w, what, to);
    return true;
}

void work_say_where(const struct work *w, double seconds)
{
    printf("Made in %.0f s. It is in\n    %ls\n", seconds, w->into);
    for (int i = 0; i < w->kept; i++) {
        wchar_t kept[PATH_ROOM];
        name_beside(w, KEPT, i, kept);
        printf("The dance before the changes, which change.exe needs to change them again, is in\n    %ls\n", kept);
    }
    for (int i = 0; i < w->readings; i++) {
        wchar_t reading[PATH_ROOM];
        name_beside(w, READ_AGAIN, i, reading);
        printf("What was read of the video is in\n    %ls\n", reading);
    }
    printf("To see it: build\\RedreamingAngel.exe --dance \"%ls\"\nAll that the steps said is in %ls\\%ls\n", w->dance, w->into, LOG);
}

bool work_end(struct work *w, char *why)
{
    wchar_t path[PATH_ROOM];
    why[0] = 0;
    if (!w->begun) return false;
    swprintf_s(path, PATH_ROOM, L"%s\\%s", w->into, LOG);
    bool log_is_there = !w->done || MoveFileExW(w->log, path, MOVEFILE_COPY_ALLOWED);
    if (!log_is_there) refuse(why, "what the steps said could not be put into %ls (error %lu); it is still in %ls", path, GetLastError(), w->log);
    for (int i = 0; !w->done && i < w->kept; i++) { name_beside(w, KEPT, i, path); delete_with_part(path); }
    for (int i = 0; !w->done && i < w->readings; i++) { name_beside(w, READ_AGAIN, i, path); delete_with_part(path); }
    if (!w->done && w->result_is_ours) delete_with_part(w->into);
    for (int i = 1; i <= w->steps; i++) { swprintf_s(path, PATH_ROOM, L"%s\\%d", w->room, i); delete_with_part(path); }
    if (log_is_there) delete_folder(w->room);
    free(w->said);
    w->said = NULL;
    return w->done;
}
