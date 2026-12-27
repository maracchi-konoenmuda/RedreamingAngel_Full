/* memory.c: memory for as many things as there turn out to be. Without it the check cannot go on, and says so.
 * In:     how many, and how large each is
 * Out:    room for them
 * Test:   tests/6_check/test_check.c */
#include "memory.h"
#include "found.h"
#include <stdio.h>
#include <stdlib.h>

void stop_for_memory(void)
{
    printf("There is not enough memory for it.\n");
    exit(CANNOT);
}

static void *or_stop(void *room)
{
    if (!room) stop_for_memory();
    return room;
}

void *room_for(size_t count, size_t size) { return or_stop(calloc(count ? count : 1, size)); }

void *more_room(void *things, int count, size_t size)    /* twice as much each time it is full, at 1, 2, 4 and so on */
{
    if (count && count & (count - 1)) return things;
    return or_stop(realloc(things, (count ? 2 * (size_t)count : 1) * size));
}
