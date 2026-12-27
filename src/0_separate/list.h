/* list.h: the list of the clips that are gone, clip by clip, and of those that are left.
 * In:     earlier files
 * Out:    a text for the owner. It holds the game's names, so it is private
 * Test:   tests/0_separate/test_separate.c */
#pragma once
#include "earlier.h"

struct list { char *text; size_t used, room; };

/* file, dance: what the new ones are called. False if there is no memory for it. */
bool list_add(struct list *list, const struct earlier *e, const wchar_t *file, const wchar_t *dance);
void list_free(struct list *list);
