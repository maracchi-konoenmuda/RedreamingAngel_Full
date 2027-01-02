/* otherwise.c: what a wish changes of a dancer: only the bones that go otherwise than before have rows of their own here; all others go on as in the block that holds her whole dance.
 * In:     how she goes, and the bones that a kind of change turns or moves
 * Out:    how she goes with them: poses, and where her bones are in the room in all frames
 * Test:   tests/2_change/test_otherwise.c */
#include "otherwise.h"
#include "memory.h"
#include <malloc.h>
#include <stdlib.h>

void other_begin(struct otherwise *o, const struct danced *was)
{
    *o = (struct otherwise){ was, room_for(was->s->count, sizeof *o->rows), 0, room_for(was->s->count, sizeof *o->bones), *was };
}

static bool has_own_room(const struct otherwise *o) { return o->goes.is != o->was->is; }
void other_only(struct otherwise *some, const struct otherwise *of, const bool *asked)
{
    other_begin(some, of->was);
    for (int k = 0; k < of->count; k++) if (asked[of->bones[k]]) { some->rows[of->bones[k]] = of->rows[of->bones[k]]; some->bones[some->count++] = of->bones[k]; }
}
void other_only_end(struct otherwise *some)
{
    some->count = 0;                                 /* the rows are not its own */
    other_end(some);
}
void other_end(struct otherwise *o)
{
    for (int k = 0; k < o->count; k++) free(o->rows[o->bones[k]]);
    if (has_own_room(o)) { _aligned_free(o->goes.is); _aligned_free(o->goes.round); }
    free(o->rows);
    free(o->bones);
    *o = (struct otherwise){ 0 };
}

struct on_parent *other_rows(struct otherwise *o, int bone)
{
    if (o->rows[bone]) return o->rows[bone];
    struct on_parent *rows = malloc(o->was->frames * sizeof *rows);
    if (!rows) stop_for_memory();
    for (int f = 0; f < o->was->frames; f++) rows[f] = danced_at(o->was, f)[bone];
    o->bones[o->count++] = bone;
    return o->rows[bone] = rows;
}

void other_store(const struct posed *p, int bone, struct otherwise *o, int f)
{
    struct on_parent *to = &other_rows(o, bone)[f];
    if (o->was->placed[bone]) to->place = p->place[bone];
    if (o->was->turned[bone]) to->turn = p->turn[bone];
}

static void put_rows(struct posed *p, const struct otherwise *o, int f)
{
    for (int k = 0; k < o->count; k++) { const struct on_parent *h = &o->rows[o->bones[k]][f]; p->place[o->bones[k]] = h->place; p->turn[o->bones[k]] = h->turn; }
}
void other_pose(struct posed *p, const struct otherwise *o, int f)
{
    posed_of(p, o->was, f);
    if (!o->count) return;
    put_rows(p, o, f);
    posed_follow(p);
}
void other_pose_followed(struct posed *p, const struct otherwise *o, int f)
{
    posed_of(p, &o->goes, f);
    put_rows(p, o, f);
}

void other_follow(struct otherwise *o, int first, int frames)
{
    const struct skeleton *s = o->was->s;
    bool any = has_own_room(o);
    for (int k = 0; k < o->count; k++) any |= s->nth[o->bones[k]] >= 0;
    if (!any) return;                                /* fingers and small bones carry none of those that are asked for: all are where they were */
    if (!has_own_room(o)) {
        const size_t all = (size_t)o->was->frames * s->needed_count;
        o->goes.is = _aligned_malloc(all * sizeof *o->goes.is, _Alignof(union bone_matrix));
        o->goes.round = _aligned_malloc(all * sizeof *o->goes.round, _Alignof(union bone_matrix));
        if (!o->goes.is || !o->goes.round) stop_for_memory();
    }
    for (int f = first; f < first + frames; f++) {
        union bone_matrix *is = o->goes.is + (size_t)f * s->needed_count;
        struct quat *round = o->goes.round + (size_t)f * s->needed_count;
        for (int k = 0; k < s->needed_count; k++) block_bone(other_at(o, f, s->needed[k]), s->on[k], true, is, round, &is[k], &round[k]);
    }
}
