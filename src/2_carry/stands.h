/* stands.h: which foot stands from when until when, as the pictures of the rehearsal video have it, or as the dance's text says that it was looked up.
 * In:     what was read of a dancer; lines of the dance's text
 * Out:    for each foot the stretches in which it stands
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "even.h"
#include "taken.h"

struct stands { struct run *runs; int count; };    /* one after another */

/* What the dance's text says of her feet, in frames of the movement; and the stretch of it that is carried over. */
struct said_of_feet { struct stretch of; const struct foot_text *lines; int count; };

/* larger: how long her leg is on the skeleton that the movement is stored on, against the AI model's. */
void stands_find(const struct taken *t, double larger, const struct said_of_feet *said, struct stands feet[SIDES]);
/* Lets the stands of one foot, which are found while it surely lies still, begin as the dancer sets it down and end as it leaves. fast: how it goes in the picture, m/s; ball: where it is read. */
void stands_from_touch(struct stands *s, const double *fast, const struct vec *ball, const struct said_of_feet *said, int side);
double stands_floor(const double *high, int count);    /* where the floor is for a foot that is so high in each frame */
void stands_free(struct stands feet[SIDES]);
