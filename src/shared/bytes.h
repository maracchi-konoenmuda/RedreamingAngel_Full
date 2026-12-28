/* bytes.h: what a file will hold, put together in memory, and then the file itself, never seen before it is whole.
 * In:     bytes, one after another; a path and a kind of file
 * Out:    the file, with its head and checksum. Until it is whole it is called <name>.part, which nobody reads
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "reader.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

struct bytes { uint8_t *all; size_t size, room; };

bool bytes_begin(struct bytes *b);                                      /* leaves the place of the head. False if there is no memory */
bool bytes_begin_with_room(struct bytes *b, size_t room);                /* the same, for a file whose size is known: so much is put without asking for more */
bool bytes_put(struct bytes *b, const void *from, size_t size);         /* false if there is no memory */
void bytes_say(struct bytes *b, const char *format, ...);                /* words, as printf takes them. Without memory the program ends */
void bytes_put_head(struct bytes *b, const struct file_kind *kind);      /* in the place that was left for it; bytes_keep does it by itself */
bool bytes_keep(struct bytes *b, const wchar_t *path, const struct file_kind *kind, char why[REASON_ROOM]);    /* writes the file over one of that name, or hands it on as bytes_hand_on does */
bool bytes_keep_text(const struct bytes *b, const wchar_t *path, char why[REASON_ROOM]);                        /* the same without a head */
bool bytes_hand_on(const struct bytes *b, const wchar_t *path, char why[REASON_ROOM]);    /* for what is large: if it is only passed on, into the memory of make.exe and not onto the disk. Read it by reader.h */
void bytes_free(struct bytes *b);
/* The one command that makes a section anew says by this word in the environment that what is written now is read once and deleted: then what is large goes to the next step in memory, and the rest is not forced onto the disk. */
#define PASSED_ON L"DANCE_IS_PASSED_ON"
bool is_passed_on(void);
bool file_name_it(const wchar_t *part, const wchar_t *path, char why[REASON_ROOM]);    /* a file or a folder that is whole gets its real name */
