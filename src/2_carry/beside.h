/* beside.h: the small bones that round a figure's joints: where they go as the joints bend, learned from the clips of that figure.
 * In:     the figure on whose skeleton the movement is stored; a movement
 * Out:    how these bones go in it
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "stored.h"

struct beside;
struct beside *beside_learn(const struct stored *stored);
bool beside_has(const struct beside *b, int bone);
void beside_follow(const struct beside *b, const struct skeleton *s, struct moves *m);
void beside_free(struct beside *b);
