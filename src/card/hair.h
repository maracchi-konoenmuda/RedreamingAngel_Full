/* hair.h: pushes long hair off the surfaces that it lies on, in many frames at once: what library.cu gives out of hair.cu.
 * In:     the surfaces in every frame, once; and for each push where the hair hangs in some of the frames
 * Out:    where its pieces end after that push (card_asks.h)
 * Test:   tests/3_swing/test_pushed_off.c */
#pragma once
#include "card_asks.h"

struct card_hair *hair_begin(const struct card_hair_size *size, const struct card_surface *surfaces, const struct lock_point *points);
struct card_laid hair_lay_room(struct card_hair *hair, int surface, int frames);
bool hair_lay(struct card_hair *hair, int surface, int first, int frames);
struct card_hung hair_room(struct card_hair *hair, int count);
struct card_pushed hair_push(struct card_hair *hair, int count);
void hair_end(struct card_hair *hair);
