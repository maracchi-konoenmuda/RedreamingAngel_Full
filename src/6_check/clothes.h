/* clothes.h: how far out a dancer's clothes and body are round her hips in one frame, and so how deep a point is in them.
 * In:     points of her clothes and body, and points of an arm, as seen from her hips
 * Out:    m
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "space.h"

enum { WAYS_ROUND = 72, HEIGHTS = 60 };    /* 5 degrees and 2 cm: finer, and a skirt's points leave gaps */
struct clothes { float out[HEIGHTS][WAYS_ROUND]; };    /* m from the upright line through her hips; 0 where there is nothing */

/* at: on the stage. */
void clothes_take(struct clothes *clothes, const struct vector *at, int count, struct vector hips);
double clothes_depth(const struct clothes *clothes, struct vector at, struct vector hips);    /* 0 outside */
