/* in_body.h: which of many places are in somebody's body as it is drawn, clothes and all, and where on her surface each of these is nearest to; in many poses at once.
 * In:     the triangles of her body; for each pose where their corners are, which way she looks, and the places
 * Out:    of each place the nearest triangle, if it is in her; and where on that
 * Test:   tests/shared/test_in_body.c */
#pragma once
#include "drawn_body.h"

/* A place is in her if a line straight ahead from there comes out of her once more often than it goes in. So she may be open anywhere but in front.
 * Of the triangles only the outer ones count for what is nearest; of two that are equally near, the first. */
struct in_pose { const struct vector *body, *places; struct ahead_of of; };
enum { NOT_IN_HER = -1 };                                    /* or further than that from all of her surface */

/* triangles: room for so many places for each pose. within: m. The graphics card is asked, or, if there is none, all cores: the answers are the same. */
void in_body_ask(const struct drawn_body *body, int places, double within, const struct in_pose *poses, int count, int *triangles);

/* Where on that triangle: by which share of its corners, how far, and which way. */
struct nearest { int triangle; double share[3], far; struct vec way; };
struct nearest in_body_nearest(const struct drawn_body *body, const struct vector *at, struct vec place, int triangle);
