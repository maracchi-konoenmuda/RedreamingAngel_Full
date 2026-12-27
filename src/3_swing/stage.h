/* stage.h: where all bones of a dancer are on the stage, in some frames of her dance, in doubles.
 * In:     her file, and her dance or a clip
 * Out:    the place of each bone, how it is turned, and how large it is
 * Test:   tests/3_swing/test_hang.c */
#pragma once
#include "exact.h"
#include "pose.h"

struct stage { int first, count, bones; struct vec *at, *size; struct quat *round; };    /* of each frame all bones, one frame after another */

/* Before the lowest frame and behind the highest she stands still in it. As in the clips, a size counts only for what goes with that bone, not for where others hang on it. */
void stage_begin(struct stage *s, const struct character *her, const struct clip *clip, int first, int count, int lowest, int highest);
void stage_end(struct stage *s);
static inline struct vec *stage_at(const struct stage *s, int f) { return s->at + (size_t)f * s->bones; }          /* f: counted from the first */
static inline struct quat *stage_round(const struct stage *s, int f) { return s->round + (size_t)f * s->bones; }

/* How she stands in the game's own clip of that: the mean of how each bone is turned, and where it is in the last frame. place, turn: as its parent sees it; at, round: on the stage. */
struct standing { struct vec *place, *at; struct quat *turn, *round; };
void standing_begin(struct standing *s, const struct character *her);
void standing_end(struct standing *s);
