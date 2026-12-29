/* memory.c: memory for as many things as there turn out to be. Without it a program cannot go on, and says so.
 * In:     how many, and how large each is
 * Out:    room for them
 * Test:   tests/6_check/test_check.c */
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

static void (*ends_by)(void);                                /* NULL: by the line below */
void memory_ends_by(void (*ends)(void)) { ends_by = ends; }

void stop_for_memory(void)
{
    if (ends_by) ends_by();
    printf("There is not enough memory for it.\n");
    exit(NO_MEMORY);
}

static void *or_stop(void *room)
{
    if (!room) stop_for_memory();
    return room;
}

void *room_if_any(size_t count, size_t size) { return calloc(count ? count : 1, size); }
void *room_for(size_t count, size_t size) { return or_stop(room_if_any(count, size)); }

void *more_room(void *things, int count, size_t size)    /* twice as much each time it is full, at 1, 2, 4 and so on */
{
    if (count && count & (count - 1)) return things;
    return or_stop(realloc(things, (count ? 2 * (size_t)count : 1) * size));
}
