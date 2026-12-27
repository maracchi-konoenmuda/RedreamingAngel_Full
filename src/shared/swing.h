/* swing.h: hair, clothes and what dangles swing where the clips leave them still, by the game's settings for them.
 * In:     a character, the clips she is in, and her pose as they have it; what swing_step left behind the last time
 * Out:    the same pose, with what swings where it hangs now
 * Test:   tests/5_play/test_swing.c
 *
 * What a clip keys stays keyed: a bone swings only if neither it nor anything that hangs from it moves in the clip. While one clip goes over into the
 * next, a bone that swings in one and is keyed in the other is brought from the one to the other as fast as the clips are.
 *
 * It goes on in steps of one length, whatever the picture rate; who is slowed down takes fewer of them. All that is carried from step to step is
 * in swing_state: one piece of memory without pointers, which can be copied, and gone on from again. Nothing else is kept, so several cores may each have a
 * dancer of their own. */
#pragma once
#include "pose.h"

#define SWING_STEP 0.008                     /* s; as in the earlier viewer: at a step four times as long, nearly the game's own, what is held stiffly begins to shake */

struct in_clip { const struct clip *clip; float share; };    /* each covers so much of those before it. NULL: something in which nothing swings */

struct swing_node {
    struct vector at, speed;                 /* on the stage */
    struct vector posed;                     /* where the clips have it */
    struct turn hung;                        /* how the bone is turned that a whole line hangs on; only of the line's first node */
    struct turn before, now;                 /* how its bone is turned, as seen from its parent: a step ago and now */
    float was_loose, loose;                  /* how much of the clips leaves its bone to swing: a step ago and now */

    /* Only while a step is worked out: */
    int32_t first, along;                    /* the first node of its line; the node that its bone lies along, or -1 */
    bool is_free;                            /* it swings; or else it is where the clips have it */
    float lightness;                         /* 1 / mass; 0 if it is not free */
    struct vector began, direction;          /* where it was as the step began, after what it goes along with; and the way to it from the one before, in the clips */
    float length;                            /* m, of that way */
};
struct swing_state {
    int64_t step;                            /* the last one */
    struct vector felt_at;                   /* where the bone was whose movement is felt, and how it was turned */
    struct turn felt_turn;
};                                           /* the nodes of all cloths follow, one after the other */
static inline struct swing_node *swing_nodes(const struct swing_state *state) { return (struct swing_node *)(state + 1); }
size_t swing_state_size(const struct character *her);    /* bytes */

/* In all of these, pose is hers as the clips have it; for the first two it is placed on the stage at spot already, and all leave it placed there. */

/* From here on all that swings hangs still, where the clips have it. step: its number; what sways by itself goes by that. */
void swing_begin(const struct character *her, struct spot spot, const struct pose *pose, int64_t step, struct swing_state *state);
/* A step on: she is now in this pose of these clips. What swings is then in the pose too. */
void swing_step(const struct character *her, const struct in_clip *in, int count, struct spot spot, struct pose *pose, struct swing_state *state);
/* Puts what swings into the pose, as it hangs between the step before (0) and the last one (1). */
void swing_show(const struct character *her, const struct swing_state *state, float share, struct spot spot, struct pose *pose);
float swing_loose(const struct swing_state *state, const struct cloth *cloth, int32_t node);    /* how much of the clips leaves the bone of this node to swing, from 0 to 1 */
