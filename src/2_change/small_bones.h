/* small_bones.h: the small bones that round her joints: how they go on when a limb is bent otherwise. How they go with it is learned from her own dance.
 * In:     a dancer, and her dance before any change
 * Out:    where the small bones are, in a frame in which a limb was bent otherwise
 * Test:   tests/2_change/test_change.c
 *
 * As in src/3_clear/rounding.c a small bone's place and turn are a sum, with weights of its own, of the numbers that say how the limb is bent, and of their squares. Here it
 * is for arms and legs, and nobody names the bones: what does not follow a limb so is left as it is. */
#pragma once
#include "body.h"

enum limb_kind { ARMS, LEGS, LIMB_KINDS };
struct small_bones;
struct small_bones *small_learn(const struct body *b);
void small_free(struct small_bones *s);
/* from: a pose before that limb was bent, to: the same pose after it; to a small bone that was right in the one it is right in the other. */
void small_follow(const struct small_bones *s, enum limb_kind limb, int side, const struct quat *from, struct posed *to);    /* from: turns of all bones, as their parents see them */
bool small_is_on(const struct small_bones *s, enum limb_kind limb, int side, int nth, int *bone);    /* the nth of that limb; false behind the last */
