/* output.c: puts the new files on the disk, without ever writing over one or leaving half of one under its name.
 * In:     a folder; names and bytes
 * Out:    the files; until output_finish they are called <name>.part
 * Test:   tests/0_separate/test_separate.c */
#include "output.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MOST_FILES = 64 };                 /* four for each dancer, and the list */
enum { PATH_ROOM = 2 * MAX_PATH };
enum { AT_ONCE = 1 << 20 };               /* bytes that are compared at a time */

static const wchar_t *into;
static struct { wchar_t path[PATH_ROOM], part[PATH_ROOM + 8]; bool waits; } files[MOST_FILES];    /* waits: it is not under its name yet */
static int count;

bool output_begin(const wchar_t *folder, char why[REASON_ROOM])
{
    into = folder;
    if (CreateDirectoryW(folder, NULL) || GetLastError() == ERROR_ALREADY_EXISTS) return true;
    return refuse(why, "Windows cannot make the folder %ls (error %lu).", folder, GetLastError());
}

static bool holds(FILE *file, const uint8_t *bytes, size_t size)
{
    uint8_t *some = malloc(AT_ONCE);
    size_t read = 0, at = 0;
    bool same = some != NULL;
    while (same && (read = fread(some, 1, AT_ONCE, file)) > 0) {
        same = read <= size - at && !memcmp(some, bytes + at, read);
        at += read;
    }
    free(some);
    return same && at == size && !ferror(file);
}

static bool write_part(const wchar_t *part, const void *bytes, size_t size, char *why)
{
    FILE *file = _wfopen(part, L"wb");
    if (!file) return refuse(why, "%ls cannot be written.", part);
    bool written = fwrite(bytes, 1, size, file) == size;
    written = !fclose(file) && written;
    return written || refuse(why, "%ls cannot be written whole. Is the disk full?", part);
}

const wchar_t *output_put(const wchar_t *name, const void *bytes, size_t size, bool *was_there, char why[REASON_ROOM])
{
    if (count == MOST_FILES) { refuse(why, "there are too many files."); return NULL; }
    wchar_t *path = files[count].path, *part = files[count].part;
    if (_snwprintf_s(path, PATH_ROOM, _TRUNCATE, L"%s\\%s", into, name) < 0) { refuse(why, "the path of %ls is too long.", name); return NULL; }
    swprintf_s(part, _countof(files[count].part), L"%s.part", path);
    for (int i = 0; i < count; i++) if (!_wcsicmp(files[i].path, path)) { refuse(why, "two files would be called %ls.", name); return NULL; }

    *was_there = GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
    if (*was_there) {
        FILE *file = _wfopen(path, L"rb");
        bool same = file && holds(file, bytes, size);
        if (file) fclose(file);
        if (!same) { refuse(why, "%ls is there already, and differs. It is left as it is; move it away, or choose another folder.", path); return NULL; }
    } else {
        files[count].waits = true;
        if (!write_part(part, bytes, size, why)) { count++; return NULL; }    /* counted, so that output_drop finds it */
    }
    return *was_there ? files[count++].path : files[count++].part;
}

bool output_finish(char why[REASON_ROOM])
{
    for (int i = 0; i < count; i++) {
        if (!files[i].waits) continue;
        if (!MoveFileExW(files[i].part, files[i].path, 0)) return refuse(why, "%ls cannot be given its name (error %lu).", files[i].part, GetLastError());
        files[i].waits = false;
    }
    return true;
}

void output_drop(void)
{
    for (int i = 0; i < count; i++) if (files[i].waits) DeleteFileW(files[i].part);
}
