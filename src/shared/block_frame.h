/* block_frame.h: all bones of a dancer in one frame, worked out along the bones; and how far they are from those of another dance: what a block (block.h) does in each of its frames.
 * In:     how each bone hangs on its parent
 * Out:    how each is in the room, as a matrix and as a turn; or of two dances the bone that is furthest from the other's, and the one that is turned furthest
 * Test:   tests/shared/test_block.c
 *
 * Read by C and by CUDA, and the same to the last digit from either: no frame asks for another one, so the card has a thread for each. */
#pragma once
#include "bone.h"

struct on_parent { struct vec place; struct quat turn; struct vec size; };    /* how a bone is as its parent sees it */

/* One dancer in one outfit and one dance. Frame by frame, and in each bone by bone, a parent before its children. */
struct block_part {
    int bones, frames;                       /* how many she has, and in how many frames */
    int parents, frame;                      /* where hers begin: among the parents of all parts, with -1 for a bone that hangs on none; and among the frames of all */
    long long first;                         /* and among the bones in all frames of all */
    bool as_built;                           /* no bone of hers is made larger or smaller */
};

/* One bone, once the one that it hangs on is worked out; on: which that is, or -1. Where nobody is made larger or smaller the turn carries the place, by the words of skeleton.c and so to their last bit: what steadies
 * a way step by step makes millimetres out of a sixteenth digit. A size goes on to all that hangs on the bone, and that only a matrix can carry. */
BOTH_WAYS void block_bone(const struct on_parent *h, int on, bool as_built, const union bone_matrix *is, const struct quat *round, union bone_matrix *to, struct quat *turned)
{
    if (on < 0) { bone_make(to, h->place, unit_quat(h->turn), h->size); *turned = h->turn; return; }
    const struct quat goes = unit_quat(both(round[on], h->turn));
    if (as_built) bone_make(to, plus(bone_is_at(&is[on]), turn_vec(round[on], h->place)), goes, h->size);
    else {
        union bone_matrix own;
        bone_make(&own, h->place, unit_quat(h->turn), h->size);
        bone_both(to, &is[on], &own);
    }
    *turned = goes;
}

BOTH_WAYS void block_follow(const struct block_part *p, const int *parents, const struct on_parent *hung, int f, union bone_matrix *is, struct quat *round)
{
    const long long from = p->first + (long long)f * p->bones;
    const int *on = parents + p->parents;
    for (int b = 0; b < p->bones; b++) block_bone(&hung[from + b], on[b], p->as_built, is + from, round + from, &is[from + b], &round[from + b]);
}

/* ---- Two dances ---- */

struct frame_apart {
    double off, off_sum;                     /* m; the largest distance between a bone's two places, and that of all bones */
    double askew, askew_sum;                 /* the same of the turns, as ends_apart gives it */
    int off_bone, askew_bone, bones;
    int others;                              /* how many of the numbers that were stored differ in any bit */
};
enum { NUMBERS_OF_A_BONE = sizeof(struct on_parent) / sizeof(double) };

BOTH_WAYS bool other_bits(double a, double b)
{
    union { double number; long long bits; } one, other;
    one.number = a;
    other.number = b;
    return one.bits != other.bits;
}
/* How far the ends of two turns are apart, as places on a ball of size 1 in four dimensions: twice the sine of a quarter of the angle between them. Unlike a cosine it still tells angles that are tiny. */
BOTH_WAYS double ends_apart(struct quat a, struct quat b)
{
    const double less = (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z) + (a.w - b.w) * (a.w - b.w);
    const double more = (a.x + b.x) * (a.x + b.x) + (a.y + b.y) * (a.y + b.y) + (a.z + b.z) * (a.z + b.z) + (a.w + b.w) * (a.w + b.w);
    return sqrt(fmin(less, more));           /* the same turn may be written down the other way */
}
BOTH_WAYS void block_hold(const struct block_part *one, const struct block_part *other, const struct on_parent *hung, const union bone_matrix *is, const struct quat *round, int f, struct frame_apart *to)
{
    const long long a = one->first + (long long)f * one->bones, b = other->first + (long long)f * other->bones;
    struct frame_apart most;
    most.off = most.off_sum = most.askew = most.askew_sum = 0;
    most.off_bone = most.askew_bone = most.others = 0;
    most.bones = one->bones;
    for (int k = 0; k < one->bones; k++) {
        const double metres = long_is(minus(bone_is_at(&is[a + k]), bone_is_at(&is[b + k]))), ends = ends_apart(unit_quat(round[a + k]), unit_quat(round[b + k]));
        const double *was = &hung[a + k].place.x, *now = &hung[b + k].place.x;
        for (int i = 0; i < NUMBERS_OF_A_BONE; i++) most.others += other_bits(was[i], now[i]);
        if (!(metres <= most.off)) { most.off = metres; most.off_bone = k; }    /* so what is no number is not passed over */
        if (!(ends <= most.askew)) { most.askew = ends; most.askew_bone = k; }
        most.off_sum += metres;
        most.askew_sum += ends;
    }
    *to = most;
}
