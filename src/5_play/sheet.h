/* sheet.h: a row of the reference sheet in place of the stage: dancers side by side on plain ground, seen from far away.
 * In:     the words of a hidden run after "sheet"; the dancers as they are now
 * Out:    the picture: only them, each in her place whoever else is there, without floor, marks, glow or writing
 * Test:   tests/9_sheet/test_sheet.c */
#pragma once
#include "picture.h"
#include "dance_text.h"

/* "off", or how bright the ground is, who stands where from left to right, and which side of them is seen: "255 -2- behind". False if it is none of that. */
bool sheet_choose(const char *words, int dancers);
bool sheet_is_chosen(void);
void sheet_draw(struct window_size window, const struct dance_text *text, struct figure *const worn[MOST_DANCERS], const struct pose *const poses[MOST_DANCERS], const struct pressed_in *const pressed[MOST_DANCERS],
                const uint32_t bones[MOST_DANCERS]);
