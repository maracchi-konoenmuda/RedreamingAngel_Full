/* stored.h: the figure on whose skeleton the movement is stored. She is not in the dance, but her own clips say how a body goes: how she stands, and what
 *         the small bones round her joints do as these bend.
 * In:     her file, which is one of the earlier project
 * Out:    her skeleton; the clip in which she stands, and those in which she dances
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "skeleton.h"

enum { MOST_CLIPS_TO_LEARN = 8 };

struct stored {
    struct skeleton skeleton;
    struct moves clips[MOST_CLIPS_TO_LEARN];     /* first the one in which she stands, then those in which she dances */
    int clip_count;
};

bool stored_open(const wchar_t *path, struct stored *s, char why[REASON_ROOM]);
void stored_close(struct stored *s);

/* A clip as moves, all its bones. What it moves in one key is so in all frames. */
void clip_moves(const struct clip *clip, const struct skeleton *s, struct moves *m);
