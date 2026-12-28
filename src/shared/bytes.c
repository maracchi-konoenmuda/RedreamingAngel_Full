/* bytes.c: what a file will hold, put together in memory, and then the file itself, never seen before it is whole.
 * In:     bytes, one after another; a path and a kind of file
 * Out:    the file, with its head and checksum. Until it is whole it is called <name>.part, which nobody reads
 * Test:   tests/1_read/test_read.c */
#include "bytes.h"
#include "in_memory.h"
#include "memory.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { FIRST_ROOM = 1 << 16 };    /* bytes; doubled whenever it is full */

bool bytes_put(struct bytes *b, const void *from, size_t size)
{
    if (size > b->room - b->size) {
        size_t room = b->room ? b->room : FIRST_ROOM;
        while (size > room - b->size) room *= 2;
        uint8_t *all = realloc(b->all, room);
        if (!all) return false;
        b->all = all;
        b->room = room;
    }
    if (size) memcpy(b->all + b->size, from, size);
    b->size += size;
    return true;
}

bool bytes_begin_with_room(struct bytes *b, size_t room)
{
    const struct file_head none = { 0 };
    *b = (struct bytes){ .all = malloc(room), .room = room };
    if (!b->all) b->room = 0;
    return b->all && bytes_put(b, &none, sizeof none);
}

bool bytes_begin(struct bytes *b) { return bytes_begin_with_room(b, FIRST_ROOM); }

enum { WAIT_FOR_NAME = 10000, BETWEEN_TRIES = 100 };    /* ms. A virus scanner or the search of Windows may hold a new file, or one in a new folder, for a moment */

bool is_passed_on(void) { return GetEnvironmentVariableW(PASSED_ON, NULL, 0) != 0; }

bool file_name_it(const wchar_t *part, const wchar_t *path, char why[REASON_ROOM])
{
    for (int waited = 0;; waited += BETWEEN_TRIES) {
        if (MoveFileExW(part, path, MOVEFILE_REPLACE_EXISTING | (is_passed_on() ? 0 : MOVEFILE_WRITE_THROUGH))) { in_memory_name_it(part, path); return true; }
        DWORD error = GetLastError();
        bool held = error == ERROR_ACCESS_DENIED || error == ERROR_SHARING_VIOLATION;
        if (!held || waited >= WAIT_FOR_NAME) return refuse(why, "%ls cannot be given its name (error %lu).", part, error);
        Sleep(BETWEEN_TRIES);
    }
}

bool bytes_keep_text(const struct bytes *b, const wchar_t *path, char why[REASON_ROOM])
{
    wchar_t part[2 * MAX_PATH];
    if (_snwprintf_s(part, _countof(part), _TRUNCATE, L"%s.part", path) < 0) return refuse(why, "the path of %ls is too long.", path);
    FILE *file = _wfopen(part, is_passed_on() ? L"wb" : L"wbc");    /* c: what fflush writes goes onto the disk itself, so that no power cut leaves half of it under its real name */
    if (!file) return refuse(why, "%ls cannot be written.", part);
    bool whole = fwrite(b->all, 1, b->size, file) == b->size && !fflush(file);
    whole = !fclose(file) && whole;
    if (!whole) return refuse(why, "%ls cannot be written whole. Is the disk full?", part);
    return file_name_it(part, path, why);
}

bool bytes_hand_on(const struct bytes *b, const wchar_t *path, char why[REASON_ROOM]) { return (is_passed_on() && in_memory_put(path, b->all, b->size)) || bytes_keep_text(b, path, why); }

void bytes_say(struct bytes *b, const char *format, ...)
{
    va_list values, again;
    va_start(values, format);
    va_copy(again, values);
    const int length = vsnprintf(NULL, 0, format, values);
    char *words = room_for((size_t)max(length, 0) + 1, 1);
    vsnprintf(words, (size_t)max(length, 0) + 1, format, again);
    va_end(again);
    va_end(values);
    if (!bytes_put(b, words, (size_t)max(length, 0))) stop_for_memory();
    free(words);
}

void bytes_put_head(struct bytes *b, const struct file_kind *kind)
{
    struct file_head head = { .version = kind->version, .length = (uint32_t)b->size, .checksum = file_checksum(b->all + sizeof head, b->size - sizeof head) };
    memcpy(head.mark, kind->mark, sizeof head.mark);
    memcpy(b->all, &head, sizeof head);
}

bool bytes_keep(struct bytes *b, const wchar_t *path, const struct file_kind *kind, char why[REASON_ROOM])
{
    if (b->size > UINT32_MAX) return refuse(why, "%ls would be larger than 4 GB.", path);
    bytes_put_head(b, kind);
    return bytes_hand_on(b, path, why);
}

void bytes_free(struct bytes *b)
{
    free(b->all);
    *b = (struct bytes){ 0 };
}
