/* evened.h: evens over time how flesh gives way, and lets it down before an arm comes, and not only once it is there.
 * In:     one frame of the dance after another: the cage, the arms, and how far each node goes by flesh.h
 * Out:    the same frames, some later: how far each node goes then; and how deep the arms still are in what is drawn
 * Test:   tests/4_press/test_evened.c */
#pragma once
#include "drawn.h"

struct evened;
struct evened *evened_begin(const struct cage *c);           /* c has to stay as long */
void evened_free(struct evened *e);                          /* NULL: nothing to do */
/* The next frame, none left out. places, rest, arms: as for cage_place. goes: of each node, m; NULL: nothing gives way in it, and no arm presses. */
void evened_take(struct evened *e, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], const float (*goes)[3]);
void evened_over(struct evened *e);                          /* no other comes */
/* Gives them back in the same order, each once what comes after it is known; false until then, and once all are given. */
bool evened_give(struct evened *e, float (*goes)[3], struct drawn_told *told);
