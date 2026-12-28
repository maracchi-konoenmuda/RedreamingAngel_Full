/* in_memory.h: what one step of make.exe hands on to the next without the disk: the large files of a dance, which files are whole, and how long the graphics card was asked.
 * In:     make.exe begins it; the steps that it starts find it by the variable DANCE_IN_MEMORY
 * Out:    the bytes of a file under the name that it would have on the disk. Without make.exe nothing is ever found here, and everybody reads and writes files
 * Test:   tests/shared/test_in_memory.c */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

/* The memory belongs to make.exe, whoever has filled it. So it stays if a step ends, however that is, and is gone when make.exe ends. */
bool in_memory_begin(void);                                                  /* make.exe alone, and before it opens any file. False if there can be none: then all goes by the disk */
void in_memory_drop(const wchar_t *folder);                                   /* gives back all that lies in this folder */

bool in_memory_put(const wchar_t *path, const void *bytes, size_t size);      /* false: not kept here, write it to the disk */
const uint8_t *in_memory_open(const wchar_t *path, size_t *size);             /* to be read only. NULL if it is not here; close it by UnmapViewOfFile */
void in_memory_name_it(const wchar_t *part, const wchar_t *folder);           /* a folder that is whole got its real name on the disk */

/* A file on the disk whose checksum was found to be right. handle: the file, open; one that was written since is another one. */
bool in_memory_is_whole(void *handle);
void in_memory_was_whole(void *handle);

void in_memory_asked_card(double seconds);                                    /* so long was waited for the graphics card */
double in_memory_card_seconds(void);                                          /* by all, since it began */
