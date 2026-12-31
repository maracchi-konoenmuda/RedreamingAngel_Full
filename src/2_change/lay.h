/* lay.h: lays a change on a dancer: as much of it as is there in each frame, on the parts that are asked for, with feet that stand and legs that reach.
 * In:     how she goes, and how she would go if the change were wholly there, as a kind of change made it
 * Out:    how she goes with it. What the change does not touch is the same bit by bit
 * Test:   tests/2_change/test_change.c */
#pragma once
#include "kinds.h"

/* goes: begun with c->was; afterwards it is followed too. False if her body cannot do it; why then says by how much it falls short. */
bool change_lay(struct change *c, struct otherwise *goes, char why[REASON_ROOM]);
