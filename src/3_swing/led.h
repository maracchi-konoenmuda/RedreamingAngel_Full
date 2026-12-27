/* led.h: how her thighs carry a short tight skirt. In the game's clips its animators lift each strip with the thigh, and also slide it up her hips and shorten it: turned alone, as other skirts are, it would be cut by the top of a lifted thigh. So where the strips are is taken from all the moments of her clips at which her thighs are much the same.
 * In:     what hangs on her, with its settings; her clips; where her bones are in each frame of the dance
 * Out:    of each strip, and what lies on it, where it begins, how it is turned and how large it is in each frame, before anything swings
 * Test:   tests/3_swing/test_tight.c */
#pragma once
#include "hanging.h"
#include "stage.h"

struct led_piece { struct vec place, size; struct quat turn; };    /* as its parent sees it */
struct led { int pieces; struct led_piece *of; };                  /* of each frame all pieces; NULL if her thighs carry nothing */

enum { LED_EVENED_OVER = 5 };                                      /* frames on either side, at most: over so many it is evened out, as one moment gives way to another */
bool led_find(struct led *led, struct hanging *h, const struct stage *s, char why[REASON_ROOM]);
void led_take(const struct led *led, struct hanging *h, int f, double share);    /* has the pieces go to where they are between a frame and the next */
static inline const struct led_piece *led_at(const struct led *led, int f) { return led->of + (size_t)f * led->pieces; }
