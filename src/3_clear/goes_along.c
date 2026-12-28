/* goes_along.c: has a dancer's chest go along with a dance: it lags behind, gives way to an arm that comes against it, and what of the arm is too deep even so goes out at the elbow;
 *               and what is too deep even then comes out, hand and all, until it rests on her clothes.
 * In:     a dancer in all her outfits, her own clips, and some frames of her dance
 * Out:    the same dance with other keys for her chest in those frames, and for an arm whose elbow goes out or whose hand comes out; how far that went, and what is left
 * Test:   tests/3_clear/test_chest.c
 *
 * The rule for chest and elbow is that of the earlier project, whose outcome the owner has accepted (ChestGoesAlong.cs there), and so are its numbers:
 *     to a forearm or a hand a side gives way as one piece, set back and hardly sideways. For an upper arm it turns inwards. How deep an arm is in her is seen from
 *     the skins as they are drawn, clothes and all, so each outfit is worked out for itself.
 * Turned down by the owner: bones that give way one by one, and elbows that go out further.
 * A hand comes out by as much in all outfits, as they share how an elbow is bent. */
#include "goes_along.h"
#include "agreed.h"
#include "even.h"
#include "memory.h"
#include "presses.h"
#include "rounding.h"
#include "set_arm.h"
#include <stdlib.h>
#include <string.h>

static const double ELBOW_GAINS = 0.025, ELBOW_GAINS_UPPER = 0.05, ELBOW_AT_ONCE = 0.1;    /* m for each rad below which an elbow is not asked to go out, for the upper arm more; rad in one try */
static const double ELBOW_FURTHEST = 0.26;                   /* rad, 15 degrees: further it is seen that the arm is not where the dancer has it */
static const double LEAVES = 0.0005;                         /* m; how much more is left before an elbow goes out. With MAY_TOUCH less than RESTS, so that no hand comes out for what an elbow can cure */
enum { ELBOW_WIDE = 4, ELBOW_EVENED = 7 };                   /* frames on both sides over which that comes and goes */
enum { ELBOW_TRIES = 12, TRIES = 4, TRIES_AT_LAST = 20 };

static const double RESTS = 0.002;                           /* m; so deep a hand or forearm may rest in clothes, as soft cloth is; more than her chest is left with, so that this gives way first */
static const double OUT_FURTHEST = 0.12;                     /* m; as deep as a fist can be in her; what asks for more lies somewhere else */
static const double IS_A_WAY = 0.3;                          /* of 1: where her surface faces less than that ahead and less than that up, the arm lies at her side or behind her, and neither way is a cure */
static const double UP_IS_LIGHTER = 2;                       /* a hand rather goes up than ahead: lifted along her it still looks laid on her, and pushed away it does not */
static const double TOGETHER = 0.1, APART = 0.25;            /* m between two wrists: up to the first both hands go as one, from the second on each by itself */
enum { OUT_REACH = ARM_GIVES_WAY / 2, OUT_TRIES = 12 };       /* frames on both sides over which it is made as large as it is anywhere, and again over which that comes and goes */

/* A dancer in one outfit, and what her chest does. */
struct wears { struct shots s; struct at_press *press; };

/* As far as the elbows and the hands go now. A frame in which none goes otherwise than it already does stays as it is. */
static void set_arms(struct wears *w)
{
    int f;
    struct shots *s = &w->s;
#pragma omp parallel
    {
        struct at_work k = work_begin(s);
#pragma omp for schedule(dynamic, 4)
        for (f = 0; f < s->count; f++) {
            struct shot *shot = &s->of[f];
            if (!memcmp(shot->goes, shot->laid, sizeof shot->goes)) continue;
            for (int side = 0; side < SIDES; side++) arm_set(s, shot, &k, side, shot->goes[side]);
            shot_place_arms(s, shot, &k);
            memcpy(shot->laid, shot->goes, sizeof shot->laid);
            press_anew(w->press, f);
        }
        work_end(&k);
    }
}

/* ---- The elbow goes out ---- */

/* Which of her elbows still have to go out in a frame, and how much further. */
static void ask_elbows(const struct shots *s, const struct shot *shot, double more[SIDES])
{
    for (int i = 0; i < shot->found_count; i++) {
        const struct within *p = &shot->found[i];
        double much = too_deep(s, p) - LEAVES;
        if (much <= 0 || !s->elbow_can[p->side]) continue;
        double gains = inner(across(outwards(s, &shot->pose, p->side), minus(p->place, bone_in(&shot->pose, s->w->arms[p->side].upper))), p->near_by.way);
        if (gains > (s->is_upper[p->point] ? ELBOW_GAINS_UPPER : ELBOW_GAINS)) more[p->side] = fmax(more[p->side], fmin(much / gains, ELBOW_AT_ONCE));
    }
}

static void elbows_out(struct wears *w)
{
    struct shots *s = &w->s;
    int f, count = s->count;
    double *needs[SIDES], *wide = room_for(count, sizeof *wide), *now = room_for(count, sizeof *now), weights[2 * ELBOW_EVENED + 1];
    bool further = true;
    bell(ELBOW_EVENED, weights);
    for (int side = 0; side < SIDES; side++) needs[side] = room_for(count, sizeof *needs[side]);
    for (int time = 0; time < ELBOW_TRIES && further; time++) {
        press_all(s, w->press, TRIES);
        shots_find_within(s, NULL);
#pragma omp parallel for schedule(dynamic, 4)
        for (f = 0; f < count; f++) {
            double more[SIDES] = { 0 };
            ask_elbows(s, &s->of[f], more);
            for (int side = 0; side < SIDES; side++) if (more[side] > 0) needs[side][f] = fmax(needs[side][f], fmin(s->of[f].goes[side].out + more[side], ELBOW_FURTHEST));
        }
        further = false;                                     /* if no elbow goes further, all the next times would find the same */
        for (int side = 0; side < SIDES; side++) {
            largest_near(needs[side], count, 2 * ELBOW_WIDE + 1, wide);
            even_by(wide, count, 1, weights, ELBOW_EVENED, true, now);
            for (f = 0; f < count; f++) { further = further || now[f] != s->of[f].goes[side].out; s->of[f].goes[side].out = now[f]; }
        }
        set_arms(w);
    }
    press_all(s, w->press, TRIES_AT_LAST);
    for (int side = 0; side < SIDES; side++) free(needs[side]);
    free(wide);
    free(now);
}

/* ---- The hand comes out ---- */

/* The shortest way ahead and up that takes all points of an arm out: each says how much further that has to go the way it is out of her from there. */
struct way_out { double ahead, up, much; };
static struct way_out shortest_out(const struct way_out *all, int count)
{
    enum { ROUNDS = 60 };
    static const double SURE = 1e-6;                         /* m */
    struct way_out to = { 0 };
    double *pull = room_for(count, sizeof *pull);            /* of each, how hard it pulls: never away from its own way (Hildreth's method for the nearest point of such a region) */
    for (int round = 0; round < ROUNDS; round++) {
        double most = 0;
        for (int i = 0; i < count; i++) {
            const struct way_out *a = &all[i];
            double lacks = a->much - to.ahead * a->ahead - to.up * a->up, by = fmax(lacks / (a->ahead * a->ahead + UP_IS_LIGHTER * a->up * a->up), -pull[i]);
            pull[i] += by;
            to.ahead += by * a->ahead;
            to.up += by * a->up * UP_IS_LIGHTER;
            most = fmax(most, fabs(by));
        }
        if (most < SURE) break;
    }
    free(pull);
    return to;
}

/* m, by which each hand has to come further out in a frame. */
static void ask_hands(const struct shots *s, const struct shot *shot, struct way_out further[SIDES])
{
    static const double STRAIGHT_ON = 0.004;                 /* m; from deeper than that the ways out lead apart, and all of them together would take the hand too far: it goes half of it, and asks again */
    struct ahead_of of = shot_seen(s, &shot->pose);
    struct way_out *all = room_for((size_t)shot->found_count + 1, sizeof *all);
    for (int side = 0; side < SIDES; side++) {
        int count = 0;
        double most = 0;
        for (int i = 0; i < shot->found_count; i++) {
            const struct within *p = &shot->found[i];
            struct way_out a = { inner(p->near_by.way, of.ahead), inner(p->near_by.way, of.up), p->near_by.far - RESTS };
            if (p->side != side || s->is_upper[p->point] || a.ahead < 0 || fmax(a.ahead, a.up) < IS_A_WAY) continue;
            all[count++] = a;                                /* those that lie on her too, so that none of them is pushed in */
            most = fmax(most, a.much);
        }
        if (most <= 0) continue;
        further[side] = shortest_out(all, count);
        if (most > STRAIGHT_ON) { further[side].ahead *= 0.5; further[side].up *= 0.5; }
    }
    free(all);
}

/* m; how far each hand may come out in each frame: not at all where it is to stay or the section ends, and near to that no further than it can go in the time. */
static void find_may(const struct shots *s, const struct arm_asked *asked, int first, double *may[SIDES])
{
    static const double COMES = 0.0025;                      /* m from one frame to the next, as an arm comes out of clothes */
    int count = s->count, last = (int)s->w->tracks.dance->clip.frames - 1;
    for (int side = 0; side < SIDES; side++) {
        double left = s->first ? 0 : OUT_FURTHEST;
        for (int f = 0; f < count; f++) {
            left = asked[side].alone[first + f] || asked[side].held[first + f] > 0 ? 0 : fmin(left + COMES, OUT_FURTHEST);
            may[side][f] = left;
        }
        left = s->first + count - 1 < last ? 0 : OUT_FURTHEST;
        for (int f = count - 1; f >= 0; f--) may[side][f] = left = fmin(left + COMES, may[side][f]);
    }
}

enum { AHEAD, UP, HAND_WAYS };
struct coming { double *needs[SIDES][HAND_WAYS], *may[SIDES], *as_one; };    /* m, in each frame: how far each hand has to come each way, and how far it may; and of 1, how much both hands go as one */
static struct coming coming_begin(const struct shots *s, const struct arm_asked *asked, int first)
{
    struct coming c = { .as_one = room_for(s->count, sizeof(double)) };
    for (int side = 0; side < SIDES; side++) {
        c.may[side] = room_for(s->count, sizeof(double));
        for (int way = 0; way < HAND_WAYS; way++) c.needs[side][way] = room_for(s->count, sizeof(double));
    }
    find_may(s, asked, first, c.may);
    for (int f = 0; f < s->count; f++)
        c.as_one[f] = fades(long_is(minus(bone_in(&s->of[f].pose, s->w->arms[LEFT].hand), bone_in(&s->of[f].pose, s->w->arms[RIGHT].hand))), TOGETHER, APART);
    return c;
}
static void coming_end(struct coming *c)
{
    for (int side = 0; side < SIDES; side++) { free(c->may[side]); for (int way = 0; way < HAND_WAYS; way++) free(c->needs[side][way]); }
    free(c->as_one);
}

/* What the hands need in one outfit is added to what they needed so far. False if none has to go further. */
static bool hands_need(struct shots *s, struct coming *c)
{
    int f;
    bool any = false;
    shots_find_within(s, NULL);
#pragma omp parallel for schedule(dynamic, 4) reduction(|| : any)
    for (f = 0; f < s->count; f++) {
        struct way_out more[SIDES] = { 0 };
        ask_hands(s, &s->of[f], more);
        for (int side = 0; side < SIDES; side++) {
            const struct arm_goes *a = &s->of[f].goes[side];
            if (!s->elbow_can[side] || (more[side].ahead <= 0 && more[side].up <= 0) || hand_goes(a) >= c->may[side][f] - IS_BESIDE) continue;
            c->needs[side][AHEAD][f] = fmax(c->needs[side][AHEAD][f], a->ahead + more[side].ahead);
            c->needs[side][UP][f] = fmax(c->needs[side][UP][f], a->up + more[side].up);
            any = true;
        }
    }
    return any;
}

/* Until no forearm and no hand is deeper than RESTS in any outfit. Hands that are together stay so: what one of them needs, the other goes along with. */
static void hands_out(struct wears *all, int outfits, struct coming *c)
{
    int count = all[0].s.count;
    double *with = room_for(count, sizeof *with), *wide = room_for(count, sizeof *wide), *now[HAND_WAYS], weights[2 * OUT_REACH + 1];
    bool moved = false;
    bell(OUT_REACH, weights);
    for (int way = 0; way < HAND_WAYS; way++) now[way] = room_for(count, sizeof(double));
    for (int time = 0; time < OUT_TRIES; time++) {
        bool any = false;
        for (int o = 0; o < outfits; o++) any = hands_need(&all[o].s, c) || any;
        if (!any) break;
        for (int side = 0; side < SIDES; side++) {
            for (int way = 0; way < HAND_WAYS; way++) {
                for (int f = 0; f < count; f++) with[f] = fmax(c->needs[side][way][f], c->as_one[f] * c->needs[1 - side][way][f]);
                largest_near(with, count, 2 * OUT_REACH + 1, wide);
                even_by(wide, count, 1, weights, OUT_REACH, true, now[way]);
            }
            for (int f = 0; f < count && all[0].s.elbow_can[side]; f++) {
                double far = hypot(now[AHEAD][f], now[UP][f]), share = far > c->may[side][f] ? c->may[side][f] / far : 1;
                for (int o = 0; o < outfits; o++) { struct arm_goes *a = &all[o].s.of[f].goes[side]; a->ahead = now[AHEAD][f] * share; a->up = now[UP][f] * share; }
            }
        }
        for (int o = 0; o < outfits; o++) { set_arms(&all[o]); press_all(&all[o].s, all[o].press, TRIES); }
        moved = true;
    }
    for (int o = 0; moved && o < outfits; o++) press_all(&all[o].s, all[o].press, TRIES_AT_LAST);
    for (int way = 0; way < HAND_WAYS; way++) free(now[way]);
    free(with);
    free(wide);
}

/* ---- All of it ---- */

/* The small bones round elbow and shoulder go along where a hand comes out, and nowhere else. All outfits share them. */
static void lay_on_dance(struct wears *all, int outfits)
{
    struct shots *s = &all[0].s;
    struct rounding *rounding[SIDES] = { 0 };
    bool *comes[SIDES];
    for (int side = 0; side < SIDES; side++) {
        struct run run = { 0 };
        comes[side] = room_for(s->count, sizeof *comes[side]);
        for (int f = 0; f < s->count; f++) comes[side][f] = hand_goes(&s->of[f].goes[side]) >= IS_BESIDE;
        if (!next_run(comes[side], s->count, &run)) continue;
        rounding[side] = rounding_learn(s->w, side);
        rounding_note(rounding[side], s->first, s->count);
    }
    for (int o = 0; o < outfits; o++) shots_lay_on_dance(&all[o].s);
    for (int side = 0; side < SIDES; side++) {
        struct run run = { 0 };
        while (next_run(comes[side], s->count, &run)) rounding_follow(rounding[side], s->first + run.first, run.after - run.first);
        rounding_free(rounding[side]);
        free(comes[side]);
    }
}

/* rad; how far the wrist is bent otherwise than the dance had it, but for how the hand is turned about the forearm. */
static double wrist_bent(const struct shots *s, const struct shot *shot, int side)
{
    const struct vec along = { 1, 0, 0 };                    /* the bones of an arm lie along x */
    struct vec was = turn_vec(shot->arm_was[side][HAND], along), is = turn_vec(turn_exactly(shot->pose.placed[s->arm_bones[side][HAND]].turn), along);
    return acos(limit(inner(was, is), -1, 1));
}

/* m, in each frame: how deep a forearm or a hand is in her as the dance is now. */
static double *how_deep(struct worn *w, int first, int count)
{
    struct shots s;
    char why[REASON_ROOM];
    double *deep = room_for(count, sizeof *deep);
    if (!shots_begin(&s, w, NULL, first, count, why)) return deep;    /* which it was not before either */
    shots_find_within(&s, NULL);
    for (int f = 0; f < count; f++) for (int i = 0; i < s.of[f].found_count; i++) if (!s.is_upper[s.of[f].found[i].point]) deep[f] = fmax(deep[f], s.of[f].found[i].near_by.far);
    shots_end(&s);
    return deep;
}

static struct went_along went_by(const struct shots *s)
{
    struct went_along went = { 0 };
    for (int f = 0; f < s->count; f++) for (int side = 0; side < SIDES; side++) {
        const struct shot *shot = &s->of[f];
        went.set_back = fmax(went.set_back, long_is(shot->giving[side].set_back));
        went.turned[side] = fmax(went.turned[side], shot->giving[side].turned);
        went.elbow[side] = fmax(went.elbow[side], shot->goes[side].out);
        went.ahead[side] = fmax(went.ahead[side], shot->goes[side].ahead);
        went.up[side] = fmax(went.up[side], shot->goes[side].up);
        went.wrist[side] = fmax(went.wrist[side], wrist_bent(s, shot, side));
    }
    return went;
}

bool chest_goes_along(struct worn *w, int outfits, const struct own_clips *own, const struct arm_asked *asked, int first, int count, struct went_along *went, char why[REASON_ROOM])
{
    struct wears all[OUTFITS] = { 0 };
    int begun = 0;
    bool right = true;
    for (; right && begun < outfits; begun++) right = shots_begin(&all[begun].s, &w[begun], own ? &own[begun] : NULL, first, count, why);
    if (right) {
        struct coming coming = coming_begin(&all[0].s, asked, first);
        double was_in[OUTFITS] = { 0 };
        for (int o = 0; o < outfits; o++) {
            double *deep = how_deep(&w[o], first, count);
            for (int f = 0; f < count; f++) was_in[o] = fmax(was_in[o], deep[f]);
            free(deep);
            all[o].press = press_begin(&all[o].s);
            elbows_out(&all[o]);
        }
        hands_out(all, outfits, &coming);
        lay_on_dance(all, outfits);
        coming_end(&coming);
        for (int o = 0; o < outfits; o++) { went[o] = went_by(&all[o].s); went[o].was_in = was_in[o]; went[o].is_in = how_deep(&w[o], first, count); }
    }
    for (int o = 0; o < begun; o++) { press_end(all[o].press); shots_end(&all[o].s); }
    return right;
}
