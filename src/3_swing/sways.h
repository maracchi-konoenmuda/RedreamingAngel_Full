/* sways.h: hair and clothes that sway while a dancer stands, as the game's animators have them do in a clip of hers. Only where they are drawn to sways; they still lag, swing on and are kept out of her.
 * In:     what hangs on her; her clips; the lines "sways" of the dance's text
 * Out:    how each piece is drawn to be turned in each frame
 * Test:   tests/3_swing/test_sways.c */
#pragma once
#include "hanging.h"
#include "stage.h"

struct sways { int pieces; struct quat *of; };                     /* as its parent sees it, of each frame of the stage all pieces; NULL if no line says so of her */

/* within: the first and last frame of the dance. Beyond them she stands still, but the clip goes on, so that all is flowing already as the dance begins. What her thighs carry does not sway: led_find has to come first. */
bool sways_find(struct sways *w, const struct hanging *h, const struct stage *s, struct frames within, const struct dance_text *text, int dancer, char why[REASON_ROOM]);
void sways_take(const struct sways *w, struct hanging *h, int f, double share);    /* has the pieces be drawn to where they are between a frame and the next */
