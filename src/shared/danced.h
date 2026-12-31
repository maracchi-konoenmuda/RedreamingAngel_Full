/* danced.h: how somebody dances in some frames: how each of her bones hangs on its parent, one frame after another in one piece of memory; and where her bones are in the room.
 * In:     a skeleton, and what moves it
 * Out:    the bones of any frame at once, all of them beside each other; poses
 * Test:   tests/shared/test_danced.c
 *
 * A bone has one row for a frame, struct on_parent, as the graphics card gets it in a block (block.h). Whoever changes rows has them followed: danced_follow. Until then is and round tell of how they were. */
#pragma once
#include "bend.h"
#include "block_frame.h"

struct danced {
    const struct skeleton *s;
    int frames;
    struct on_parent *hung;                  /* of each frame all bones of the skeleton */
    union bone_matrix *is;                   /* of each frame the needed bones, in the room; NULL as long as nobody asked for it */
    struct quat *round;                      /* the same, how they are turned there */
    bool *placed, *turned;                   /* of each bone, whether the dance gives it a place, and a turn; what it does not give is as she was built, in all frames */
};

void danced_begin(struct danced *d, const struct skeleton *s, int frames);    /* as she was built; nothing is given yet */
void danced_begin_like(struct danced *d, const struct danced *other, int frames);    /* the same, but with the bones marked that the other dance gives a place or a turn; its rows are to be put in */
void danced_copy(struct danced *to, const struct danced *from, int first, int frames);    /* some of its frames; without where they are in the room */
void danced_free(struct danced *d);
struct danced danced_part(const struct danced *d, int first, int frames);    /* the same memory, for some of its frames: it is not to be freed */

void danced_follow(struct danced *d, int first, int frames);                 /* works out where the needed bones are in these frames, on this core alone */

static inline struct on_parent *danced_at(const struct danced *d, int frame) { return d->hung + (size_t)frame * d->s->count; }
static inline struct vec danced_is_at(const struct danced *d, int frame, int bone) { return bone_is_at(&d->is[(size_t)frame * d->s->needed_count + d->s->nth[bone]]); }    /* bone: a needed one */
static inline struct quat danced_round(const struct danced *d, int frame, int bone) { return d->round[(size_t)frame * d->s->needed_count + d->s->nth[bone]]; }

void danced_store(const struct posed *p, int bone, struct danced *d, int frame);    /* the bone as it now is in the pose, as far as the dance moves it */

void posed_of(struct posed *p, const struct danced *d, int frame);      /* as it was followed; p: begun with the same bones */
void posed_anew(struct posed *p, const struct danced *d, int frame);    /* worked out here, from the rows as they are now */
