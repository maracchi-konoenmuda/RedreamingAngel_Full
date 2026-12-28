/* rounding.h: the small bones that round an elbow and a shoulder: how they go on when the arm is bent otherwise. How they go with the arm is learned from the dance itself.
 * In:     the keys of an arm and of the small bones on it, over a whole dance
 * Out:    the keys of the small bones in some frames, after the arm was changed there
 * Test:   tests/3_clear/test_clear.c */
#pragma once
#include "worn.h"

struct rounding;
struct rounding *rounding_learn(struct worn *worn, int side);
void rounding_note(struct rounding *r, int first, int count);      /* how arm and small bones are in these frames of the dance: from there they will go on */
void rounding_follow(struct rounding *r, int first, int count);    /* the same frames or some of them, after the arm was changed */
void rounding_free(struct rounding *r);
