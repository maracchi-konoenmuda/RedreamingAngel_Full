/* goes_along.c: has a dancer's chest go along with a dance: it lags behind, gives way to an arm that comes against it, and what of the arm is too deep even so goes out at the elbow.
 * In:     a dancer in one outfit, her own clips, and some frames of her dance
 * Out:    the same dance with other keys for her chest in those frames, and for an arm whose elbow goes out; and how far that went
 * Test:   tests/3_clear/test_chest.c
 *
 * The rule is that of the earlier project, whose outcome the owner has accepted (ChestGoesAlong.cs there), and so are all numbers here:
 *     to a forearm or a hand a side gives way as one piece, set back and hardly sideways. For an upper arm it turns inwards. How deep an arm is in her is seen from
 *     the skins as they are drawn, clothes and all, so each outfit is worked out for itself.
 * Turned down by the owner: bones that give way one by one, and elbows that go out further. */
#include "goes_along.h"
#include "even.h"
#include "memory.h"
#include "shots.h"
#include <stdlib.h>
#include <string.h>

/* m, how deep an arm may be in her: skin on skin; an upper arm where hardly any of what it is in is her chest, near where it hangs on her; and one in her chest itself, as in her own clips. */
static const double MAY_TOUCH = 0.005, MAY_TOUCH_SIDE = 0.017, MAY_BE_IN = 0.03, HARDLY_ANY = 0.3;
static const double MAY_PRESS = 0.01;                        /* m; and so an upper arm in a side that can still turn */
static const double FROM_THE_SIDE = 0.5;                     /* of 1: to what comes more from the side a forearm's side does not give way, or the two would be pushed into one another */
static const double SOME_CHEST = 0.05;                       /* of 1; less of it is none */
static const double TURN_GAINS = 0.02, TURN_AT_ONCE = 0.08;  /* m for each rad below which a side is not asked to turn; rad in one try */
static const double ELBOW_GAINS = 0.025, ELBOW_GAINS_UPPER = 0.05, ELBOW_AT_ONCE = 0.1;    /* the same of an elbow that goes out; for the upper arm more is asked */
static const double ELBOW_FURTHEST = 0.26;                   /* rad, 15 degrees: further it is seen that the arm is not where the dancer has it */
static const double ELBOW_GOES_OVER = 0.015;                 /* m; nearer than that to the line from shoulder to hand an elbow goes out less, or it would leap from one side of it to the other */
static const double LEAVES = 0.001;                          /* m; how much more is left before an elbow goes out */
enum { SET_BACK_EVENED = 5, TURN_EVENED = 9, ELBOW_WIDE = 4, ELBOW_EVENED = 7 };    /* frames on both sides over which that comes and goes */
enum { ELBOW_TRIES = 12, TRIES = 4, TRIES_AT_LAST = 20, TRIES_IN_A_FRAME = 4 };

static double too_deep(const struct shots *s, const struct within *p)
{
    return p->near_by.far - (!s->is_upper[p->point] ? MAY_TOUCH : s->of_chest[p->near_by.triangle] < HARDLY_ANY ? MAY_TOUCH_SIDE : MAY_BE_IN);
}

/* Has each side give way in one frame. False if nothing had to. */
static bool press(const struct shots *s, struct shot *shot, struct at_work *k)
{
    static const double SPREAD_LEAST = 0.1;                  /* a spot that the four hardly carry is not to pull them far */
    bool any = false;
    for (int time = 0; time < TRIES_IN_A_FRAME; time++) {
        shot_set_chest(s, shot, k);
        struct ahead_of of = shot_seen(s, &shot->pose);
        struct quat spine = worn_round(s->her, &shot->pose, s->spine);
        struct vec back_by[SIDES] = { 0 };
        double weighs[SIDES] = { 0 }, more[SIDES] = { 0 };
        int count = shot_find_within(s, shot, &of, k);
        for (int i = 0; i < count; i++) {
            const struct within *p = &k->found[i];
            const struct nearest *n = &p->near_by;
            bool upper = s->is_upper[p->point];
            double much = upper ? n->far - MAY_PRESS : too_deep(s, p), sideways = inner(n->way, of.aside), left = 1 - sideways * sideways, by[SIDES] = { 0 };
            if (much <= 0 || s->of_chest[n->triangle] < SOME_CHEST || (!upper && left < FROM_THE_SIDE)) continue;
            for (int c = 0; c < 3; c++) for (int side = 0; side < SIDES; side++) by[side] += n->share[c] * s->by_side[s->body.corners[n->triangle][c]][side];
            if (upper) {
                /* The spot of her skin that the upper arm is nearest to is to come to it: how far it goes that way for each radian that the side turns. */
                struct vec spot = plus_times(p->place, n->way, n->far), hangs = bone_in(&shot->pose, s->spine);
                for (int side = 0; side < SIDES; side++) {
                    if (by[side] <= 0 || shot->giving[side].turned >= CHEST_TURNS / DEGREES) continue;
                    struct vec from = minus(spot, plus(hangs, turn_vec(spine, s->chests[side].base)));
                    double gains = -inner(across(turn_vec(spine, s->inwards[side]), from), n->way) * by[side];
                    if (gains > TURN_GAINS) more[side] = fmax(more[side], fmin(much / gains, TURN_AT_ONCE));
                }
                continue;
            }
            struct vec way = times(minus(n->way, times(of.aside, sideways)), -much / left);
            double spread = fmax(by[LEFT] * by[LEFT] + by[RIGHT] * by[RIGHT], SPREAD_LEAST);
            for (int side = 0; side < SIDES; side++) {
                if (by[side] <= 0) continue;
                back_by[side] = plus_times(back_by[side], way, by[side] / spread * much * by[side]);
                weighs[side] += much * by[side];
            }
        }
        if (fmax(weighs[LEFT], weighs[RIGHT]) <= 0 && fmax(more[LEFT], more[RIGHT]) <= 0) break;
        any = true;
        for (int side = 0; side < SIDES; side++) {
            struct giving *g = &shot->giving[side];
            if (weighs[side] > 0) g->set_back = plus(g->set_back, turn_vec(back(worn_round(s->her, &shot->pose, s->chests[side].parent)), times(back_by[side], 1 / weighs[side])));
            g->turned += more[side];
        }
    }
    return any;
}

/* ---- All frames ---- */

static void bell(int reach, double *weights) { for (int i = -reach; i <= reach; i++) weights[i + reach] = (1 + cos(i * HALF_ROUND / (reach + 1))) / (2 * reach + 2); }

/* How far a side gives way comes and goes over a few frames. Evened out it is less than it has to be, so it is asked again. */
enum { BACK_NUMBERS = 3 * SIDES };
static void press_all(struct shots *s, int tries)
{
    int f, count = s->count;
    bool any = true;
    double *back_raw = room_for((size_t)count * BACK_NUMBERS, sizeof *back_raw), *back_now = room_for((size_t)count * BACK_NUMBERS, sizeof *back_now);
    double *turn_raw = room_for((size_t)count * SIDES, sizeof *turn_raw), *turn_now = room_for((size_t)count * SIDES, sizeof *turn_now), back_bell[2 * SET_BACK_EVENED + 1], turn_bell[2 * TURN_EVENED + 1];
    bell(SET_BACK_EVENED, back_bell);
    bell(TURN_EVENED, turn_bell);
    for (int time = 0; time <= tries && any; time++) {
        even_by(back_raw, count, BACK_NUMBERS, back_bell, SET_BACK_EVENED, true, back_now);
        even_by(turn_raw, count, SIDES, turn_bell, TURN_EVENED, true, turn_now);
        any = false;
#pragma omp parallel reduction(|| : any)
        {
            struct at_work k = work_begin(s);
#pragma omp for schedule(dynamic, 4)
            for (f = 0; f < count; f++) {
                struct shot *shot = &s->of[f];
                for (int side = 0; side < SIDES; side++) shot->giving[side] = (struct giving){ vec_of(back_now + (size_t)f * BACK_NUMBERS + 3 * side), turn_now[(size_t)f * SIDES + side] };
                if (time == tries || !press(s, shot, &k)) { shot_set_chest(s, shot, &k); continue; }
                any = true;
                for (int side = 0; side < SIDES; side++) {
                    size_t at = (size_t)f * BACK_NUMBERS + 3 * side;
                    for (int axis = 0; axis < 3; axis++) back_raw[at + axis] += (&shot->giving[side].set_back.x)[axis] - back_now[at + axis];
                    turn_raw[(size_t)f * SIDES + side] += shot->giving[side].turned - turn_now[(size_t)f * SIDES + side];
                }
            }
            work_end(&k);
        }
    }
    free(back_raw);
    free(back_now);
    free(turn_raw);
    free(turn_now);
}

/* ---- The elbow goes out ---- */

/* The line from the shoulder to the hand, so that turned about it the elbow goes away from her middle. */
static struct vec outwards(const struct shots *s, const struct pose *pose, int side)
{
    const struct arm_bones *b = &s->w->arms[side];
    struct vec shoulder = bone_in(pose, b->upper), line = unit_vec(minus(bone_in(pose, b->hand), shoulder)), aside = unit_vec(minus(shoulder, bone_in(pose, s->w->arms[1 - side].upper)));
    return times(line, tanh(inner(across(line, minus(bone_in(pose, b->fore), shoulder)), aside) / ELBOW_GOES_OVER));
}

static void put_turn(struct pose *pose, int bone, struct quat q)
{
    if (bone >= 0) pose->placed[bone].turn = (struct turn){ (float)q.x, (float)q.y, (float)q.z, (float)q.w };
}
static double about_itself(struct quat q) { return 2 * atan2(q.x, q.w); }    /* rad; the bones of an arm lie along x */

/* From how the arm was: the hand stays as it is in the room, and the two bones in the forearm go along with how it is turned about that. */
static void turn_out(const struct shots *s, struct shot *shot, struct at_work *k, int side, double far)
{
    const struct arm_bones *b = &s->w->arms[side];
    const struct quat *was = shot->arm_was[side];
    struct pose *pose = &shot->pose;
    for (int i = 0; i < ARM_PARTS; i++) put_turn(pose, s->arm_bones[side][i], was[i]);
    k->marked[b->upper] = true;
    shot_place_again(s, shot, k, b->upper);
    if (far < IS_BESIDE) return;
    struct quat girdle = worn_round(s->her, pose, b->girdle), kept = worn_round(s->her, pose, b->hand);
    put_turn(pose, b->upper, unit_quat(both(back(girdle), both(turn_of(times(outwards(s, pose, side), far)), both(girdle, was[UPPER])))));
    struct quat hand = unit_quat(both(back(worn_round(s->her, pose, b->fore)), kept));
    double further = same_round(about_itself(hand) - about_itself(was[HAND]));
    put_turn(pose, b->hand, hand);
    for (int i = 0; i < PARTS_OF_WRIST; i++) put_turn(pose, b->wrist[i], unit_quat(both(turn_of((struct vec){ further * GO_ALONG[i], 0, 0 }), was[WRIST + i])));
    k->marked[b->upper] = true;
    shot_place_again(s, shot, k, b->upper);
}

/* Which of her elbows still have to go out in a frame, and how much further. */
static void ask_elbows(const struct shots *s, const struct shot *shot, struct at_work *k, double more[SIDES])
{
    struct ahead_of of = shot_seen(s, &shot->pose);
    int count = shot_find_within(s, shot, &of, k);
    for (int i = 0; i < count; i++) {
        const struct within *p = &k->found[i];
        double much = too_deep(s, p) - LEAVES;
        if (much <= 0 || !s->elbow_can[p->side]) continue;
        double gains = inner(across(outwards(s, &shot->pose, p->side), minus(p->place, bone_in(&shot->pose, s->w->arms[p->side].upper))), p->near_by.way);
        if (gains > (s->is_upper[p->point] ? ELBOW_GAINS_UPPER : ELBOW_GAINS)) more[p->side] = fmax(more[p->side], fmin(much / gains, ELBOW_AT_ONCE));
    }
}

static void elbows_out(struct shots *s, double *goes_out[SIDES])
{
    int f, count = s->count;
    double *needs[SIDES], *wide = room_for(count, sizeof *wide), *now = room_for(count, sizeof *now), weights[2 * ELBOW_EVENED + 1];
    bool further = true;
    bell(ELBOW_EVENED, weights);
    for (int side = 0; side < SIDES; side++) needs[side] = room_for(count, sizeof *needs[side]);
    for (int time = 0; time < ELBOW_TRIES && further; time++) {
        press_all(s, TRIES);
#pragma omp parallel
        {
            struct at_work k = work_begin(s);
#pragma omp for schedule(dynamic, 4)
            for (f = 0; f < count; f++) {
                double more[SIDES] = { 0 };
                ask_elbows(s, &s->of[f], &k, more);
                for (int side = 0; side < SIDES; side++) if (more[side] > 0) needs[side][f] = fmax(needs[side][f], fmin(goes_out[side][f] + more[side], ELBOW_FURTHEST));
            }
            work_end(&k);
        }
        further = false;                                     /* if no elbow goes further, all the next times would find the same */
        for (int side = 0; side < SIDES; side++) {
            largest_near(needs[side], count, 2 * ELBOW_WIDE + 1, wide);
            even_by(wide, count, 1, weights, ELBOW_EVENED, true, now);
            further = further || memcmp(now, goes_out[side], count * sizeof *now);
            memcpy(goes_out[side], now, count * sizeof *now);
        }
#pragma omp parallel
        {
            struct at_work k = work_begin(s);
#pragma omp for schedule(static)
            for (f = 0; f < count; f++) {
                for (int side = 0; side < SIDES; side++) turn_out(s, &s->of[f], &k, side, goes_out[side][f]);
                skin_place(&s->arms, s->of[f].pose.places, k.moved, s->of[f].arms);
            }
            work_end(&k);
        }
    }
    press_all(s, TRIES_AT_LAST);
    for (int side = 0; side < SIDES; side++) free(needs[side]);
    free(wide);
    free(now);
}

bool chest_goes_along(struct worn *w, const struct own_clips *own, int first, int count, struct went_along *went, char why[REASON_ROOM])
{
    struct shots s;
    double *goes_out[SIDES];
    *went = (struct went_along){ 0 };
    if (!shots_begin(&s, w, own, first, count, why)) return false;
    for (int side = 0; side < SIDES; side++) goes_out[side] = room_for(count, sizeof *goes_out[side]);
    elbows_out(&s, goes_out);
    shots_lay_on_dance(&s, goes_out);
    for (int f = 0; f < count; f++) for (int side = 0; side < SIDES; side++) {
        went->set_back = fmax(went->set_back, long_is(s.of[f].giving[side].set_back));
        went->turned[side] = fmax(went->turned[side], s.of[f].giving[side].turned);
        went->elbow[side] = fmax(went->elbow[side], goes_out[side][f]);
    }
    for (int side = 0; side < SIDES; side++) free(goes_out[side]);
    shots_end(&s);
    return true;
}
