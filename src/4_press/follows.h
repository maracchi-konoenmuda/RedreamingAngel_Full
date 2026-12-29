/* follows.h: has flesh follow the arms frame after frame, and begins afresh where one is stuck.
 * In:     the cage, the arms, and for one frame after another where both would be (pressed_flesh.h)
 * Out:    how far each node goes
 * Test:   tests/4_press/test_follows.c */
#pragma once
#include "flesh.h"

struct follows;
struct follows *follows_begin(const struct flesh_of *of);    /* what of points to has to stay as long */
void follows_end(struct follows *f);                         /* NULL: nothing to do */
bool follows_next(struct follows *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told);    /* 1/60 s later. False if the card has failed: then all has to be done again */
int follows_afresh(const struct follows *f);                 /* so often it went on from a fresh beginning */
