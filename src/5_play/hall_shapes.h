/* hall_shapes.h: simple shapes of our own for what the game has no part for.
 * In:     where a shape stands, and how large it is each way
 * Out:    its triangles in the hall's lists
 * Test:   tests/5_play/test_crowd.c */
#pragma once
#include "hall_set.h"

/* Both reach 1 m from their middle to all sides, but a pillar goes from 0.5 m below it to 0.5 m above. */
void hall_ball(struct hall_set *set, struct matrix at, uint material);
void hall_pillar(struct hall_set *set, struct matrix at, uint material);
