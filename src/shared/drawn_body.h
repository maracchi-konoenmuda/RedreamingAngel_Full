/* drawn_body.h: the surface of somebody's body as it is drawn, clothes and all. Whether a place is in her, and where on her it is nearest to: in_body.h.
 * In:     a character, and which bones carry the part of her that is asked for
 * Out:    the triangles of that part, and which of them are seen from outside
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "exact.h"
#include "skin.h"

struct drawn_body {
    struct skin skin;                /* the points of the triangles */
    int count, (*corners)[3];        /* the triangles, clockwise as seen from the front */
    bool *outer;                     /* of each: it is seen from outside, and does not lie under others */
};

/* All triangles of which each corner is carried by more than half by those bones. */
void drawn_body_choose(const struct character *character, bool (*carries)(const char *bone), struct drawn_body *body);
void drawn_body_free(struct drawn_body *body);
