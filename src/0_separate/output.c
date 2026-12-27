/* output.c: puts the new files on the disk, without ever writing over one or leaving half of one under its name.
 * In:     a folder; names and bytes
 * Out:    the files; until output_finish they are called <name>.part. Such a file that was there before is never touched
 * Test:   tests/0_separate/test_separate.c */
#include "output.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MOST_FILES = 64 };                 /* four for each dancer, and the list: far more than are parted in one call */
enum { PATH_ROOM = 2 * MAX_PATH };        /* letters: a folder's path and a file's name, each as long as Windows usually takes them */
enum { AT_ONCE = 1 << 20 };               /* bytes that are compared or written at a time */
static const wchar_t PART[] = L".part";   /* what a file's name ends in until it gets its own */

static const wchar_t *into;
static struct { wchar_t path[PATH_ROOM], part[PATH_ROOM + _countof(PART)]; bool waits; } files[MOST_FILES];    /* waits: we made it, and it is not under its name yet */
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

/* made: whether the file is ours now, be it whole or not. One that is there already may be another run's, and is not opened. */
static bool write_part(const wchar_t *part, const wchar_t *name, const uint8_t *bytes, size_t size, bool *made, char *why)
{
    HANDLE file = CreateFileW(part, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    *made = file != INVALID_HANDLE_VALUE;
    if (!*made && GetLastError() == ERROR_FILE_EXISTS)
        return refuse(why, "%ls%ls lies in the new folder already. It may be left from a run that was broken off, or belong to one that is going on. If neither matters, delete it.", name, PART);
    if (!*made) return refuse(why, "%ls cannot be written (error %lu).", part, GetLastError());
    bool written = true;
    DWORD now = 0;
    for (size_t at = 0; written && at < size; at += now) written = WriteFile(file, bytes + at, (DWORD)min(size - at, AT_ONCE), &now, NULL) && now;
    written = written && FlushFileBuffers(file);    /* onto the disk itself, so that no power cut leaves half of it under its real name */
    written = CloseHandle(file) && written;
    return written || refuse(why, "%ls cannot be written whole. Is the disk full?", part);
}

const wchar_t *output_put(const wchar_t *name, const void *bytes, size_t size, bool *was_there, char why[REASON_ROOM])
{
    if (count == MOST_FILES) { refuse(why, "there are too many files."); return NULL; }
    wchar_t *path = files[count].path, *part = files[count].part;
    if (_snwprintf_s(path, PATH_ROOM, _TRUNCATE, L"%s\\%s", into, name) < 0) { refuse(why, "the path of %ls is too long.", name); return NULL; }
    swprintf_s(part, _countof(files[count].part), L"%s%s", path, PART);
    for (int i = 0; i < count; i++) if (!_wcsicmp(files[i].path, path)) { refuse(why, "two files would be called %ls.", name); return NULL; }

    *was_there = GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
    if (*was_there) {
        FILE *file = _wfopen(path, L"rb");
        bool same = file && holds(file, bytes, size);
        if (file) fclose(file);
        if (!same) { refuse(why, "%ls is there already, and differs. It is left as it is; move it away, or choose another folder.", path); return NULL; }
    } else if (!write_part(part, name, bytes, size, &files[count].waits, why)) { count++; return NULL; }    /* counted, so that output_drop finds it */
    return *was_there ? files[count++].path : files[count++].part;
}

bool output_finish(char why[REASON_ROOM])
{
    for (int i = 0; i < count; i++) {
        if (!files[i].waits) continue;
        if (!MoveFileExW(files[i].part, files[i].path, MOVEFILE_WRITE_THROUGH)) return refuse(why, "%ls cannot be given its name (error %lu).", files[i].part, GetLastError());
        files[i].waits = false;
    }
    return true;
}

void output_drop(void)
{
    for (int i = 0; i < count; i++) if (files[i].waits) DeleteFileW(files[i].part);
}
