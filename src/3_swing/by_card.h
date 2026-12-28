/* by_card.h: has the graphics card push all points of long hair off her and her cape, in many frames at once.
 * In:     the hair and what it lies on; in which frames, and how it hangs there; for a test the variable CARD_STOPS_AFTER: after so many pushes it does as if the card had failed
 * Out:    the ends of its pieces, moved as keeper_meet and keeper_push of on_her.h move them, to the last digit
 * Test:   tests/3_swing/test_hair.c */
#pragma once
#include "follow.h"
#include "on_her.h"

struct by_card;
struct by_card *by_card_begin(const struct on_her *o, int pieces, int first, int count, double off);    /* first, count: the frames that will be asked for. NULL if there is no card, or it cannot */

/* The hair in one frame while it is being pushed: its pieces, and where all her bones are. any: whether this push moved anything. */
struct hung { int frame; struct hanging hair; struct moment m; bool any; };
bool by_card_push(struct by_card *b, struct hung *const *those, int count);    /* no frame twice. False if the card did not do it: then nothing of it counts */
void by_card_end(struct by_card *b);
