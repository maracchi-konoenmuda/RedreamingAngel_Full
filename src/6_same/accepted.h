/* accepted.h: whether a dance still is, bit by bit, what the owner has accepted: every frame that the accepted dance itself says is so.
 * In:     two dances side by side, the accepted one first
 * Out:    of each stretch of accepted frames which sections it is of, and what in it is another; in the end whether nothing is
 * Test:   tests/6_same/test_same.c */
#pragma once
#include "dances.h"

enum accepted_is { ALL_KEPT, NOT_KEPT, NOTHING_ACCEPTED };
enum accepted_is accepted_say(struct dances *d, int begins);    /* begins: the frame of the timeline in which both dances begin */
