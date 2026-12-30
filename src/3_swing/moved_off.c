/* moved_off.c: evened out, hair gets a little too near to her again: moves off what is still in her once more, coming and going over a few frames.
 * In:     the hair, what it lies on or the round bodies that it is kept out of, and how each piece is turned in each frame
 * Out:    the turns, so that all points of the locks are off her
 * Test:   tests/3_swing/test_hair.c
 *         Off round bodies: tests/3_swing/test_kept_off.c
 *
 * The frames wait for one another only from round to round. So the graphics card pushes all of them at once (by_card.h), or, if there is none, each core pushes one after another. */
#include "moved_off.h"
#include "by_card.h"
#include "memory.h"
#include "spots.h"
#include <stdlib.h>
#include <string.h>

static const double OFF_AT_LAST = 0.008;             /* m */
static const double NEARER_AT_LAST = 0.003;          /* m; so much nearer to a round body than while it swings, or all that lies on one would be moved in each frame */
static const double LESS = 0.9;                      /* of the least push so far in that frame: a push that is no smaller than this did not help, and does not count */
static const double NO_PUSH = 1e-9;                  /* m; less is only what straightening rounds */
static const double AHEAD = 0.08;                    /* m; so far may what was pushed in all run ahead of what is moved: hair on a cape that is thrown up in a tenth of a second needs as much, and more throws a lock to and fro */
static const double OF_LENGTH = 0.5;                 /* off round bodies a piece is moved by no more than so much of its length against the one above: further, a short lock between hand and head would flip over */
static const double MUCH = 0.05;                     /* rad; a piece that was turned so far by being moved off is evened out once more in full */
enum { WIDE = 6 };                                   /* frames on either side over which what is moved comes and goes */
enum { TRIES = 32, PUSHES = 4 };                     /* so often all is looked at once more, and so often it is pushed in each */

/* What is worked out: of each frame all pieces, one frame after another. */
struct work {
    const struct hanging *hair;
    const struct on_her *o;                          /* NULL: it is kept out of round bodies, and only what a line "kept-off" names is moved */
    const struct stage *stage;
    const struct sways *sways;
    int first, count, pieces;                        /* first: of the frames of the stage */
    const struct quat *turns;                        /* how they were turned */
    struct vec *raw, *moved;                         /* m, seen from her head: how far each end was pushed in this frame so far, in all, and how far it is moved, with what the frames beside it have */
    double *least;                                   /* m; the least push that counted so far of each end in each frame */
    struct quat *found;                              /* how they are turned now */
    bool *off;                                       /* of each frame: nothing of it was too near the last time */
};
static size_t in_frame(const struct work *w, int f) { return (size_t)f * w->pieces; }

/* ---- One frame ---- */

static void begin_hung(struct hung *h, const struct work *w)
{
    const struct hanging *hair = w->hair;
    *h = (struct hung){ .hair = *hair, .m = { room_for(w->stage->bones, sizeof *h->m.at), room_for(w->stage->bones, sizeof *h->m.round) } };
    h->hair.pieces = room_for(hair->count, sizeof *hair->pieces);
    memcpy(h->hair.pieces, hair->pieces, hair->count * sizeof *hair->pieces);
}
static void end_hung(struct hung *h)
{
    free(h->hair.pieces);
    free(h->m.at);
    free(h->m.round);
}

static void begin_anew(const struct work *w)
{
    size_t all = in_frame(w, w->count);
    memset(w->raw, 0, all * sizeof *w->raw);
    memset(w->moved, 0, all * sizeof *w->moved);
    for (size_t i = 0; i < all; i++) w->least[i] = INFINITY;
}

/* So that what was pushed in all does not grow without end (note_pushed). */
static void hold_back(const struct work *w, int f)
{
    for (size_t i = in_frame(w, f); i < in_frame(w, f + 1); i++) {
        struct vec ahead = minus(w->raw[i], w->moved[i]);
        double far = long_is(ahead);
        if (far > AHEAD) w->raw[i] = plus_times(w->moved[i], ahead, AHEAD / far);
    }
}

/* What is moved in a frame is what the frames round it were pushed, and the nearer the more. If that is as it was, a frame that was off is so still. */
static void come_and_go(const struct work *w, int f, struct vec *sums, bool first_time)
{
    struct vec *was = w->moved + in_frame(w, f);
    memset(sums, 0, w->pieces * sizeof *sums);
    for (int k = -WIDE; k <= WIDE; k++) {
        const struct vec *from = w->raw + in_frame(w, min(max(f + k, 0), w->count - 1));
        for (int i = 0; i < w->pieces; i++) sums[i] = plus_times(sums[i], from[i], (1 + cos(k * HALF_ROUND / (WIDE + 1))) / (2 * WIDE + 2));
    }
    w->off[f] = !first_time && w->off[f] && !memcmp(was, sums, w->pieces * sizeof *sums);
    memcpy(was, sums, w->pieces * sizeof *sums);
}

/* From which bone what is moved of a piece is seen: from her head, where hair hangs on it. */
static int seen_from(const struct work *w, const struct hanging *h, int i) { return h->pieces[w->o ? 0 : h->pieces[i].root].parent; }

/* How far the end of a piece is moved in a frame. */
static struct vec moved_by(const struct work *w, const struct hanging *h, const struct vec *moved, int i, struct vec *held)    /* held: of each piece before it, the same */
{
    const struct piece *p = &h->pieces[i];
    if (w->o) return moved[i];
    struct vec above = p->above >= 0 ? held[p->above] : (struct vec){ 0 }, by = minus(moved[i], above);
    double far = long_is(by), most = OF_LENGTH * p->length;
    return held[i] = far > most ? plus_times(above, by, most / far) : moved[i];
}

/* Has the hair hang in a frame as it was turned there, with its ends moved by so much more. ends: where they are then. */
static void hang(const struct work *w, int f, struct hung *is, struct vec *ends)    /* ends: room to work in too */
{
    struct hanging *h = &is->hair;
    const struct stage *s = w->stage;
    const struct quat *turns = w->turns + in_frame(w, f);
    const struct vec *moved = w->moved + in_frame(w, f);
    is->frame = w->first + f;
    sways_take(w->sways, h, is->frame, 0);           /* it is set straight by how it is drawn to hang in this frame */
    memcpy(is->m.at, stage_at(s, is->frame), s->bones * sizeof *is->m.at);
    memcpy(is->m.round, stage_round(s, is->frame), s->bones * sizeof *is->m.round);
    for (int i = 0; i < h->count; i++) {
        struct piece *p = &h->pieces[i];
        struct vec begins = piece_begins(p, is->m.at, is->m.round);
        p->round = unit_quat(both(is->m.round[p->parent], turns[i]));
        p->at = plus(plus(begins, turn_vec(p->round, p->tip)), turn_vec(is->m.round[seen_from(w, h, i)], moved_by(w, h, moved, i, ends)));
        is->m.at[p->bone] = begins;
        is->m.round[p->bone] = p->round;
    }
    follow_straighten(h, &is->m);
    for (int i = 0; i < h->count; i++) { w->found[in_frame(w, f) + i] = unit_quat(both(back(is->m.round[h->pieces[i].parent]), h->pieces[i].round)); ends[i] = h->pieces[i].at; }
}
/* Between her arm and her hip a lock is pushed one way in one frame, and the other way in the next. Evened out it hardly moves, and is pushed as far again in each round. If all of that counted,
 * the sum would grow without end, and the little that is left over where such a stretch ends would throw the lock to and fro. Where pushing helps, each push is smaller than the one before. */
static void note_pushed(const struct work *w, int f, const struct hung *is, const struct vec *ends)    /* ends: where they were before */
{
    const struct hanging *h = &is->hair;
    struct vec *raw = w->raw + in_frame(w, f);
    double *least = w->least + in_frame(w, f);
    for (int i = 0; i < h->count; i++) {
        struct vec push = turn_vec(back(is->m.round[seen_from(w, h, i)]), minus(h->pieces[i].at, ends[i]));
        double much = w->o || h->pieces[i].kept ? long_is(push) : 0;
        if (much < NO_PUSH || much > LESS * least[i]) continue;
        raw[i] = plus(raw[i], push);
        least[i] = much;
    }
}

/* ---- All frames, on all cores ---- */

static bool push_off(const struct work *w, struct keeper *keeps, struct line *lines, struct hung *is)
{
    if (keeps) {
        keeper_meet(keeps, is->frame, is->frame, 0, is->m.at, is->m.round);
        return keeper_push(keeps, &is->hair);
    }
    spots_bodies(w->hair, is->m.at, is->m.round, lines);
    return spots_push_kept(&is->hair, lines, is->m.at, is->m.round, NEARER_AT_LAST);
}

static void work_on_cores(const struct work *w)
{
    int f, count = w->count;
    size_t hint_count = w->o ? (size_t)w->o->count * w->o->surface_count : 0;
    int *hints = room_for(count * hint_count + 1, sizeof *hints);    /* of each frame, so that they do not hang by which core had it */
    memset(hints, -1, count * hint_count * sizeof *hints);
#pragma omp parallel
    {
        struct hung is;
        struct vec *ends = room_for(w->pieces, sizeof *ends), *sums = room_for(w->pieces, sizeof *sums);
        struct keeper *keeps = w->o ? keeper_begin(w->o, true, 1, OFF_AT_LAST) : NULL;
        struct line *lines = room_for(w->hair->body_count + 1, sizeof *lines);
        begin_hung(&is, w);
        for (int time = 0; time <= TRIES; time++) {
#pragma omp for schedule(static)
            for (f = 0; f < count; f++) hold_back(w, f);
#pragma omp for schedule(dynamic, 4)
            for (f = 0; f < count; f++) come_and_go(w, f, sums, !time);
#pragma omp for schedule(dynamic, 1)
            for (f = 0; f < count; f++) {
                if (w->off[f]) continue;
                bool any = false;
                hang(w, f, &is, ends);
                if (keeps) keeper_hints(keeps, hints + f * hint_count);
                for (int again = 0; again < PUSHES && time < TRIES; again++) {
                    if (!push_off(w, keeps, lines, &is)) break;
                    follow_straighten(&is.hair, &is.m);
                    any = true;
                }
                if (any) note_pushed(w, f, &is, ends);
                w->off[f] = !any;
            }
        }
        if (keeps) keeper_end(keeps);
        free(lines);
        end_hung(&is);
        free(ends);
        free(sums);
    }
    free(hints);
}

/* ---- And by the graphics card ---- */

static bool work_by_card(const struct work *w)
{
    struct by_card *card = by_card_begin(w->o, w->pieces, w->first, w->count, OFF_AT_LAST);
    if (!card) return false;
    int i, count = w->count;
    bool right = true;
    struct hung *all = room_for(count, sizeof *all), **those = room_for(count, sizeof *those);    /* those: which are being pushed */
    struct vec *ends = room_for(in_frame(w, count), sizeof *ends);
#pragma omp parallel for schedule(static)
    for (i = 0; i < count; i++) begin_hung(&all[i], w);
    for (int time = 0; time <= TRIES && right; time++) {
        int left = 0;
#pragma omp parallel
        {
            struct vec *sums = room_for(w->pieces, sizeof *sums);
#pragma omp for schedule(static)
            for (i = 0; i < count; i++) hold_back(w, i);
#pragma omp for schedule(static)
            for (i = 0; i < count; i++) come_and_go(w, i, sums, !time);
            free(sums);
#pragma omp for schedule(dynamic, 4)
            for (i = 0; i < count; i++) if (!w->off[i]) hang(w, i, &all[i], ends + in_frame(w, i));
        }
        for (i = 0; i < count; i++) if (!w->off[i]) { those[left++] = &all[i]; w->off[i] = true; }
        for (int again = 0; again < PUSHES && time < TRIES && left && right; again++) {
            int still = 0;
            right = by_card_push(card, those, left);
            for (i = 0; i < left; i++) if (those[i]->any) those[still++] = those[i];
            left = right ? still : 0;
#pragma omp parallel for schedule(static)
            for (i = 0; i < left; i++) { follow_straighten(&those[i]->hair, &those[i]->m); w->off[those[i]->frame - w->first] = false; }
        }
#pragma omp parallel for schedule(static)
        for (i = 0; i < count; i++) if (!w->off[i]) note_pushed(w, i, &all[i], ends + in_frame(w, i));
    }
    by_card_end(card);
    for (i = 0; i < count; i++) end_hung(&all[i]);
    free(all);
    free(those);
    free(ends);
    return right;
}

/* A short lock turns far for a small push, so all is evened out once more round where it was pushed; but only there, or it would swing less elsewhere. turns: as they were, and then as they are at last. */
static void even_where_moved(const struct work *w, struct quat *turns)
{
    int pieces = w->pieces, count = w->count;
    struct quat *evened = room_for(in_frame(w, count), sizeof *evened);
    double *pushed = room_for(count, sizeof *pushed), *near_push = room_for(count, sizeof *near_push);
    follow_even_kept(w->hair, w->found, count, evened);
    for (int i = 0; i < pieces; i++) {
        if (!w->hair->pieces[i].kept) continue;
        for (int f = 0; f < count; f++) {
            size_t at = in_frame(w, f) + i;
            pushed[f] = fmin(long_is(line_of(both(w->found[at], back(turns[at])))) / MUCH, 1);
        }
        for (int f = 0; f < count; f++) {
            near_push[f] = 0;
            for (int k = -WIDE; k <= WIDE; k++) near_push[f] = fmax(near_push[f], pushed[min(max(f + k, 0), count - 1)]);
        }
        for (int f = 0; f < count; f++) {
            double share = 0;
            for (int k = -WIDE; k <= WIDE; k++) share += near_push[min(max(f + k, 0), count - 1)] * (1 + cos(k * HALF_ROUND / (WIDE + 1))) / (2 * WIDE + 2);
            struct quat *q = &turns[in_frame(w, f) + i];
            *q = unit_quat(turn_by_share(*q, evened[in_frame(w, f) + i], share));
        }
    }
    free(evened);
    free(pushed);
    free(near_push);
}

static double work_out(const struct hanging *hair, const struct on_her *o, const struct stage *stage, const struct sways *sways, int first, int last, struct quat *turns)
{
    struct work w = { .hair = hair, .o = o, .stage = stage, .sways = sways, .first = first, .count = last - first + 1, .pieces = hair->count, .turns = turns + (size_t)first * hair->count };
    size_t all = in_frame(&w, w.count);
    double most = 0;
    w.raw = room_for(all, sizeof *w.raw);
    w.moved = room_for(all, sizeof *w.moved);
    w.least = room_for(all, sizeof *w.least);
    w.found = room_for(all, sizeof *w.found);
    w.off = room_for(w.count, sizeof *w.off);
    begin_anew(&w);
    if (!o || !work_by_card(&w)) {
        begin_anew(&w);                              /* if the card stopped on the way */
        work_on_cores(&w);
    }
    for (size_t i = 0; i < all; i++) most = fmax(most, long_is(w.moved[i]));
    for (size_t i = 0; i < all; i++) if (o) turns[(size_t)first * hair->count + i] = w.found[i];
    if (!o) even_where_moved(&w, turns + (size_t)first * hair->count);
    free(w.raw);
    free(w.moved);
    free(w.least);
    free(w.found);
    free(w.off);
    return most;
}

double moved_off(const struct hanging *hair, const struct on_her *o, const struct sways *sways, int first, int last, struct quat *turns) { return work_out(hair, o, o->stage, sways, first, last, turns); }

double kept_off_at_last(const struct hanging *hangs, const struct stage *stage, const struct sways *sways, int first, int last, struct quat *turns)
{
    for (int i = 0; i < hangs->count; i++) if (hangs->pieces[i].kept) return work_out(hangs, NULL, stage, sways, first, last, turns);
    return 0;
}
