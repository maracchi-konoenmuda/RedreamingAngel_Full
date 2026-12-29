/* flesh_lists.h: cuts a cage into cells, and lists what lies where in it and on its surface, and the edges of the arms, before any frame is worked out.
 * In:     how large the cage is, how soft, and the arms' triangles (pressed_flesh.h)
 * Out:    all rows of struct flesh_at (pressed_at.h) that never change
 * Test:   tests/4_press/test_flesh.c */
#pragma once
#include "pressed_at.h"

void flesh_lists(struct flesh_at *f, const struct flesh_of *of);
