/* sudden.h: whether a change comes or goes so fast that it is no accent any more, but a jump.
 * In:     a change that was laid on a dancer, how she goes with it, followed, and how she went before
 * Out:    how much of a jump it adds where it comes and where it goes, against the most that the check of faults lets pass
 * Test:   tests/2_change/test_change_limits.c */
#pragma once
#include "kinds.h"

enum sudden_where { WHERE_IT_COMES, WHERE_IT_GOES, SUDDEN_ENDS };
/* 1 is as much as may be. Of joints in the room and of how bones turn against each other, whichever is worse; what she did there before, or would do anyway in what is taken over, does not count. */
void sudden_of(const struct change *c, const struct otherwise *goes, double adds[SUDDEN_ENDS]);
