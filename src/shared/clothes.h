/* clothes.h: how far out a dancer's clothes and body are round her hips in one frame, and so how deep a point or an arm is in them. The check and what keeps
 *            arms out of clothes both ask here, so that they never differ.
 * In:     points of her clothes and body, points of her arms, and her hips, all on the stage
 * Out:    m
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "skin.h"

enum { WAYS_ROUND = 72, HEIGHTS = 60 };    /* 5 degrees and 2 cm: finer, and a skirt's points leave gaps */
struct clothes { float out[HEIGHTS][WAYS_ROUND]; };    /* m from the upright line through her hips; 0 where there is nothing */

void clothes_take(struct clothes *clothes, const struct vector *at, int count, struct vector hips);
double clothes_depth(const struct clothes *clothes, struct vector at, struct vector hips);    /* 0 outside */

/* Which points of her are looked at: of both arms from the elbow on, and all of the clothes and the body under them. */
void clothes_choose(const struct character *character, struct skin *arms, struct skin *clothes);
double clothes_arm_depth(const struct clothes *clothes, const struct skin *arms, const struct vector *at, struct vector hips, int side, float *room);    /* room: for as many numbers as arms has points */
