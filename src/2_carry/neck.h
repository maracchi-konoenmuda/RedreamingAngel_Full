/* neck.h: how a neck is turned, so that it bends as far as the dancer's.
 * In:     where the dancer's neck points, how their chest and their head are turned
 * Out:    how the neck is turned, against how she stands with her arms held out
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "exact.h"

/* points: from the root of the neck to the head, on our stage's axes, one for each picture. The caller frees what comes back. */
struct quat *neck_turns(const struct vec *points, const struct quat *chest, const struct quat *head, int count);
