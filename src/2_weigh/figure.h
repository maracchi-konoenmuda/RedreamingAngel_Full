/* figure.h: how a dancer is built, as whoever gives her weight has to know it: which part of her weighs how much, what is under her shoes, how thick she is, and how far her joints
 *           bend in all that the game's animators made for her.
 * In:     her character, and the frames of her dance that are accepted
 * Out:    her figure (src/shared/weighed.h)
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "../2_change/body.h"
#include "weighed.h"

extern const int WEIGHED_PART[WEIGHED_BONES];                /* which part of her body (skeleton.h) each of the bones is */

/* What is known of a pose: of each bone, where it is and how it is turned as the bone before it sees it; of the hips, on the stage. */
void figure_seen(const struct body *b, const struct w_figure *f, const struct posed *p, struct vec mark, struct vec place[WEIGHED_BONES], struct quat turn[WEIGHED_BONES]);

/* Where her fingers begin on her palm, as her hand sees it. */
struct vec figure_palm(const struct w_figure *f, int side);

/* other: she in her other outfit, whose shoes may not go into the floor either; NULL if she has one only. accepted: which frames of her dance are; learned from as her clips are. */
void figure_take(const struct body *b, const struct body *other, const bool *accepted, struct w_figure *f);
