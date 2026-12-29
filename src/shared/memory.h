/* memory.h: memory for as many things as there turn out to be. Without it a program cannot go on, and says so.
 * In:     how many, and how large each is
 * Out:    room for them
 * Test:   tests/6_check/test_check.c */
#pragma once
#include <stddef.h>

enum { NO_MEMORY = 3 };                                      /* what a program ends with then; the check ends so whenever it cannot begin */

void *room_for(size_t count, size_t size);                    /* all of it 0; there is room for one even if count is 0 */
void *room_if_any(size_t count, size_t size);                  /* the same, but NULL if there is none: for what a program can do without */
void *more_room(void *things, int count, size_t size);        /* for one more than so many; what is there stays. Give NULL for the first */
void stop_for_memory(void);                                  /* says so, and ends the program */
void memory_ends_by(void (*ends)(void));                     /* how it does that, where nobody would see a line on the console. It must not come back; any thread may call it */
