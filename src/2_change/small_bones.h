/* small_bones.h: the small bones that round her joints: how they go on when a limb is bent otherwise. How they go with it is learned from her own dance.
 * In:     a dancer, and her dance before any change
 * Out:    where the small bones are, in a frame in which a limb was bent otherwise
 * Test:   tests/2_change/test_change.c
 *
 * How a small bone goes with the joints of a limb is worked out by src/shared/small_bone.c, as when arms are cleared. Here it is for arms and legs, and nobody names the bones:
 * what does not follow a limb so is left as it is. */
#pragma once
#include "body.h"
#include "small_bone.h"

enum limb_kind { ARMS, LEGS, LIMB_KINDS };
struct small_bones;
struct small_bones *small_learn(const struct body *b);
/* from: how the joints of that limb were turned before it was bent, small_joints; to: the pose after it. To a small bone that was right in the one it is right in the other. */
void small_follow(const struct small_bones *s, enum limb_kind limb, int side, const struct quat from[LIMB_JOINTS], struct posed *to);
void small_joints(const struct small_bones *s, enum limb_kind limb, int side, const struct posed *p, struct quat joints[LIMB_JOINTS]);    /* as their parents see them */
int small_joint(const struct small_bones *s, enum limb_kind limb, int side, int nth);    /* which bone it is */
bool small_is_on(const struct small_bones *s, enum limb_kind limb, int side, int nth, int *bone);    /* the nth of that limb; false behind the last */
