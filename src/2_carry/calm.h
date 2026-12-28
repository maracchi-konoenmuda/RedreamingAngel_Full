/* calm.h: tells what is danced from what only shakes, and has the latter go by its own slow way.
 * In:     where something is, or how it is turned, picture by picture, evened already
 * Out:    the same, calm where it hardly leaves its own slow way; where it goes further all is as it was, so that no accent is lost
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "exact.h"

static const double SLOW_WAY = 14;                   /* pictures, the sigma of a bell curve: what goes to and fro faster than about once in a second is no part of the slow way */

void calm_places(struct vec *places, int count);     /* z: how far away from the camera */
void calm_turns(struct quat *turns, int count);      /* written down the same way round all through; not 1 long any more afterwards */
