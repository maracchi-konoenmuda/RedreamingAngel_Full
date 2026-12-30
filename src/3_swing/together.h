/* together.h: locks that hang side by side go as one: each takes on some of the speed of those beside it, and they get neither into one another nor far apart.
 * In:     what hangs, as she stands and at the moment; the lines "goes-together" of the dance's text
 * Out:    the speeds and the ends of the pieces that such a line names
 * Test:   tests/3_swing/test_kept_off.c */
#pragma once
#include "hanging.h"

double together_by(const struct dance_text *text, int dancer, const char *settings);    /* 1/s; 0 if no line names these settings */
void together_find(struct hanging *h);                       /* which hang side by side as she stands */
void together_share(struct hanging *h, double step);         /* s */
void together_space(struct hanging *h);
