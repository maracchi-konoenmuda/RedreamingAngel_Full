/* reader.c: opens a file of a character, an outfit or a dance, checks that it is whole, and gives out its things one after another.
 * In:     a file, or what lies under its name in the memory of make.exe; and which kind it has to be
 * Out:    its bytes, or in plain words why it cannot be used
 * Test:   tests/5_play/test_dance.c */
#include "reader.h"
#include "in_memory.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

const struct file_kind CHARACTER_FILE = { "SUN BODY", 1, "a character's file" };
const struct file_kind OUTFIT_FILE = { "SUN OUTF", 1, "an outfit's file" };
const struct file_kind DANCE_FILE = { "SUN DANC", 1, "a dance's file" };
const struct file_kind EARLIER_FILE = { "CHARACTR", 26, "a file of the earlier project" };

_Static_assert(sizeof(struct file_head) == 20, "as in the file");

const void *take(struct reader *r, size_t count, size_t size, const char *what)
{
    if (count > r->left / size) { refuse(r->why, "it ends in the middle of %s.", what); return NULL; }
    const void *taken = r->next;
    r->next += count * size;
    r->left -= count * size;
    return taken;
}

/* CRC-32, eight bytes at a time, each by a table of its own: byte by byte it takes seconds, as the files are large. */
uint32_t file_checksum(const uint8_t *bytes, size_t size)
{
    static uint32_t tables[8][256];          /* what a byte comes to with so many more after it */
    for (uint32_t i = 0; i < 256; i++) {
        tables[0][i] = i;
        for (int bit = 0; bit < 8; bit++) tables[0][i] = tables[0][i] >> 1 ^ (tables[0][i] & 1 ? 0xEDB88320u : 0);
    }
    for (int after = 1; after < 8; after++)
        for (int i = 0; i < 256; i++) tables[after][i] = tables[after - 1][i] >> 8 ^ tables[0][tables[after - 1][i] & 255];

    uint32_t sum = UINT32_MAX;
    size_t at = 0;
    for (; size - at >= 8; at += 8) {
        uint32_t next = 0;
        for (int i = 0; i < 4; i++) next ^= tables[7 - i][(sum >> 8 * i ^ bytes[at + i]) & 255] ^ tables[3 - i][bytes[at + 4 + i]];
        sum = next;
    }
    for (; at < size; at++) sum = sum >> 8 ^ tables[0][(sum ^ bytes[at]) & 255];
    return ~sum;
}

/* Windows reads the parts of the file as they are needed; a character has a hundred megabytes and more. of: the file, to be closed, or NULL if no disk was asked. */
static const uint8_t *map_file(const wchar_t *path, const struct file_kind *kind, size_t *size, HANDLE *of, char *why)
{
    const uint8_t *here = in_memory_open(path, size);
    *of = NULL;
    if (here && *size >= sizeof(struct file_head)) return here;
    if (here) { file_close(here); refuse(why, "it is not %s.", kind->is); return NULL; }
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) { refuse(why, "Windows cannot open it (error %lu).", GetLastError()); return NULL; }
    LARGE_INTEGER length = { 0 };
    GetFileSizeEx(file, &length);
    *size = (size_t)length.QuadPart;
    if (*size < sizeof(struct file_head)) { CloseHandle(file); refuse(why, "it is not %s.", kind->is); return NULL; }
    HANDLE mapping = CreateFileMappingW(file, NULL, PAGE_READONLY, 0, 0, NULL);
    const uint8_t *bytes = mapping ? MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0) : NULL;
    if (!bytes) refuse(why, "Windows cannot read it (error %lu).", GetLastError());
    if (mapping) CloseHandle(mapping);
    if (bytes) *of = file; else CloseHandle(file);
    return bytes;
}

static bool has_mark(const struct file_head *head, const char *mark) { return !memcmp(head->mark, mark, sizeof head->mark); }

static bool check_kind(const struct file_head *head, const struct file_kind *kind, char *why)
{
    static const struct file_kind *const KINDS[] = { &CHARACTER_FILE, &OUTFIT_FILE, &DANCE_FILE };
    if (has_mark(head, kind->mark))
        return head->version == kind->version || refuse(why, "it is of version %u, and version %u is needed.", head->version, kind->version);
    if (has_mark(head, EARLIER_FILE.mark)) return refuse(why, "it is an earlier file, which holds character and dance together; build\\tools\\separate.exe parts them.");
    for (int i = 0; i < _countof(KINDS); i++) if (has_mark(head, KINDS[i]->mark)) return refuse(why, "it is %s, not %s.", KINDS[i]->is, kind->is);
    return refuse(why, "it is not %s.", kind->is);
}

/* known: its checksum was right when a step before looked at the same file. */
static bool check_whole(const uint8_t *file, size_t size, bool known, char *why)
{
    const struct file_head *head = (const struct file_head *)file;
    if (size < head->length) return refuse(why, "it is cut off: %zu of its %u bytes are there.", size, head->length);
    if (size > head->length || (!known && file_checksum(file + sizeof *head, size - sizeof *head) != head->checksum))
        return refuse(why, "it is damaged: its checksum is wrong.");
    return true;
}

const uint8_t *file_open(const wchar_t *path, const struct file_kind *kind, struct reader *r)
{
    size_t size;
    HANDLE on_disk;
    const uint8_t *file = map_file(path, kind, &size, &on_disk, r->why);
    if (!file) return NULL;
    bool known = !on_disk || in_memory_is_whole(on_disk);    /* what lies in memory one of our own steps has just put there */
    bool right = check_kind((const struct file_head *)file, kind, r->why) && check_whole(file, size, known, r->why);
    if (right && !known) in_memory_was_whole(on_disk);
    if (on_disk) CloseHandle(on_disk);
    if (!right) { file_close(file); return NULL; }
    r->next = file + sizeof(struct file_head);
    r->left = size - sizeof(struct file_head);
    return file;
}

bool file_begins(const wchar_t *path, void *to, size_t size)
{
    size_t whole = 0;
    const uint8_t *here = in_memory_open(path, &whole);
    if (here) {
        if (whole >= size) memcpy(to, here, size);
        file_close(here);
        return whole >= size;
    }
    FILE *file = _wfopen(path, L"rb");
    bool right = file && fread(to, size, 1, file) == 1;
    if (file) fclose(file);
    return right;
}

uint32_t checksum_in_head(const uint8_t *file) { return ((const struct file_head *)file)->checksum; }

void file_close(const uint8_t *file) { if (file) UnmapViewOfFile(file); }

bool ends(const char *text, size_t room) { return memchr(text, 0, room) != NULL; }
