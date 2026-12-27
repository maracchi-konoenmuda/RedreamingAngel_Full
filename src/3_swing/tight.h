/* tight.h: a short tight skirt, lifted off her about where it hangs, as a hinged flap is: pushed straight away from the middle of a thigh, a strip at the front of her, between both, would slip off to one side.
 * In:     its strips, and where her bones and the round bodies on them are
 * Out:    the ends of the strips, moved so that none is deeper in a body than as she stands
 * Test:   tests/3_swing/test_tight.c */
#pragma once
#include "hanging.h"
#include "spots.h"
#include "stage.h"

void tight_hinge(struct hanging *h, int piece, const struct standing *stands);    /* finds about what it is lifted; and lets it go further than the settings say */
/* lines: of the bodies of that spot. */
void tight_note(const struct hanging *h, struct spot_on *s, const struct line *lines, const struct vec *at, const struct quat *round);    /* how deep it is as she stands */
void tight_lift(struct hanging *h, const struct spot_on *s, const struct line *lines, const struct vec *at, const struct quat *round);
void tight_tie(struct hanging *h);                           /* neighbouring strips get nearer to being as far apart as they are drawn to be */
struct vec tight_place(const struct piece *p, struct vec led, double lifted);    /* where it begins, if it is lifted off by so much, in radians */
