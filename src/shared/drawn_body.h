/* drawn_body.h: the surface of somebody's body as it is drawn, clothes and all. Whether a place is in her, and where on her it is nearest to: in_body.h.
 * In:     a character, and which bones carry the part of her that is asked for
 * Out:    the triangles of that part, and which of them are seen from outside
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "bone_name.h"
#include "exact.h"
#include "skin.h"

struct drawn_body {
    struct skin skin;                /* the points of the triangles */
    int count, (*corners)[3];        /* the triangles, clockwise as seen from the front */
    bool *outer;                     /* of each: it is seen from outside, and does not lie under others */
};

/* The bones that carry her trunk, and those of her arms; for what is asked for. */
bool moves_trunk(const char *bone);
bool moves_arm(const char *bone);
bool moves_upper_arm(const char *bone);
static const double WHOLLY_OF_ARM = 0.98;    /* of 1: so much of an arm's point its bones carry, or it is not asked whether it is in her */
/* m, how deep an arm may be in her, a forearm or a hand besides what her chest gives there: skin on skin; an upper arm where hardly any of what it is in is her chest, near where it hangs on her; and one in her
 * chest itself, as in her own clips. of_chest: of 1, how much of what it is in goes with her chest. */
double arm_may_be_in(bool is_upper, double of_chest);

/* All triangles of which each corner is carried by more than half by those bones. */
void drawn_body_choose(const struct character *character, bool (*carries)(const char *bone), struct drawn_body *body);
void drawn_body_free(struct drawn_body *body);
