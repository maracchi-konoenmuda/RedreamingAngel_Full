/* flesh.h: flesh that gives way to arms, worked on by the graphics card.
 * In:     what is known of it (src/shared/pressed_at.h), and for each frame where flesh and arms would be
 * Out:    how far each node goes
 * Test:   tests/4_press/test_flesh.c
 *
 * What the functions do and give back: src/shared/card_asks.h. */
#pragma once
#include "card_asks.h"

struct card_flesh *flesh_begin(const struct flesh_at *f);
bool flesh_frame(struct card_flesh *there, const float (*rest)[3], const float (*arms)[3]);
bool flesh_do(struct card_flesh *there, int stage, int which, float by, int count);
bool flesh_run(struct card_flesh *there, const struct flesh_run *run);
bool flesh_counted(struct card_flesh *there, struct flesh_counted *to);
bool flesh_pairs(struct card_flesh *there, int room);
bool flesh_goes(struct card_flesh *there, float (*goes)[3]);
void flesh_end(struct card_flesh *there);
