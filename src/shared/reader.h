/* reader.h: opens a file of a character, an outfit or a dance, checks that it is whole, and gives out its things one after another.
 * In:     a file, or what lies under its name in the memory of make.exe; and which kind it has to be
 * Out:    its bytes, or in plain words why it cannot be used
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "form.h"
#include "reason.h"
#include <stddef.h>
#include <wchar.h>

struct file_kind { char mark[9]; uint32_t version; const char *is; };    /* is: what it is called in a sentence */
extern const struct file_kind CHARACTER_FILE, OUTFIT_FILE, DANCE_FILE;
extern const struct file_kind EARLIER_FILE;    /* only src/0_separate reads it; everybody else is told what it is */

struct reader { const uint8_t *next; size_t left; char *why; };    /* what is not read yet; why has REASON_ROOM letters */

/* Gives back the whole file, and has the reader begin behind its head; NULL if it is not of this kind and version, or not whole. */
const uint8_t *file_open(const wchar_t *path, const struct file_kind *kind, struct reader *r);
bool file_begins(const wchar_t *path, void *to, size_t size);        /* its first bytes alone, unchecked. False if it is not there, or shorter */
void file_close(const uint8_t *file);                                /* NULL: nothing to do */
uint32_t file_checksum(const uint8_t *bytes, size_t size);           /* of what follows the head */
uint32_t checksum_in_head(const uint8_t *file);                      /* that which the file says it has; file_open found it to be right */

const void *take(struct reader *r, size_t count, size_t size, const char *what);    /* the next so many things, or NULL if the file ends before */
bool ends(const char *text, size_t room);                            /* whether a name has its closing 0 */
