/* level.h: lines that put the depth maps of all frames on one scale, worked out by the graphics card.
 * In:     of each frame the value of its map at each spot, and targets
 * Out:    as src/1_maps/rounds.c gives it
 * Test:   tests/1_maps/test_scale.c
 *
 * What the functions do and give back: src/shared/card_asks.h. */
#pragma once
#include "card_asks.h"

struct card_level *level_begin(const float *seen, int frames, int spots);
bool level_fit(struct card_level *there, int first, int count, const float *targets, struct line_fit *to);
bool level_agree(struct card_level *there, const int *frames, int count, const struct line_fit *by, int least, float *to);
bool level_apart(struct card_level *there, const struct line_fit *by, float *to);
void level_end(struct card_level *there);
