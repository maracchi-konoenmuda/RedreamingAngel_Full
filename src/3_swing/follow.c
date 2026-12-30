/* follow.c: works out how what hangs on a dancer goes along with her: it lags behind, swings on and hangs down as she leans, step by step, and is kept out of her.
 * In:     what hangs on her, and where all her bones are in each frame
 * Out:    how each piece is turned in each frame, as what it hangs on sees it
 * Test:   tests/3_swing/test_hang.c */
#include "follow.h"
#include "memory.h"
#include "spots.h"
#include "tight.h"
#include "together.h"
#include <omp.h>
#include <stdlib.h>
#include <string.h>

enum { STEPS = 4, STEPS_ON_HER = 6, TIMES = 8 };     /* so many steps to a frame, and so often in each it is pushed out and set straight again */
enum { LOOKED_AGAIN = 4 };                           /* of those times, for hair, only each so-manieth looks anew where it is too near to her */
enum { SHARED_BY = 4 };                              /* hair goes by so small steps that more than each so-manieth core would only wait; and the other outfit wants some too */
static const double SHARES_SPEED = 8;                /* 1/s; so fast a lock takes on the speed of those beside it, or each would swing to its own rhythm */
static const double SHARES_LESS = 0.5;                /* times that, if a line "goes-together" has each lock share with those beside it: all of it alike swings as one stiff bag, and without any of it the tips curl up */
static const double PUSHED_BY = 2.5;                 /* m/s; faster nothing that a line "kept-off" names is pushed: hair gives way to a quick hand softly, and lets it through sooner than it flips over */
static const double NO_PUSH = 1e-6;                  /* m/s */
static const double NEAR_NOTHING = 1e-6;             /* m; an end so near to where it begins shows no way */
static const struct vec DOWNWARDS = { 0, -1, 0 };

/* What is long goes to how all of it hangs, and not on in the line of the piece above: or it would fly up in a turn and stay there, and a skirt would stand out like a board. A short strand does go on. */
static struct quat drawn(struct hanging *h, struct piece *p, const struct quat *round)
{
    p->held = unit_quat(both(p->above >= 0 ? h->pieces[p->above].held : round[p->parent], p->rest));
    return p->how->lies == LIES_STRAND ? unit_quat(both(round[p->parent], p->rest)) : p->held;
}

/* From where a piece is turned to where its end is, the shortest way. One that lies on her goes on from the one above, as it may turn far; else it is from how it is drawn to be. */
static struct quat turns_from(const struct piece *p, struct quat rest, const struct quat *round) { return p->how->lies == LIES_ON_HER ? unit_quat(both(round[p->parent], p->rest)) : rest; }

static void lay(const struct piece *p, struct vec begins, struct moment *m) { m->at[p->bone] = begins; m->round[p->bone] = p->round; }

static void straighten(struct hanging *h, struct piece *p, struct moment *m)
{
    struct vec begins = piece_begins(p, m->at, m->round), now = minus(p->at, begins);
    struct quat rest = drawn(h, p, m->round);
    if (p->with >= 0) {                          /* it lies on that one, and goes as far from how it is drawn to be */
        const struct piece *with = &h->pieces[p->with];
        p->round = unit_quat(both(both(with->round, back(with->held)), rest));
        p->at = plus(begins, turn_vec(p->round, p->tip));
        lay(p, begins, m);
        return;
    }
    if (long_is(now) < NEAR_NOTHING) now = turn_vec(rest, p->tip);
    rest = turns_from(p, rest, m->round);
    struct vec wanted = turn_vec(rest, p->tip);
    double off = acos(limit(inner(unit_vec(wanted), unit_vec(now)), -1, 1));
    struct quat by = off > p->furthest ? turn_of(times(unit_vec(across(wanted, now)), p->furthest)) : shortest(wanted, now);
    p->round = unit_quat(both(by, rest));
    p->at = plus(begins, turn_vec(p->round, p->tip));
    lay(p, begins, m);
}

void follow_straighten(struct hanging *h, struct moment *m) { for (int i = 0; i < h->count; i++) straighten(h, &h->pieces[i], m); }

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
    follow_straighten(h, m);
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
    double calmed = 2 * how->calmed * p->back;
    struct vec push = plus(plus(times(minus(goal, p->at), p->back * p->back), times(goes, calmed)), times(minus(DOWNWARDS, down_as_she_stood), how->down));
    push.y -= p->sinks * fmax(unit_vec(minus(p->at, begins)).y - unit_vec(minus(goal, begins)).y, 0);
    p->speed = times(plus_times(p->speed, push, step), 1 / (1 + step * (calmed + how->air) + step * step * p->back * p->back));
    p->at = plus_times(p->at, p->speed, step);
    p->goal = goal;
    struct vec now = minus(p->at, begins);
    rest = turns_from(p, rest, m->round);
    p->round = unit_quat(both(shortest(turn_vec(rest, p->tip), now), rest));
    p->at = plus_times(begins, unit_vec(now), p->length);
    lay(p, begins, m);
}

/* A speed after something came in the way and pushed so fast: what goes against the push is stopped, and no more is taken on. So an arm lifts what hangs, and does not throw it. */
static struct vec checked(struct vec speed, struct vec pushed)
{
    double far = long_is(pushed);
    if (far < NO_PUSH) return speed;
    struct vec way = times(pushed, 1 / far);
    return plus_times(speed, way, fmax(fmin(far, -inner(speed, way)), 0));
}
static bool on_kept(const struct hanging *h, int i)
{
    while (i >= 0 && !h->pieces[i].kept) i = h->pieces[i].above;
    return i >= 0;
}
/* What a line "kept-off" names is pushed no further in a step than that. All else stays bit by bit, but for what hangs on it. */
static void push_softly(struct hanging *h, const struct vec *freely, double step, struct moment *m)
{
    bool any = false;
    for (int i = 0; i < h->count; i++) {
        struct piece *p = &h->pieces[i];
        struct vec pushed = minus(p->at, freely[i]);
        double far = long_is(pushed);
        if (!p->kept || far <= PUSHED_BY * step) continue;
        p->at = plus_times(freely[i], pushed, PUSHED_BY * step / far);
        any = true;
    }
    for (int i = 0; any && i < h->count; i++) if (on_kept(h, i)) straighten(h, &h->pieces[i], m);
}

/* Locks that lie side by side drag one another along: each piece takes on some of the mean speed of all that are as far down as it. */
static void share_speed(struct hanging *h, double step)
{
    for (int down = 0, count = 1; count; down++) {
        struct vec sum = { 0 };
        count = 0;
        for (int i = 0; i < h->count; i++) if (h->pieces[i].down == down) { sum = plus(sum, h->pieces[i].speed); count++; }
        for (int i = 0; i < h->count; i++) if (h->pieces[i].down == down) h->pieces[i].speed = mix_vecs(h->pieces[i].speed, times(sum, 1.0 / count), fmin(SHARES_SPEED * step, 1));
    }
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

void follow(struct hanging *h, const struct stage *s, const struct led *led, const struct sways *sways, const struct on_her *on_her, bool still, double rate, struct quat *turns)
{
    struct moment m = { room_for(s->bones, sizeof *m.at), room_for(s->bones, sizeof *m.round) };
    struct line *lines = room_for(h->body_count, sizeof *lines);
    struct vec *was = room_for(h->count, sizeof *was), *freely = room_for(h->count, sizeof *freely);
    struct keeper *keeps = on_her ? keeper_begin(on_her, false, max(omp_get_max_threads() / SHARED_BY, 1), h->pieces[0].how->off) : NULL;
    int first = still ? 0 : 1, steps = on_her ? STEPS_ON_HER : STEPS;
    double step = 1 / (rate * steps);
    take_moment(s, 0, 0, &m);
    led_take(led, h, first, 0);
    sways_take(sways, h, first, 0);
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
        for (int k = 1; k <= steps; k++) {
            double part = (double)k / steps;
            take_moment(s, f, part, &m);
            led_take(led, h, f, part);
            sways_take(sways, h, f, part);
            for (int i = 0; i < h->count; i++) was[i] = h->pieces[i].at;
            for (int i = 0; i < h->count; i++) if (h->pieces[i].with < 0) swing(h, &h->pieces[i], &m, step);
            for (int i = 0; i < h->count; i++) freely[i] = h->pieces[i].at;
            for (int time = 0; time < TIMES; time++) {
                if (keeps) {
                    if (time % LOOKED_AGAIN) keeper_again(keeps, m.at, m.round); else keeper_meet(keeps, f, f + 1, part, m.at, m.round);
                    keeper_push(keeps, h);
                }
                spots_bodies(h, m.at, m.round, lines);
                spots_push(h, lines, m.at, m.round);
                tight_tie(h);
                together_space(h);
                follow_straighten(h, &m);
            }
            push_softly(h, freely, step, &m);
            for (int i = 0; i < h->count; i++) {
                struct piece *p = &h->pieces[i];
                p->speed = keeps || p->kept ? checked(times(minus(freely[i], was[i]), 1 / step), times(minus(p->at, freely[i]), 1 / step)) : times(minus(p->at, was[i]), 1 / step);
            }
            if (keeps) share_speed(h, h->pair_count ? SHARES_LESS * step : step);
            together_share(h, step);
        }
    }
    free(m.at);
    free(m.round);
    free(lines);
    free(was);
    free(freely);
    if (keeps) keeper_end(keeps);
}

static const double SLIPS_KEPT = 2;                   /* frames; at least so much for what a line "kept-off" names, as an arm brushes against that too */

static void even_one(const struct hanging *h, int i, double wide, const struct quat *turns, int count, struct quat *evened)
{
    int most = (int)(SLIPS_AS_FAR * wide);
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

void follow_even(const struct hanging *h, const struct quat *turns, int count, struct quat *evened)
{
    static const double SLIPS[LIES_WORDS] = { [LIES_STRAND] = 1.5, [LIES_RING] = 1.5, [LIES_TIGHT] = 1.5, [LIES_LONG] = SLIPS_LONG, [LIES_ON_HER] = SLIPS_LONG };    /* frames */
    for (int i = 0; i < h->count; i++) even_one(h, i, h->pieces[i].kept ? fmax(SLIPS[h->pieces[i].how->lies], SLIPS_KEPT) : SLIPS[h->pieces[i].how->lies], turns, count, evened);
}

void follow_even_kept(const struct hanging *h, const struct quat *turns, int count, struct quat *evened)
{
    for (int i = 0; i < h->count; i++) if (h->pieces[i].kept) even_one(h, i, SLIPS_KEPT, turns, count, evened);
}
