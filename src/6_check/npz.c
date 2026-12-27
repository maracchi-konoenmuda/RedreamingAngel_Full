/* npz.c: takes arrays of numbers out of a .npz file, as numpy writes it: a .zip of .npy files.
 * In:     the file
 * Out:    an array and its shape, or why it cannot be used. What is damaged is found by its checksum
 * Test:   tests/6_check/test_check.c */
#include "npz.h"
#include "inflate.h"
#include "memory.h"
#include "reader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Where the numbers stand in a .zip (PKWARE's APPNOTE). Its list of files lies at its end. */
enum { END_SIZE = 22, END_COUNT = 10, END_LIST = 16, LONGEST_REMARK = 65535 };
enum { ENTRY_SIZE = 46, ENTRY_HOW = 10, ENTRY_CHECKSUM = 16, ENTRY_PACKED = 20, ENTRY_UNPACKED = 24, ENTRY_NAME = 28, ENTRY_EXTRA = 30, ENTRY_REMARK = 32, ENTRY_AT = 42 };
enum { FILE_SIZE = 30, FILE_NAME = 26, FILE_EXTRA = 28 };
enum { AS_IT_IS = 0, DEFLATED = 8 };
static const size_t LARGEST = (size_t)1 << 30;    /* bytes of an array unpacked; five times that of the longest reading */

static uint32_t two(const uint8_t *at) { return at[0] | (uint32_t)at[1] << 8; }
static uint32_t four(const uint8_t *at) { return two(at) | two(at + 2) << 16; }
static bool lies_within(const struct npz *z, size_t at, size_t size) { return at <= z->size && size <= z->size - at; }

bool npz_open(const wchar_t *path, struct npz *z, char why[REASON_ROOM])
{
    *z = (struct npz){ 0 };
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "it cannot be opened.");
    _fseeki64(file, 0, SEEK_END);
    long long size = _ftelli64(file);
    _fseeki64(file, 0, SEEK_SET);
    z->size = size > 0 ? (size_t)size : 0;
    z->bytes = room_for(z->size, 1);
    bool whole = fread(z->bytes, 1, z->size, file) == z->size;
    fclose(file);
    return whole || refuse(why, "it cannot be read to its end.");
}

void npz_close(struct npz *z)
{
    free(z->bytes);
    *z = (struct npz){ 0 };
}

/* Where the entry of this name begins in the list of files; NULL if there is none. */
static const uint8_t *find_entry(const struct npz *z, const char *name)
{
    static const uint8_t END[] = { 'P', 'K', 5, 6 }, ENTRY[] = { 'P', 'K', 1, 2 };
    if (z->size < END_SIZE) return NULL;
    size_t at = z->size - END_SIZE, lowest = at > LONGEST_REMARK ? at - LONGEST_REMARK : 0;
    while (memcmp(z->bytes + at, END, sizeof END)) if (at-- == lowest) return NULL;
    uint32_t count = two(z->bytes + at + END_COUNT);
    size_t next = four(z->bytes + at + END_LIST);
    for (; count; count--) {
        if (!lies_within(z, next, ENTRY_SIZE) || memcmp(z->bytes + next, ENTRY, sizeof ENTRY)) return NULL;
        const uint8_t *entry = z->bytes + next;
        size_t length = two(entry + ENTRY_NAME);
        if (!lies_within(z, next + ENTRY_SIZE, length)) return NULL;
        if (length == strlen(name) && !memcmp(entry + ENTRY_SIZE, name, length)) return entry;
        next += ENTRY_SIZE + length + two(entry + ENTRY_EXTRA) + two(entry + ENTRY_REMARK);
    }
    return NULL;
}

/* The .npy file of that name, unpacked if it has to be; then own is there. */
static const uint8_t *take_file(const struct npz *z, const char *name, size_t *size, uint8_t **own, char why[REASON_ROOM])
{
    const uint8_t *entry = find_entry(z, name);
    if (!entry) { refuse(why, "it holds no \"%s\", or is cut off.", name); return NULL; }
    size_t at = four(entry + ENTRY_AT), packed = four(entry + ENTRY_PACKED);
    uint32_t how = two(entry + ENTRY_HOW);
    *size = four(entry + ENTRY_UNPACKED);
    if (lies_within(z, at, FILE_SIZE)) at += FILE_SIZE + two(z->bytes + at + FILE_NAME) + two(z->bytes + at + FILE_EXTRA);
    if (!lies_within(z, at, packed) || *size > LARGEST || (how == AS_IT_IS && packed != *size)) { refuse(why, "\"%s\" does not lie in it whole.", name); return NULL; }
    if (how != AS_IT_IS && how != DEFLATED) { refuse(why, "\"%s\" is packed in a way that is not known.", name); return NULL; }
    if (how == DEFLATED) *own = room_for(*size, 1);
    const uint8_t *bytes = *own ? *own : z->bytes + at;
    if ((*own && !inflate(z->bytes + at, packed, *own, *size)) || file_checksum(bytes, *size) != four(entry + ENTRY_CHECKSUM)) {
        refuse(why, "\"%s\" in it is damaged.", name);
        return NULL;
    }
    return bytes;
}

/* What stands behind a word of the head, such as 'descr': */
static const char *said(const char *head, const char *word)
{
    const char *at = strstr(head, word);
    return at ? at + strlen(word) + strspn(at + strlen(word), " ") : "";
}

/* The head of a .npy says in words what its numbers are: {'descr': '<f4', 'fortran_order': False, 'shape': (810, 77, 3), } */
static bool read_head(const uint8_t *bytes, size_t size, const char *type, int axes, struct array *a)
{
    static const char MARK[] = "\x93NUMPY";
    enum { SHORT_HEAD = 10, HEAD_ROOM = 1024, OF_ONE_LETTER = 4 };    /* the first version, which holds all but the strangest arrays */
    char head[HEAD_ROOM];
    if (size < SHORT_HEAD || memcmp(bytes, MARK, sizeof MARK - 1) || bytes[6] != 1) return false;
    size_t length = two(bytes + 8), all = 1;
    if (length >= sizeof head || length > size - SHORT_HEAD) return false;
    memcpy(head, bytes + SHORT_HEAD, length);
    head[length] = 0;
    const char *is = said(head, "'descr':"), *shape = said(head, "'shape':");
    if (*is != '\'' || strncmp(is + 1, type, strlen(type)) || strncmp(said(head, "'fortran_order':"), "False", 5) || *shape++ != '(') return false;
    int number = atoi(is + 3);    /* behind < or | and a letter */
    a->each = is[2] == 'U' ? (size_t)max(number, 0) * OF_ONE_LETTER : (size_t)max(number, 0);
    for (a->axes = 0; a->axes < axes; a->axes++) {
        char *end;
        unsigned long long many = strtoull(shape, &end, 10);
        if (end == shape || !many || many > LARGEST) return false;
        a->shape[a->axes] = (size_t)many;
        all *= (size_t)many;
        if (all > LARGEST) return false;
        shape = end + strspn(end, ", ");
    }
    a->bytes = bytes + SHORT_HEAD + length;
    return *shape == ')' && a->each && all <= LARGEST / a->each && all * a->each == size - SHORT_HEAD - length;
}

bool npz_take(const struct npz *z, const char *name, const char *type, int axes, struct array *a, char why[REASON_ROOM])
{
    size_t size;
    *a = (struct array){ 0 };
    const uint8_t *bytes = take_file(z, name, &size, &a->own, why);
    if (bytes && read_head(bytes, size, type, axes, a)) return true;
    if (bytes) refuse(why, "\"%s\" in it is not an array of %s with %d axes.", name, type, axes);
    array_free(a);
    return false;
}

void array_free(struct array *a)
{
    free(a->own);
    *a = (struct array){ 0 };
}
