/* shoes.h: step 2: sets the shoes on the floor, each on the sole that is drawn, of her own body and in every outfit.
 * In:     the movement on the stored skeleton; the soles of a dancer as she stands
 * Out:    the movement with feet that stand flat: not tilted to the side, the toes flat if the heel is up, and no point of a sole deeper in the floor than when she just stands
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "onto_stored.h"

struct sole_point { struct vec from_ankle, from_ball; double toes; };    /* m, as she stands; toes: of 1, how much the toes move it */
struct shoe { int count; struct sole_point *points; struct vec ankle_to_ball; double ankle_high, ball_high; };

/* Adds what her shoes in one outfit have; the bones are the same in all of them. */
void shoes_take(const struct character *c, struct shoe shoes[SIDES]);
void shoes_free(struct shoe shoes[SIDES]);

void shoes_on_floor(struct on_stage *who, const struct stored *stored, const struct shoe shoes[SIDES], struct stretch of);
