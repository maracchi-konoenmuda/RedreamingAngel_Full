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
#include "hands.h"
#include "rounding.h"
#include "set_arm.h"
#include <stdlib.h>
#include <string.h>

static const double ELBOW_GAINS = 0.025, ELBOW_GAINS_UPPER = 0.05, ELBOW_AT_ONCE = 0.1;    /* m for each rad below which an elbow is not asked to go out, for the upper arm more; rad in one try */
static const double ELBOW_ROUGHLY = 0.26;                    /* rad in one try, if it is only to be known about how far */
static const double ELBOW_FURTHEST = 0.26;                   /* rad, 15 degrees: further it is seen that the arm is not where the dancer has it */
static const double LEAVES = 0.0005;                         /* m; how much more is left before an elbow goes out: together with what a hand may touch less than what it may rest in (hands.c), so that no hand comes out for what an elbow can cure */
enum { ELBOW_WIDE = 4, ELBOW_EVENED = 7 };                   /* frames on both sides over which that comes and goes */
enum { ELBOW_TRIES = 12, ELBOW_TRIES_ROUGHLY = 2 };

/* ---- The elbow goes out ---- */

/* Which of her elbows still have to go out in a frame, and how much further. */
static void ask_elbows(const struct shots *s, const struct shot *shot, double at_once, double more[SIDES])
{
    for (int i = 0; i < shot->found_count; i++) {
        const struct within *p = &shot->found[i];
        double much = too_deep(s, p) - LEAVES;
        if (much <= 0 || !s->elbow_can[p->side]) continue;
        double gains = inner(across(outwards(s, &shot->pose, p->side), minus(p->place, bone_in(&shot->pose, s->w->arms[p->side].upper))), p->near_by.way);
        if (gains > (s->is_upper[p->point] ? ELBOW_GAINS_UPPER : ELBOW_GAINS)) more[p->side] = fmax(more[p->side], fmin(much / gains, at_once));
    }
}

static void elbows_out(struct wears *w, bool roughly)        /* from how the elbows are in the dance; roughly: in a few large steps */
{
    struct shots *s = &w->s;
    int f, count = s->count;
    double *needs[SIDES], *wide = room_for(count, sizeof *wide), *now = room_for(count, sizeof *now), weights[2 * ELBOW_EVENED + 1];
    bool further = true;
    bell(ELBOW_EVENED, weights);
    for (int side = 0; side < SIDES; side++) needs[side] = room_for(count, sizeof *needs[side]);
    for (f = 0; f < count; f++) for (int side = 0; side < SIDES; side++) s->of[f].goes[side].out = 0;
    set_arms(w);
    for (int time = 0; time < (roughly ? ELBOW_TRIES_ROUGHLY : ELBOW_TRIES) && further; time++) {
        press_all(s, w->press, PRESS_TRIES);
        shots_find_within(s, NULL);
#pragma omp parallel for schedule(dynamic, 4)
        for (f = 0; f < count; f++) {
            double more[SIDES] = { 0 };
            ask_elbows(s, &s->of[f], roughly ? ELBOW_ROUGHLY : ELBOW_AT_ONCE, more);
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
    press_all(s, w->press, roughly ? PRESS_TRIES : PRESS_AT_LAST);
    for (int side = 0; side < SIDES; side++) free(needs[side]);
    free(wide);
    free(now);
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

/* m, in each frame: how deep a forearm or a hand is in her as they lie now, besides what her chest gives there. */
static void deep_now(struct shots *s, double (*deep)[SIDES])
{
    shots_find_within(s, NULL);
    for (int f = 0; f < s->count; f++) {
        for (int side = 0; side < SIDES; side++) deep[f][side] = 0;
        for (int i = 0; i < s->of[f].found_count; i++) {
            const struct within *in = &s->of[f].found[i];
            if (!s->is_upper[in->point]) deep[f][in->side] = fmax(deep[f][in->side], in->near_by.far);
        }
    }
}

/* The same as the dance is now. */
static double (*how_deep(struct worn *w, int first, int count))[SIDES]
{
    struct shots s;
    char why[REASON_ROOM];
    double (*deep)[SIDES] = room_for(count, sizeof *deep);
    if (!shots_begin(&s, w, NULL, first, count, why)) return deep;    /* which it was not before either */
    deep_now(&s, deep);
    shots_end(&s);
    return deep;
}

/* Where an arm passes her quickly, elbow or hand may come into her elsewhere, or a few frames off. Where an arm is deeper in her than in the dance, that arm goes back to it, softly;
 * and as far as both hands go as one, the other hand goes back with it. was: of each outfit; as_one: of 1, in each frame. */
static void take_back(struct wears *all, int outfits, double (*const *was)[SIDES], const double *as_one)
{
    enum { BACK_TRIES = 3 };
    static const double WORSE = 0.003;                       /* m; a little more than a hand may rest in clothes */
    int count = all[0].s.count;
    double (*now)[SIDES] = room_for(count, sizeof *now), *worse[SIDES], *wide = room_for(count, sizeof *wide), weights[2 * ELBOW_EVENED + 1];
    for (int side = 0; side < SIDES; side++) worse[side] = room_for(count, sizeof *worse[side]);
    bell(ELBOW_EVENED, weights);
    for (int time = 0; time < BACK_TRIES; time++) {
        bool any = false;
        for (int side = 0; side < SIDES; side++) memset(worse[side], 0, count * sizeof *worse[side]);
        for (int o = 0; o < outfits; o++) {
            deep_now(&all[o].s, now);
            for (int f = 0; f < count; f++) for (int side = 0; side < SIDES; side++) if (now[f][side] > was[o][f][side] + WORSE) { worse[side][f] = 1; any = true; }
        }
        if (!any) break;
        for (int side = 0; side < SIDES; side++) {
            largest_near(worse[side], count, 2 * ELBOW_EVENED + 1, wide);
            even_by(wide, count, 1, weights, ELBOW_EVENED, true, worse[side]);
        }
        for (int o = 0; o < outfits; o++) {
            for (int f = 0; f < count; f++) for (int side = 0; side < SIDES; side++) {
                struct arm_goes *a = &all[o].s.of[f].goes[side];
                double hand = fmax(worse[side][f], as_one[f] * worse[1 - side][f]);    /* an elbow goes out without its hand, so that goes back by itself */
                a->out *= 1 - worse[side][f], a->ahead *= 1 - hand, a->up *= 1 - hand;
            }
            set_arms(&all[o]);
            press_all(&all[o].s, all[o].press, PRESS_AT_LAST);
        }
    }
    free(now);
    for (int side = 0; side < SIDES; side++) free(worse[side]);
    free(wide);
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

/* The elbows go first, roughly, as a hand is only to come out for what they cannot do; then the hands; and then the elbows from the beginning, only as far as they still have to. */
bool chest_goes_along(struct worn *w, int outfits, const struct own_clips *own, const struct arm_asked *asked, int first, int count, struct went_along *went, char why[REASON_ROOM])
{
    struct wears all[OUTFITS] = { 0 };
    int begun = 0;
    bool right = true;
    for (; right && begun < outfits; begun++) right = shots_begin(&all[begun].s, &w[begun], own ? &own[begun] : NULL, first, count, why);
    if (right) {
        double (*was[OUTFITS])[SIDES] = { 0 };
        for (int o = 0; o < outfits; o++) {
            was[o] = how_deep(&w[o], first, count);
            all[o].press = press_begin(&all[o].s);
            elbows_out(&all[o], true);
        }
        struct coming *coming = hands_begin(&all[0].s, asked, first);
        hands_find_way(all, outfits, coming);
        for (int o = 0; o < outfits; o++) elbows_out(&all[o], false);
        hands_rest(all, outfits, coming);
        take_back(all, outfits, was, hands_as_one(coming));
        hands_end(coming);
        /* A soft chest gives way where she is drawn, by as much as each frame asks. Its bones would do so once more, and all at once: an arm that breathes about the depth at which they
         * begin had a whole side slide by 17 mm and back while she held still. So they stay. Her arms keep the room that they had with that. */
        for (int o = 0; o < outfits; o++) if (w[o].chest_gives > 0) press_none(&all[o].s);
        lay_on_dance(all, outfits);
        for (int o = 0; o < outfits; o++) {
            went[o] = went_by(&all[o].s);
            went[o].is_in = how_deep(&w[o], first, count);
            for (int f = 0; f < count; f++) went[o].was_in = fmax(went[o].was_in, fmax(was[o][f][0], was[o][f][1]));
            free(was[o]);
        }
    }
    for (int o = 0; o < begun; o++) { press_end(all[o].press); shots_end(&all[o].s); }
    return right;
}
