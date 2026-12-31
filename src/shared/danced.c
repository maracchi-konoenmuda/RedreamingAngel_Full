/* danced.c: how somebody dances in some frames: how each of her bones hangs on its parent, one frame after another in one piece of memory; and where her bones are in the room.
 * In:     a skeleton, and what moves it
 * Out:    the bones of any frame at once, all of them beside each other; poses
 * Test:   tests/shared/test_danced.c */
#include "danced.h"
#include "memory.h"
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

/* Not made 0, as all of it is written at once. A bone begins where a register may be read. */
static void *rows_for(size_t count, size_t size)
{
    void *got = _aligned_malloc((count ? count : 1) * size, _Alignof(union bone_matrix));
    if (!got) stop_for_memory();
    return got;
}
static struct danced empty(const struct skeleton *s, int frames)
{
    return (struct danced){ s, frames, rows_for((size_t)frames * s->count, sizeof(struct on_parent)), NULL, NULL, room_for(s->count, sizeof(bool)), room_for(s->count, sizeof(bool)) };
}

void danced_begin(struct danced *d, const struct skeleton *s, int frames)
{
    *d = empty(s, frames);
    for (int i = 0; frames && i < s->count; i++) d->hung[i] = (struct on_parent){ s->place[i], s->turn[i], { 1, 1, 1 } };
    for (int f = 1; f < frames; f++) memcpy(danced_at(d, f), d->hung, s->count * sizeof *d->hung);
}

static void mark_like(struct danced *d, const struct danced *other)
{
    memcpy(d->placed, other->placed, other->s->count * sizeof *d->placed);
    memcpy(d->turned, other->turned, other->s->count * sizeof *d->turned);
}
void danced_begin_like(struct danced *d, const struct danced *other, int frames)
{
    danced_begin(d, other->s, frames);
    mark_like(d, other);
}
void danced_copy(struct danced *to, const struct danced *from, int first, int frames)
{
    *to = empty(from->s, frames);
    mark_like(to, from);
    memcpy(to->hung, danced_at(from, first), (size_t)frames * from->s->count * sizeof *to->hung);
}

void danced_free(struct danced *d)
{
    _aligned_free(d->hung);
    _aligned_free(d->is);
    _aligned_free(d->round);
    free(d->placed);
    free(d->turned);
    *d = (struct danced){ 0 };
}

struct danced danced_part(const struct danced *d, int first, int frames)
{
    struct danced part = *d;
    const size_t needed = (size_t)first * d->s->needed_count;
    part.frames = frames;
    part.hung = danced_at(d, first);
    if (d->is) { part.is = d->is + needed; part.round = d->round + needed; }
    return part;
}

void danced_follow(struct danced *d, int first, int frames)
{
    const struct skeleton *s = d->s;
    if (!d->is) { d->is = rows_for((size_t)d->frames * s->needed_count, sizeof *d->is); d->round = rows_for((size_t)d->frames * s->needed_count, sizeof *d->round); }
    for (int f = first; f < first + frames; f++) {
        const struct on_parent *hung = danced_at(d, f);
        union bone_matrix *is = d->is + (size_t)f * s->needed_count;
        struct quat *round = d->round + (size_t)f * s->needed_count;
        for (int k = 0; k < s->needed_count; k++) block_bone(&hung[s->needed[k]], s->on[k], true, is, round, &is[k], &round[k]);
    }
}

void danced_store(const struct posed *p, int bone, struct danced *d, int f)
{
    struct on_parent *to = &danced_at(d, f)[bone];
    if (d->placed[bone]) to->place = p->place[bone];
    if (d->turned[bone]) to->turn = p->turn[bone];
}

static void take_rows(struct posed *p, const struct on_parent *hung) { for (int i = 0; i < p->s->count; i++) { p->place[i] = hung[i].place; p->turn[i] = hung[i].turn; } }

void posed_of(struct posed *p, const struct danced *d, int f)
{
    const struct skeleton *s = d->s;
    const size_t from = (size_t)f * s->needed_count;
    take_rows(p, danced_at(d, f));
    for (int k = 0; k < s->needed_count; k++) { p->at[s->needed[k]] = bone_is_at(&d->is[from + k]); p->round[s->needed[k]] = d->round[from + k]; }
}

void posed_anew(struct posed *p, const struct danced *d, int f)
{
    take_rows(p, danced_at(d, f));
    posed_follow(p);
}
