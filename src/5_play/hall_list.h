/* hall_list.h: a list that grows, for all that the hall is put together from.
 * In:     things, one or many at a time
 * Out:    room for them, one after another; what is not given is 0
 * Test:   tests/5_play/test_hall.c */
#pragma once
#include "memory.h"
#include <stdlib.h>
#include <string.h>

struct hall_list { void *at; size_t count, room; };

/* Where the first of the new ones lies, until the next are added. one: NULL for nothing but 0. */
static inline void *hall_add(struct hall_list *l, const void *one, size_t count, size_t size)
{
    if (l->count + count > l->room) {
        l->room = (l->count + count) * 2;
        l->at = realloc(l->at, l->room * size);
        if (!l->at) stop_for_memory();
    }
    void *to = (char *)l->at + l->count * size;
    if (one) memcpy(to, one, count * size);
    else memset(to, 0, count * size);
    l->count += count;
    return to;
}
static inline void hall_list_free(struct hall_list *l) { free(l->at); *l = (struct hall_list){ 0 }; }
