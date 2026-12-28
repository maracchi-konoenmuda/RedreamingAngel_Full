/* card.h: whether there is a graphics card that can be asked, and how to ask it.
 * In:     card.dll beside the program, which build.cmd makes if NVIDIA's CUDA toolkit is there; the variable WITHOUT_CARD: if it is set, the card is left out
 * Out:    the questions, or NULL and one line that says why it goes on without
 * Test:   tests/shared/test_in_body.c */
#pragma once
#include "card_asks.h"

/* NULL: then do it in C. The first call opens the library, and that takes a moment. Not to be called by several cores at once. */
const struct card_asks *card(void);
/* Before and after a question for whose answer is waited: make.exe says at last how long that took in all. Making the card ready is counted already. Several cores may wait at once: that time counts once. */
void card_is_asked(void);
void card_has_answered(void);
void card_failed(void);                      /* it did not answer: says so, and card() gives back NULL from now on */
