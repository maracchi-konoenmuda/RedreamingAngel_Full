/* npz_out.c: writes rows of numbers into a .npz file, a .zip of .npy files that are not packed, as numpy itself does.
 * In:     rows, all as long as each other
 * Out:    the file
 * Test:   tests/1_maps/test_scale.c */
#include "bytes.h"
#include "memory.h"
#include "npz.h"
#include <stdio.h>
#include <string.h>

enum { MOST_ROWS = 16, NAME_LONG = 64 };                     /* letters */
enum { ZIP_VERSION = 20, DATE_1980 = 0x21 };                 /* what a reader has to know, and the first day that a .zip can name: so the same numbers always give the same file */
enum { NPY_HEAD = 128, NPY_BEGINS = 10 };                    /* bytes; numpy wants a multiple of 64. The first ten say what it is, and how long the words are */
static const uint32_t ENTRY = 0x04034B50, IN_LIST = 0x02014B50, LIST_ENDS = 0x06054B50;    /* PKWARE's APPNOTE */

static void put_all(struct bytes *b, const void *from, size_t size) { if (!bytes_put(b, from, size)) stop_for_memory(); }
static void put16(struct bytes *b, size_t n) { const uint8_t two[2] = { (uint8_t)n, (uint8_t)(n >> 8) }; put_all(b, two, sizeof two); }
static void put32(struct bytes *b, size_t n) { put16(b, n); put16(b, n >> 16); }

static void put_npy(struct bytes *b, const struct npz_row *r, size_t length)    /* a head in words, filled up with spaces, and the numbers */
{
    static const uint8_t BEGINS[NPY_BEGINS] = { 0x93, 'N', 'U', 'M', 'P', 'Y', 1, 0, NPY_HEAD - NPY_BEGINS, 0 };
    char words[NPY_HEAD - NPY_BEGINS + 1];
    const int said = snprintf(words, sizeof words, "{'descr': '%s', 'fortran_order': False, 'shape': (%zu,), }", r->type, length);
    memset(words + said, ' ', sizeof words - said);
    words[sizeof words - 2] = '\n';
    put_all(b, BEGINS, sizeof BEGINS);
    put_all(b, words, sizeof words - 1);
    put_all(b, r->numbers, length * r->each);
}

/* What a file's entry says of it, before the file and once more in the list at the end. */
struct entry { char name[NAME_LONG]; uint32_t checksum; size_t size, at; };
static void put_about(struct bytes *b, const struct entry *e)
{
    put16(b, ZIP_VERSION);
    for (int i = 0; i < 3; i++) put16(b, 0);                 /* nothing special, not packed, at midnight */
    put16(b, DATE_1980);
    put32(b, e->checksum);
    put32(b, e->size);                                       /* packed, and unpacked */
    put32(b, e->size);
    put16(b, strlen(e->name));
    put16(b, 0);                                             /* nothing more */
}

bool npz_keep(const wchar_t *path, const struct npz_row *rows, int count, size_t length, char why[REASON_ROOM])
{
    struct bytes b = { 0 };
    struct entry entries[MOST_ROWS];
    if (count > MOST_ROWS) return refuse(why, "%d rows are more than one file may have.", count);
    for (int i = 0; i < count; i++) {
        struct bytes npy = { 0 };
        put_npy(&npy, &rows[i], length);
        entries[i] = (struct entry){ .checksum = file_checksum(npy.all, npy.size), .size = npy.size, .at = b.size };
        snprintf(entries[i].name, NAME_LONG, "%s.npy", rows[i].name);
        put32(&b, ENTRY);
        put_about(&b, &entries[i]);
        put_all(&b, entries[i].name, strlen(entries[i].name));
        put_all(&b, npy.all, npy.size);
        bytes_free(&npy);
    }
    const size_t list = b.size;
    for (int i = 0; i < count; i++) {
        put32(&b, IN_LIST);
        put16(&b, ZIP_VERSION);
        put_about(&b, &entries[i]);
        for (int k = 0; k < 5; k++) put16(&b, 0);            /* no remark, the first disk, and nothing about its kind */
        put32(&b, entries[i].at);
        put_all(&b, entries[i].name, strlen(entries[i].name));
    }
    const size_t list_size = b.size - list;
    put32(&b, LIST_ENDS);
    put32(&b, 0);                                            /* all on the first disk */
    put16(&b, count);
    put16(&b, count);
    put32(&b, list_size);
    put32(&b, list);
    put16(&b, 0);                                            /* no remark */
    const bool kept = bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return kept;
}
