/* edges.h: where in a section the new dance goes over into what is around it: never in a fast stretch of a move.
 * In:     the frames asked for; what was read of all dancers in them, and the movement as it is; the moves of the dance's text
 * Out:    the frames that are carried over: the same, or somewhat fewer at an end, where all of them are calmer
 * Test:   tests/2_carry/test_edges.c */
#pragma once
#include "onto_stored.h"

struct stretch edges_find(const struct on_stage *all, int count, const struct skeleton *s, const struct dance_text *text, struct stretch of, int least);    /* least: so many frames have to be left */
