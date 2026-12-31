/* in_the_room.h: a chest that faces the room as in a clip, on hips that go their own way.
 * In:     how she goes in some frames in the clip, and how she is to go: her hips by the dance, her back as in the clip
 * Out:    her back, bent so that her chest is turned in the room as in the clip
 * Test:   tests/2_bring/test_bring.c */
#pragma once
#include "skeleton.h"

/* clip: all of her as in the clip. to: the same with the hips of the dance; the joints of its back are set anew in each frame, and is_set is true of these bones. */
void chest_in_the_room(const struct skeleton *s, const struct moves *clip, struct moves *to, bool *is_set);
