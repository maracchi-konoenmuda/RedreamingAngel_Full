/* soft_drawn.h: the drawn triangles of a dancer that her soft chest carries, through which an arm must not show.
 * In:     the cage round her chest
 * Out:    these triangles, their corners, where in the cage each corner lies, and what carries it
 * Test:   tests/shared/test_soft_cage.c */
#pragma once
#include "soft_cage.h"

struct soft_drawn {
    struct pressed_point *all; int count;                    /* the cage's points; and after them the corners beside it, which stay where they are: their share is 0 */
    struct carried carried;                                  /* all of them */
    int (*triangles)[3], triangle_count;                     /* of `all` */
};
void soft_drawn_take(struct soft_drawn *d, const struct soft_cage *c);
void soft_drawn_free(struct soft_drawn *d);
