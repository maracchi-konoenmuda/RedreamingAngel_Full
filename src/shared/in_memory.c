/* in_memory.c: what one step of make.exe hands on to the next without the disk: the large files of a dance, which files are whole, and how long the graphics card was asked.
 * In:     make.exe begins it; the steps that it starts find it by the variable DANCE_IN_MEMORY
 * Out:    the bytes of a file under the name that it would have on the disk. Without make.exe nothing is ever found here, and everybody reads and writes files
 * Test:   tests/shared/test_in_memory.c */
#include "in_memory.h"
#include "result.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

#define VARIABLE L"DANCE_IN_MEMORY"          /* holds the name of the list */
static const wchar_t LOCK[] = L", lock";     /* what the name of its lock has behind that */
enum { MOST_KEPT = 256, LIST_NAME = 64 };  /* a dance has 9 large files, and never lie more than three of it here; the rest are the characters' files. One too many goes by the disk */

/* One file. Either its bytes are here, or it lies on the disk and is known to be whole. */
struct thing {
    bool used;
    wchar_t path[PATH_ROOM];
    uint64_t bytes, size;                    /* bytes: the memory, as make.exe calls it */
    uint64_t volume, number, written;        /* which file on the disk, and when it was last written */
};
struct list { DWORD owner; volatile LONG64 card; struct thing things[MOST_KEPT]; };    /* owner: make.exe; card: microseconds */

static struct list *list;
static HANDLE lock, owner;                   /* owner: make.exe, to give it memory and to take some from it */
static INIT_ONCE looked_once = INIT_ONCE_STATIC_INIT;

static bool take_list(HANDLE mapping, const wchar_t *name)
{
    wchar_t lock_name[LIST_NAME + _countof(LOCK)];
    swprintf_s(lock_name, _countof(lock_name), L"%s%s", name, LOCK);
    struct list *there = mapping ? MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof *list) : NULL;
    if (!there) return false;
    if (!there->owner) there->owner = GetCurrentProcessId();    /* it is new, and full of 0 */
    lock = CreateMutexW(NULL, FALSE, lock_name);
    owner = OpenProcess(PROCESS_DUP_HANDLE, FALSE, there->owner);
    if (lock && owner) { list = there; return true; }
    if (lock) CloseHandle(lock);
    if (owner) CloseHandle(owner);
    UnmapViewOfFile(there);
    return false;
}

static BOOL CALLBACK look(INIT_ONCE *once, void *asked, void **context)    /* asked: not NULL if it is to be made */
{
    wchar_t name[LIST_NAME];
    HANDLE mapping = NULL;
    (void)once, (void)context;
    if (asked) {
        swprintf_s(name, _countof(name), L"Local\\dance in memory %lu %llu", GetCurrentProcessId(), GetTickCount64());
        mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof *list, name);
        if (GetLastError() == ERROR_ALREADY_EXISTS) { CloseHandle(mapping); return TRUE; }
        SetEnvironmentVariableW(VARIABLE, take_list(mapping, name) ? name : NULL);
        return TRUE;                         /* the mapping stays open as long as we run, so that the steps find it */
    }
    DWORD length = GetEnvironmentVariableW(VARIABLE, name, _countof(name));
    if (length && length < _countof(name)) mapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, name);
    if (!mapping) return TRUE;
    take_list(mapping, name);
    CloseHandle(mapping);
    return TRUE;
}

/* False if there is no list. A step that broke off while it held the lock lets go of it, and what it was putting in is not marked as used yet. */
static bool enter(void)
{
    InitOnceExecuteOnce(&looked_once, look, NULL, NULL);
    if (!list) return false;
    DWORD got = WaitForSingleObject(lock, INFINITE);
    return got == WAIT_OBJECT_0 || got == WAIT_ABANDONED;
}
static void leave(void) { ReleaseMutex(lock); }

bool in_memory_begin(void)
{
    static int make;
    InitOnceExecuteOnce(&looked_once, look, &make, NULL);
    return list != NULL;
}

static bool whole_path(const wchar_t *path, wchar_t whole[PATH_ROOM])    /* one name for one file, however the way to it is written */
{
    DWORD length = GetFullPathNameW(path, PATH_ROOM, whole, NULL);
    return length && length < PATH_ROOM;
}

static struct thing *called(const wchar_t *whole)
{
    for (int i = 0; i < MOST_KEPT; i++) if (list->things[i].used && list->things[i].bytes && !_wcsicmp(list->things[i].path, whole)) return &list->things[i];
    return NULL;
}
static struct thing *free_place(void)
{
    for (int i = 0; i < MOST_KEPT; i++) if (!list->things[i].used) return &list->things[i];
    return NULL;
}
static void give_back(struct thing *t)
{
    t->used = false;
    if (t->bytes) DuplicateHandle(owner, (HANDLE)(uintptr_t)t->bytes, NULL, NULL, 0, FALSE, DUPLICATE_CLOSE_SOURCE);
}

/* ---- Files that are here ---- */

bool in_memory_put(const wchar_t *path, const void *bytes, size_t size)
{
    wchar_t whole[PATH_ROOM];
    HANDLE owners = NULL;
    if (!size || !whole_path(path, whole) || !enter()) return false;
    leave();
    HANDLE ours = CreateFileMappingW(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, (DWORD)((uint64_t)size >> 32), (DWORD)size, NULL);
    void *to = ours ? MapViewOfFile(ours, FILE_MAP_WRITE, 0, 0, size) : NULL;
    if (to) { memcpy(to, bytes, size); UnmapViewOfFile(to); }
    bool right = to && DuplicateHandle(GetCurrentProcess(), ours, owner, &owners, 0, FALSE, DUPLICATE_SAME_ACCESS);
    if (ours) CloseHandle(ours);
    if (!right) return false;
    struct thing now = { .bytes = (uintptr_t)owners, .size = size }, *before = NULL, *place = NULL;
    wcscpy_s(now.path, PATH_ROOM, whole);
    if (enter()) {
        before = called(whole);
        place = before ? before : free_place();
        if (before) give_back(before);
        if (place) { *place = now; MemoryBarrier(); place->used = true; }
        leave();
    }
    if (!place) give_back(&now);
    return place != NULL;
}

const uint8_t *in_memory_open(const wchar_t *path, size_t *size)
{
    wchar_t whole[PATH_ROOM];
    HANDLE ours = NULL;
    if (!whole_path(path, whole) || !enter()) return NULL;
    const struct thing *t = called(whole);
    if (t) *size = (size_t)t->size;
    bool right = t && DuplicateHandle(owner, (HANDLE)(uintptr_t)t->bytes, GetCurrentProcess(), &ours, 0, FALSE, DUPLICATE_SAME_ACCESS);
    leave();
    if (!right) return NULL;
    const uint8_t *bytes = MapViewOfFile(ours, FILE_MAP_READ, 0, 0, 0);
    CloseHandle(ours);
    return bytes;
}

static bool lies_in(const wchar_t *path, const wchar_t *folder, size_t length) { return !_wcsnicmp(path, folder, length) && path[length] == L'\\'; }

void in_memory_name_it(const wchar_t *part, const wchar_t *folder)
{
    wchar_t from[PATH_ROOM], to[PATH_ROOM], named[PATH_ROOM];
    if (!whole_path(part, from) || !whole_path(folder, to) || !enter()) return;
    size_t length = wcslen(from);
    for (int i = 0; i < MOST_KEPT; i++) {
        struct thing *t = &list->things[i];
        if (!t->used || !t->bytes || !lies_in(t->path, from, length)) continue;
        if (_snwprintf_s(named, PATH_ROOM, _TRUNCATE, L"%s%s", to, t->path + length) >= 0) wcscpy_s(t->path, PATH_ROOM, named);
    }
    leave();
}

void in_memory_drop(const wchar_t *folder)
{
    wchar_t from[PATH_ROOM];
    if (!whole_path(folder, from) || !enter()) return;
    for (int i = 0; i < MOST_KEPT; i++) if (list->things[i].used && list->things[i].bytes && lies_in(list->things[i].path, from, wcslen(from))) give_back(&list->things[i]);
    leave();
}

/* ---- Files on the disk that are whole ---- */

static bool which_file(HANDLE file, struct thing *t)
{
    BY_HANDLE_FILE_INFORMATION is;
    if (!GetFileInformationByHandle(file, &is)) return false;
    *t = (struct thing){ .size = (uint64_t)is.nFileSizeHigh << 32 | is.nFileSizeLow, .volume = is.dwVolumeSerialNumber, .number = (uint64_t)is.nFileIndexHigh << 32 | is.nFileIndexLow,
                         .written = (uint64_t)is.ftLastWriteTime.dwHighDateTime << 32 | is.ftLastWriteTime.dwLowDateTime };
    return true;
}
static struct thing *same_file(const struct thing *as)
{
    for (int i = 0; i < MOST_KEPT; i++) {
        struct thing *t = &list->things[i];
        if (t->used && !t->bytes && t->volume == as->volume && t->number == as->number && t->size == as->size && t->written == as->written) return t;
    }
    return NULL;
}

bool in_memory_is_whole(void *file)
{
    struct thing is;
    if (!which_file(file, &is) || !enter()) return false;
    bool known = same_file(&is) != NULL;
    leave();
    return known;
}

void in_memory_was_whole(void *file)
{
    struct thing is;
    if (!which_file(file, &is) || !enter()) return;
    struct thing *place = same_file(&is) ? NULL : free_place();
    if (place) { *place = is; MemoryBarrier(); place->used = true; }
    leave();
}

/* ---- The graphics card ---- */

static const double MICROSECONDS = 1e6;      /* in a second */

void in_memory_asked_card(double seconds)
{
    if (!enter()) return;
    InterlockedAdd64(&list->card, (LONG64)(seconds * MICROSECONDS));
    leave();
}

double in_memory_card_seconds(void)
{
    if (!enter()) return 0;
    double seconds = list->card / MICROSECONDS;
    leave();
    return seconds;
}
