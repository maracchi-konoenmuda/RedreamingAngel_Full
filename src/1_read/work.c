/* work.c: the folder of one reading: where each file of it lies, and what of it is done already.
 * In:     a folder, and what is read into it
 * Out:    paths; and whether the folder is of the same reading
 * Test:   tests/1_read/test_read.c */
#include "work.h"
#include "bytes.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static const wchar_t READ_FROM[] = L"read-from.txt";
static const wchar_t READ_FROM_PART[] = L"read-from.txt.part", LOCK[] = L"somebody-is-reading";

bool work_is_there(const wchar_t *path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

void work_path(const struct work *w, bool inside, wchar_t path[PATH_ROOM], const wchar_t *name, ...)
{
    va_list values;
    size_t used = (size_t)swprintf_s(path, PATH_ROOM, L"%s\\", inside ? w->inside : w->folder);
    va_start(values, name);
    _vsnwprintf_s(path + used, PATH_ROOM - used, _TRUNCATE, name, values);
    va_end(values);
}

static bool make_folder(const wchar_t *path, char *why)
{
    return CreateDirectoryW(path, NULL) || GetLastError() == ERROR_ALREADY_EXISTS || refuse(why, "Windows cannot make the folder %ls (error %lu).", path, GetLastError());
}

/* A folder without a read-from.txt may have nothing in it but the lock, and what a run that was broken off right here has left. */
static bool holds_something(const wchar_t *folder)
{
    wchar_t path[PATH_ROOM];
    WIN32_FIND_DATAW found;
    bool something = false;
    swprintf_s(path, PATH_ROOM, L"%s\\*", folder);
    HANDLE search = FindFirstFileW(path, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more && !something; more = FindNextFileW(search, &found)) {
        const wchar_t *const OURS[] = { L".", L"..", LOCK, READ_FROM_PART };
        something = true;
        for (int i = 0; i < _countof(OURS); i++) if (!_wcsicmp(found.cFileName, OURS[i])) something = false;
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return something;
}

static bool is_of_the_same(const struct work *w, const char *read_from, char *why)
{
    wchar_t path[PATH_ROOM];
    char before[4096];
    struct bytes b = { 0 };
    work_path(w, false, path, READ_FROM);
    FILE *file = _wfopen(path, L"rb");
    if (file) {
        before[fread(before, 1, sizeof before - 1, file)] = 0;
        fclose(file);
        return !strcmp(before, read_from) || refuse(why, "%ls holds a reading of other frames, or of another video. Choose another folder by --into, or delete that one.", w->folder);
    }
    if (holds_something(w->folder)) return refuse(why, "%ls has files of something else in it. Choose another folder by --into.", w->folder);
    bool right = bytes_put(&b, read_from, strlen(read_from)) ? bytes_keep_text(&b, path, why) : refuse(why, "there is no memory for %ls.", READ_FROM);
    bytes_free(&b);
    return right;
}

bool work_begin(struct work *w, const wchar_t *folder, const char *read_from, char why[REASON_ROOM])
{
    static const wchar_t LONGEST[] = L"\\work\\every-second.part\\00000.jpg";    /* Windows and the models take no path beyond MAX_PATH */
    wchar_t lock[PATH_ROOM];
    DWORD length = GetFullPathNameW(folder, MAX_PATH, w->folder, NULL);
    if (!length || length + _countof(LONGEST) >= MAX_PATH) return refuse(why, "the path of %ls is too long.", folder);
    swprintf_s(w->inside, MAX_PATH, L"%s\\work", w->folder);
    if (!make_folder(w->folder, why)) return false;
    work_path(w, false, lock, LOCK);
    w->lock = CreateFileW(lock, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_FLAG_DELETE_ON_CLOSE, NULL);    /* Windows deletes it when we end, however that is */
    if (w->lock == INVALID_HANDLE_VALUE) { w->lock = NULL; return refuse(why, "another run is reading into %ls.", w->folder); }
    if (is_of_the_same(w, read_from, why) && make_folder(w->inside, why)) return true;
    work_end(w);
    return false;
}

void work_end(struct work *w)
{
    RemoveDirectoryW(w->inside);    /* only if it is empty */
    if (w->lock) CloseHandle(w->lock);
    w->lock = NULL;
}

static int each_file(const wchar_t *folder, const wchar_t *which, bool remove)
{
    wchar_t path[PATH_ROOM];
    WIN32_FIND_DATAW found;
    int count = 0;
    swprintf_s(path, PATH_ROOM, L"%s\\%s", folder, which);
    HANDLE search = FindFirstFileW(path, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileW(search, &found)) {
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        count++;
        if (!remove) continue;
        swprintf_s(path, PATH_ROOM, L"%s\\%s", folder, found.cFileName);
        DeleteFileW(path);
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return count;
}

int work_count(const wchar_t *folder, const wchar_t *which) { return each_file(folder, which, false); }

void work_empty(const wchar_t *folder)
{
    each_file(folder, L"*", true);
    RemoveDirectoryW(folder);
}
