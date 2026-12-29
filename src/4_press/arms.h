/* arms.h: what of a dancer's arms presses against her: the drawn triangles of both, with hands and sleeves, but not the piece at the shoulder that grows out of her trunk.
 * In:     her file, with one outfit, as she was built
 * Out:    the triangles, their corners, and what each corner goes with
 * Test:   tests/4_press/test_cage.c */
#pragma once
#include "whose.h"

struct arms { struct carried points; int triangle_count, (*triangles)[3]; };
void arms_take(struct arms *a, const struct sorted *s, const struct matrix *built);
void arms_free(struct arms *a);
