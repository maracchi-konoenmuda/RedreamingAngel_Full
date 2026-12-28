/* soles.h: puts a dancer as far away as the line of her soles says while her feet stand, and evenly in between.
 * In:     what was read of her; how far away each sole is, frame by frame; which foot stands when
 * Out:    her legs and hips, further away or nearer
 * Test:   tests/2_carry/test_camera_moves.c */
#pragma once
#include "stands.h"

void soles_hold(struct taken *t, const struct stands feet[SIDES]);    /* nothing happens where no line of a sole was seen */
