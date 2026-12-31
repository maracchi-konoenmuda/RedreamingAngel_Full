/* otherwise.h: what a wish changes of a dancer: only the bones that go otherwise than before have rows of their own here; all others go on as in the block that holds her whole dance.
 * In:     how she goes, and the bones that a kind of change turns or moves
 * Out:    how she goes with them: poses, and where her bones are in the room in all frames
 * Test:   tests/2_change/test_otherwise.c
 *
 * A wish changes some ten of her 200 to 300 bones. So it neither copies the others, nor does anybody look through them for what is new. */
#pragma once
#include "danced.h"

struct otherwise {
    const struct danced *was;                /* as the wishes above have made it, and followed */
    struct on_parent **rows;                 /* of each bone: its rows, frame after frame; NULL if it goes as before */
    int count, *bones;                       /* those that have rows, in the order in which they were asked for */
    struct danced goes;                      /* where she is in the room: other_follow. Its rows are those of was */
};

void other_begin(struct otherwise *o, const struct danced *was);
void other_end(struct otherwise *o);
/* The same rows, but only those of the bones that are asked for; the others go as before. To be ended before of is. */
void other_only(struct otherwise *some, const struct otherwise *of, const bool *asked);
void other_only_end(struct otherwise *some);
/* The rows of a bone, to be written to; at first they are as before. Several cores may ask for the same ones once they are there, but not for the first time. A place that the dance does not give (placed), and a turn (turned), has to stay. */
struct on_parent *other_rows(struct otherwise *o, int bone);
void other_store(const struct posed *p, int bone, struct otherwise *o, int frame);    /* the bone as it now is in the pose, as far as the dance moves it */
static inline const struct on_parent *other_at(const struct otherwise *o, int frame, int bone) { return o->rows[bone] ? &o->rows[bone][frame] : &danced_at(o->was, frame)[bone]; }

void other_pose(struct posed *p, const struct otherwise *o, int frame);              /* worked out here, from the rows as they are now */
void other_pose_followed(struct posed *p, const struct otherwise *o, int frame);     /* as it was followed the last time */
void other_follow(struct otherwise *o, int first, int frames);                       /* works out where the needed bones are in these frames, for o->goes */
