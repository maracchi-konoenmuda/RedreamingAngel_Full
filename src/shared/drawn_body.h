/* drawn_body.h: the surface of somebody's body as it is drawn, clothes and all: whether a place is in her, and where on her it is nearest to.
 * In:     a character, which bones carry the part of her that is asked for, and where the points of that part are in a pose
 * Out:    the triangles of that part, and which of them are seen from outside; the nearest place on them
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

/* Where on her it is nearest: at which triangle, by which share of its corners, how far, and which way. False if no outer triangle is nearer than within (m).
 * at: of the points of body->skin, as skin_place gives them. */
struct nearest { int triangle; double share[3], far; struct vec way; };
bool drawn_body_nearest(const struct drawn_body *body, const struct vector *at, struct vec place, double within, struct nearest *nearest);

void drawn_body_on_triangle(struct vec place, struct vec a, struct vec b, struct vec c, double *share);    /* the place on one triangle that is nearest: a corner, on an edge, or within it. share: of each corner */

/* Whether places are in her: a line straight ahead from there comes out of her once more often than it goes in. So she may be open anywhere but in front. */
struct ahead_of { struct vec middle, aside, up, ahead; };    /* where that is and which way it goes: three ways, each 1 long and square to the others */
struct look_ahead;                                           /* room for one core */
struct look_ahead *look_ahead_begin(const struct drawn_body *body);
void look_ahead_from(struct look_ahead *look, const struct vector *at, const struct ahead_of *of);    /* anew for each pose */
bool look_ahead_is_in(struct look_ahead *look, struct vec place);
void look_ahead_end(struct look_ahead *look);
