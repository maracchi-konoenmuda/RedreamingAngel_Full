/* flesh.h: has flesh give way to arms, frame after frame: the graphics card works it out, or all cores do.
 * In:     the cage, the arms, and for one frame after another where both would be (pressed_flesh.h)
 * Out:    how far each node goes from where it would be, so that nothing went through anything and no cell was turned inside out; and how far an arm that found no room stays before the flesh
 * Test:   tests/4_press/test_flesh.c */
#pragma once
#include "pressed_flesh.h"

struct flesh;
struct flesh *flesh_begin(const struct flesh_of *of);        /* what of points to has to stay as long */
/* The first frame of a stretch. Arms may lie in her already: the flesh is first drawn back to her ribs, and then comes out again until it meets them. */
bool flesh_start(struct flesh *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told);
bool flesh_next(struct flesh *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told);    /* 1/60 s later. goes: of each node, m, as asked.rest is seen */
void flesh_end(struct flesh *f);
