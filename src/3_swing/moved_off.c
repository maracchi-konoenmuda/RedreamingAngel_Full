/* moved_off.c: evened out, long hair gets a little too near to her again: moves off what is still in her once more, coming and going over a few frames.
 * In:     the hair, what it lies on, and how each piece is turned in each frame
 * Out:    the turns, so that all points of the locks are off her
 * Test:   tests/3_swing/test_hair.c */
#include "moved_off.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double OFF_AT_LAST = 0.008;             /* m */
enum { WIDE = 6 };                                   /* frames on either side over which what is moved comes and goes */
enum { TRIES = 32, PUSHES = 4 };                     /* so often all is looked at once more, and so often it is pushed in each */

/* What one core works with. */
struct mover { struct hanging hair; struct keeper *keeps; struct moment m; struct vec *was; };
static void mover_begin(struct mover *w, const struct hanging *hair, const struct on_her *o)
{
    *w = (struct mover){ .hair = *hair, .keeps = keeper_begin(o, true, 1, OFF_AT_LAST), .m = { room_for(o->stage->bones, sizeof *w->m.at), room_for(o->stage->bones, sizeof *w->m.round) }, .was = room_for(hair->count, sizeof *w->was) };
    w->hair.pieces = room_for(hair->count, sizeof *hair->pieces);
    memcpy(w->hair.pieces, hair->pieces, hair->count * sizeof *hair->pieces);
}
static void mover_end(struct mover *w)
{
    keeper_end(w->keeps);
    free(w->hair.pieces);
    free(w->m.at);
    free(w->m.round);
    free(w->was);
}

/* Has the hair hang in a frame as it is turned there, with its ends moved by so much more; and gives back whether some of it is still too near, and how far that goes. */
static bool move(struct mover *w, const struct stage *s, int f, const struct quat *turns, const struct vec *moved, struct vec *raw, struct quat *found, bool push)
{
    struct hanging *h = &w->hair;
    int hung = h->pieces[0].parent;                  /* her head: what is moved is seen from there */
    bool any = false;
    memcpy(w->m.at, stage_at(s, f), s->bones * sizeof *w->m.at);
    memcpy(w->m.round, stage_round(s, f), s->bones * sizeof *w->m.round);
    for (int i = 0; i < h->count; i++) {
        struct piece *p = &h->pieces[i];
        struct vec begins = piece_begins(p, w->m.at, w->m.round);
        p->round = unit_quat(both(w->m.round[p->parent], turns[i]));
        p->at = plus(plus(begins, turn_vec(p->round, p->tip)), turn_vec(w->m.round[hung], moved[i]));
        w->m.at[p->bone] = begins;
        w->m.round[p->bone] = p->round;
    }
    follow_straighten(h, &w->m);
    for (int i = 0; i < h->count; i++) { found[i] = unit_quat(both(back(w->m.round[h->pieces[i].parent]), h->pieces[i].round)); w->was[i] = h->pieces[i].at; }
    for (int again = 0; again < PUSHES && push; again++) {
        keeper_meet(w->keeps, f, f, 0, w->m.at, w->m.round);
        if (!keeper_push(w->keeps, h)) break;
        follow_straighten(h, &w->m);
        any = true;
    }
    for (int i = 0; i < h->count && any; i++) raw[i] = plus(raw[i], turn_vec(back(w->m.round[hung]), minus(h->pieces[i].at, w->was[i])));
    return any;
}

double moved_off(const struct hanging *hair, const struct on_her *o, int first, int last, struct quat *turns)
{
    int pieces = hair->count, count = last - first + 1, f;
    size_t all = (size_t)count * pieces;
    struct vec *raw = room_for(all, sizeof *raw), *moved = room_for(all, sizeof *moved);
    struct quat *found = room_for(all, sizeof *found);
    bool *off = room_for(count, sizeof *off);        /* of each frame: nothing of it was too near the last time */
    size_t hint_count = (size_t)o->count * o->surface_count;
    int *hints = room_for(count * hint_count, sizeof *hints);    /* of each frame, so that they do not hang by which core had it */
    double most = 0;
    memset(hints, -1, count * hint_count * sizeof *hints);
#pragma omp parallel
    {
        struct mover w;
        struct vec *sums = room_for(pieces, sizeof *sums);
        mover_begin(&w, hair, o);
        for (int time = 0; time <= TRIES; time++) {
#pragma omp for schedule(dynamic, 4)
            for (f = 0; f < count; f++) {
                struct vec *was = moved + (size_t)f * pieces;
                memset(sums, 0, pieces * sizeof *sums);
                for (int k = -WIDE; k <= WIDE; k++) {
                    const struct vec *from = raw + (size_t)min(max(f + k, 0), count - 1) * pieces;
                    for (int i = 0; i < pieces; i++) sums[i] = plus_times(sums[i], from[i], (1 + cos(k * HALF_ROUND / (WIDE + 1))) / (2 * WIDE + 2));
                }
                if (time && off[f]) off[f] = !memcmp(was, sums, pieces * sizeof *sums);    /* then it is as it was, and need not be looked at */
                else off[f] = false;
                memcpy(was, sums, pieces * sizeof *sums);
            }
#pragma omp for schedule(dynamic, 1)
            for (f = 0; f < count; f++) {
                size_t at = (size_t)f * pieces;
                keeper_hints(w.keeps, hints + f * hint_count);
                if (!off[f]) off[f] = !move(&w, o->stage, first + f, turns + (size_t)(first + f) * pieces, moved + at, raw + at, found + at, time < TRIES);
            }
        }
        mover_end(&w);
        free(sums);
    }
    for (size_t i = 0; i < all; i++) most = fmax(most, long_is(moved[i]));
    memcpy(turns + (size_t)first * pieces, found, all * sizeof *found);
    free(raw);
    free(moved);
    free(found);
    free(off);
    free(hints);
    return most;
}
