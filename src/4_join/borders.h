/* borders.h: where one stretch of a dance meets the next, whatever hangs, and every small bone, goes on as it did: in place, and as fast.
 * In:     a dance that is open; the frame in which the later of two stretches begins; which frames may change
 * Out:    the same dance, of which one side gives way
 * Test:   tests/4_join/test_join.c */
#pragma once
#include "dance_text.h"
#include "tracks.h"

enum { GIVES = 45 };                                         /* frames in which one side gives way: 0.75 s, over fewer hair is seen to be pulled */
enum side { LATER_GIVES, EARLIER_GIVES, NO_SIDE_GIVES };

enum side border_side(const bool *is_free, int count, int border);    /* the later one, if all its frames are free */
struct border_told { int bones; double degrees, metres; };             /* how many gave way, and how far the farthest was off */
void border_join(struct tracks *t, const struct character *her, int border, enum side side, struct border_told *told);
