/* follow.c: works out how what hangs on a dancer goes along with her: it lags behind, swings on and hangs down as she leans, step by step, and is kept out of her.
 * In:     what hangs on her, and where all her bones are in each frame
 * Out:    how each piece is turned in each frame, as what it hangs on sees it
 * Test:   tests/3_swing/test_hang.c */
#include "follow.h"
#include "memory.h"
#include "spots.h"
#include "tight.h"
#include <stdlib.h>
#include <string.h>

enum { STEPS = 4, TIMES = 8 };                       /* so many steps to a frame, and so often in each it is pushed out and set straight again */
static const double NEAR_NOTHING = 1e-6;             /* m; an end so near to where it begins shows no way */
static const struct vec DOWNWARDS = { 0, -1, 0 };

struct moment { struct vec *at; struct quat *round; struct line *lines; };    /* all her bones, and what hangs is laid on them as it is worked out */

/* What is long goes to how all of it hangs, and not on in the line of the piece above: or it would fly up in a turn and stay there, and a skirt would stand out like a board. A short strand does go on. */
static struct quat drawn(struct hanging *h, struct piece *p, const struct quat *round)
{
    p->held = unit_quat(both(p->above >= 0 ? h->pieces[p->above].held : round[p->parent], p->rest));
    return p->how->lies == LIES_STRAND ? unit_quat(both(round[p->parent], p->rest)) : p->held;
}

static void lay(const struct piece *p, struct vec begins, struct moment *m) { m->at[p->bone] = begins; m->round[p->bone] = p->round; }

/* Turns each piece to where its end was moved to, but not further than it may, and has it end as far away as it is long. */
static void straighten(struct hanging *h, struct moment *m)
{
    for (int i = 0; i < h->count; i++) {
        struct piece *p = &h->pieces[i];
        struct vec begins = piece_begins(p, m->at, m->round), now = minus(p->at, begins);
        struct quat rest = drawn(h, p, m->round);
        if (p->with >= 0) {                          /* it lies on that one, and goes as far from how it is drawn to be */
            const struct piece *with = &h->pieces[p->with];
            p->round = unit_quat(both(both(with->round, back(with->held)), rest));
            p->at = plus(begins, turn_vec(p->round, p->tip));
            lay(p, begins, m);
            continue;
        }
        struct vec wanted = turn_vec(rest, p->tip);
        if (long_is(now) < NEAR_NOTHING) now = wanted;
        double off = acos(limit(inner(unit_vec(wanted), unit_vec(now)), -1, 1));
        struct quat by = off > p->furthest ? turn_of(times(unit_vec(across(wanted, now)), p->furthest)) : shortest(wanted, now);
        p->round = unit_quat(both(by, rest));
        p->at = plus(begins, turn_vec(p->round, p->tip));
        lay(p, begins, m);
    }
}

static struct vec goal_of(struct hanging *h, struct piece *p, struct vec begins, const struct quat *round) { return plus(begins, turn_vec(drawn(h, p, round), p->tip)); }

static void begin_still(struct hanging *h, struct moment *m)
{
    for (int i = 0; i < h->count; i++) {
        struct piece *p = &h->pieces[i];
        struct vec begins = piece_begins(p, m->at, m->round);
        p->round = drawn(h, p, m->round);
        p->at = p->goal = plus(begins, turn_vec(p->round, p->tip));
        p->speed = (struct vec){ 0 };
        lay(p, begins, m);
    }
    straighten(h, m);
}

/* Where the dance has it in two frames, the second of which m is in; and as fast as from the one to the other. */
static void begin_swinging(struct hanging *h, const struct vec *at_before, const struct quat *round_before, struct moment *m, double rate)
{
    for (int i = 0; i < h->count; i++) {
        struct piece *p = &h->pieces[i];
        p->round = m->round[p->bone];
        p->at = plus(m->at[p->bone], turn_vec(p->round, p->tip));
        p->goal = goal_of(h, p, piece_begins(p, m->at, m->round), m->round);
        p->speed = times(minus(p->at, plus(at_before[p->bone], turn_vec(round_before[p->bone], p->tip))), rate);
    }
}

/* One piece goes on for a step: drawn back to its goal, calmed over against how that goes, held by the air, and down as she leans. */
static void swing(struct hanging *h, struct piece *p, struct moment *m, double step)
{
    const struct hangs_text *how = p->how;
    const struct piece *root = &h->pieces[p->root];
    struct vec begins = piece_begins(p, m->at, m->round), goal = goal_of(h, p, begins, m->round), goes = times(minus(goal, p->goal), 1 / step);
    struct quat rest = p->how->lies == LIES_STRAND ? unit_quat(both(m->round[p->parent], p->rest)) : p->held;
    struct vec down_as_she_stood = turn_vec(both(m->round[root->parent], back(root->leans)), DOWNWARDS);
    double calmed = 2 * how->calmed * how->back;
    struct vec push = plus(plus(times(minus(goal, p->at), how->back * how->back), times(goes, calmed)), times(minus(DOWNWARDS, down_as_she_stood), how->down));
    p->speed = times(plus_times(p->speed, push, step), 1 / (1 + step * (calmed + how->air) + step * step * how->back * how->back));
    p->at = plus_times(p->at, p->speed, step);
    p->goal = goal;
    struct vec now = minus(p->at, begins);
    p->round = unit_quat(both(shortest(minus(goal, begins), now), rest));
    p->at = plus_times(begins, unit_vec(now), p->length);
    lay(p, begins, m);
}

static struct quat mixed(struct quat a, struct quat b, double share)
{
    b = near_to(b, a);
    double left = 1 - share;
    return unit_quat((struct quat){ a.x * left + b.x * share, a.y * left + b.y * share, a.z * left + b.z * share, a.w * left + b.w * share });
}
static void take_moment(const struct stage *s, int f, double share, struct moment *m)    /* between a frame and the next */
{
    const struct vec *at = stage_at(s, f), *at_next = share > 0 ? stage_at(s, f + 1) : at;
    const struct quat *round = stage_round(s, f), *round_next = share > 0 ? stage_round(s, f + 1) : round;
    for (int i = 0; i < s->bones; i++) { m->at[i] = plus_times(at[i], minus(at_next[i], at[i]), share); m->round[i] = mixed(round[i], round_next[i], share); }
}

static void note(const struct hanging *h, const struct quat *round, struct quat *turns)
{
    for (int i = 0; i < h->count; i++) {
        const struct piece *p = &h->pieces[i];
        turns[i] = unit_quat(both(back(p->above >= 0 ? h->pieces[p->above].round : round[p->parent]), p->round));
    }
}

void follow(struct hanging *h, const struct stage *s, const struct led *led, bool still, double rate, struct quat *turns)
{
    struct moment m = { room_for(s->bones, sizeof *m.at), room_for(s->bones, sizeof *m.round), room_for(h->body_count, sizeof *m.lines) };
    struct vec *was = room_for(h->count, sizeof *was);
    double step = 1 / (rate * STEPS);
    int first = still ? 0 : 1;
    take_moment(s, 0, 0, &m);
    led_take(led, h, first, 0);
    if (still) begin_still(h, &m);
    else {
        for (int i = 0; i < h->count; i++) h->pieces[i].round = m.round[h->pieces[i].bone];
        note(h, m.round, turns);
        take_moment(s, 1, 0, &m);
        begin_swinging(h, stage_at(s, 0), stage_round(s, 0), &m, rate);
    }
    for (int f = first; ; f++) {
        note(h, stage_round(s, f), turns + (size_t)f * h->count);
        if (f == s->count - 1) break;
        for (int k = 1; k <= STEPS; k++) {
            take_moment(s, f, (double)k / STEPS, &m);
            led_take(led, h, f, (double)k / STEPS);
            for (int i = 0; i < h->count; i++) was[i] = h->pieces[i].at;
            for (int i = 0; i < h->count; i++) if (h->pieces[i].with < 0) swing(h, &h->pieces[i], &m, step);
            for (int time = 0; time < TIMES; time++) {
                spots_bodies(h, m.at, m.round, m.lines);
                spots_push(h, m.lines, m.at, m.round);
                tight_tie(h);
                straighten(h, &m);
            }
            for (int i = 0; i < h->count; i++) h->pieces[i].speed = times(minus(h->pieces[i].at, was[i]), 1 / step);
        }
    }
    free(m.at);
    free(m.round);
    free(m.lines);
    free(was);
}

void follow_even(const struct hanging *h, const struct quat *turns, int count, struct quat *evened)
{
    static const double SLIPS[LIES_WORDS] = { [LIES_STRAND] = 1.5, [LIES_RING] = 1.5, [LIES_TIGHT] = 1.5, [LIES_LONG] = 3 };    /* frames; what is long, her arms brush against */
    static const double AS_FAR = 2.7;                /* times that; what is further away hardly counts */
    for (int i = 0; i < h->count; i++) {
        double wide = SLIPS[h->pieces[i].how->lies];
        int most = (int)(AS_FAR * wide);
        for (int f = 0; f < count; f++) {
            struct quat of = turns[(size_t)f * h->count + i], sum = { 0 };
            for (int k = -most; k <= most; k++) {
                struct quat q = near_to(turns[(size_t)min(max(f + k, 0), count - 1) * h->count + i], of);
                double counts = exp(-k * k / (2 * wide * wide));
                sum = (struct quat){ sum.x + q.x * counts, sum.y + q.y * counts, sum.z + q.z * counts, sum.w + q.w * counts };
            }
            evened[(size_t)f * h->count + i] = unit_quat(sum);
        }
    }
}
