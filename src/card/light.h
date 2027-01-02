/* light.h: takes the grain out of the light of the ray-traced stage: what library.cu gives out of light.cu.
 * In:     Direct3D's buffers and its fence (light_asks.h)
 * Out:    the picture without grain, in another of these buffers
 * Test:   tests/5_play/test_hall_motion.c */
#pragma once
#include "card_asks.h"

bool light_begin(const void *luid, void *fence);
bool light_room(int wide, int high, void *const handles[LIGHT_BUFFERS]);
bool light_clean(const struct light_asked *asked);
void light_end(void);
