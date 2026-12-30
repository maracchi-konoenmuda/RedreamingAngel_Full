/* alike.h: finds in which frames two dances of one dancer are alike, key by key.
 * In:     the movement of both
 * Out:    the frames in which nothing needs to be measured a second time
 * Test:   tests/6_check/test_check_against.c */
#pragma once
#include "clip.h"

/* Of each frame of a, whether it and those beside it are alike in b: a moment between two frames is mixed of both. False for all if their movement is not kept in the same way. To be freed. */
bool *alike_frames(const struct clip *a, const struct clip *b);
bool alike_all(const struct clip *a, const struct clip *b);
