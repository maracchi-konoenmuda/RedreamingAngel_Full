/* small_bone.h: how a small bone goes with the joints beside it: learned from how both went in many frames.
 * In:     how joints are turned in a frame, and where the small bone is then
 * Out:    the numbers that say how the joints are bent, and for each number the weight with which it counts for the small bone
 * Test:   tests/3_clear/test_clear.c
 *
 * Its place and turn are a sum, with weights of its own, of the numbers that say how the joints are bent, and of their squares. The weights are those that meet all frames best. */
#pragma once
#include "exact.h"

enum { PLACE_AND_TURN = 6 };                 /* what comes out: three numbers each */
#define JOINT_NUMBERS(joints, pairs) (1 + 6 * (joints) + 3 * (pairs))    /* 1; how each joint is turned, a line of three numbers; their squares; and for each pair the one's by the other's */
struct joint_pair { int one, other; };
enum { LIMB_JOINTS = 3, LIMB_NUMBERS = JOINT_NUMBERS(LIMB_JOINTS, 1) };    /* of an arm or a leg by itself */
static const struct joint_pair LIMB_PAIR = { 1, 2 };                       /* forearm and hand, or calf and foot */

void joint_numbers(const struct vec *lines, int joints, const struct joint_pair *pairs, int pair_count, double *to);
void small_bone_is(struct vec place, struct quat built, struct quat turn, double to[PLACE_AND_TURN]);    /* built: how it is turned as she was built */

enum { LEARNED_EACH = 4 };                   /* of a dance each so-manieth frame is learned from; those between are all but the same */
struct learning { int numbers, frames; double *apart; };
void learn_begin(struct learning *l, int numbers);
void learn_frame(struct learning *l, const double *numbers);
bool learn_ready(struct learning *l);        /* after the last frame. False if there are no weights that meet them */
void learn_weights(const struct learning *l, double *sums);    /* sums: over all frames, each number times what the bone had there; then the weights */
void learn_end(struct learning *l);
