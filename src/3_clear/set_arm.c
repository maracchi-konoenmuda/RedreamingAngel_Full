/* set_arm.c: sets an arm otherwise in one frame: the hand comes ahead of her and up, the elbow goes out from her, and the hand stays turned in the room as it was.
 * In:     a dancer in one frame, with her arm as the dance has it; how far the hand comes ahead and up, and how far the elbow goes out
 * Out:    the arm's bones in that pose
 * Test:   tests/3_clear/test_set_arm.c */
#include "set_arm.h"

static const double ELBOW_GOES_OVER = 0.015;                 /* m; nearer than that to the line from shoulder to hand an elbow goes out less, or it would leap from one side of it to the other */
static const double ROOM_TAKEN = 0.5;                        /* of what an arm is short of straight: so much of that it may be stretched further at the most, or its elbow would snap straight. An arm at 96 % of its length comes to 98 */

/* The line from the shoulder to the hand, so that turned about it the elbow goes away from her middle. */
struct vec outwards(const struct shots *s, const struct pose *pose, int side)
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

/* How far a hand comes from the shoulder that was was away and is to be far: nearly all of it where the arm is bent well, and less and less the straighter that is. There is no hard end to it:
 * with one an elbow stood still for a frame while the dance passed that, and let go in the next. */
static double within_reach(double whole, double was, double far)
{
    const double room = (whole - was) * ROOM_TAKEN;
    return far <= was || room <= 0 ? fmin(far, was) : was + room * (1 - exp(-(far - was) / room));
}

/* By how much an elbow bends otherwise, rad about its z, so that the hand is so far from the shoulder. elbow: from the shoulder, and hand: from the elbow, both as the upper arm sees them. */
static double bends_to(struct vec elbow, struct vec hand, double far)
{
    double whole = long_is(elbow) + long_is(hand), along = elbow.x * hand.x + elbow.y * hand.y, aside = elbow.y * hand.x - elbow.x * hand.y;
    far = within_reach(whole, long_is(plus(elbow, hand)), far);
    double off = acos(limit(((far * far - inner(elbow, elbow) - inner(hand, hand)) / 2 - elbow.z * hand.z) / fmax(hypot(along, aside), 1e-9), -1, 1)), to = atan2(aside, along);
    double one = same_round(to + off), other = same_round(to - off);
    return fabs(one) < fabs(other) ? one : other;            /* the elbow never folds over to its other side */
}

/* The hand comes out by the shoulder and the elbow. Gives back how the upper arm is turned then. */
static struct quat hand_out(const struct shots *s, struct shot *shot, struct at_work *k, int side, struct arm_goes goes)
{
    const struct arm_bones *b = &s->w->arms[side];
    struct pose *pose = &shot->pose;
    struct vec shoulder = bone_in(pose, b->upper), elbow = bone_in(pose, b->fore), hand = bone_in(pose, b->hand);
    struct ahead_of of = shot_seen(s, pose);
    struct vec to = minus(plus_times(plus_times(hand, of.ahead, goes.ahead), of.up, goes.up), shoulder);
    struct quat girdle = worn_round(s->her, pose, b->girdle), upper = worn_round(s->her, pose, b->upper), unturned = back(upper);
    struct vec sees_elbow = turn_vec(unturned, minus(elbow, shoulder)), sees_hand = turn_vec(unturned, minus(hand, elbow));
    struct quat bent = turn_of((struct vec){ 0, 0, bends_to(sees_elbow, sees_hand, long_is(to)) });
    struct quat swung = both(shortest(turn_vec(upper, plus(sees_elbow, turn_vec(bent, sees_hand))), to), upper), now = unit_quat(both(back(girdle), swung));
    put_turn(pose, b->fore, unit_quat(both(bent, shot->arm_was[side][FORE])));
    put_turn(pose, b->upper, now);
    k->marked[b->upper] = true;
    shot_place_again(s, shot, k, b->upper);
    return now;
}

/* The two bones in the forearm go along with how the hand is turned about it. */
void arm_set(const struct shots *s, struct shot *shot, struct at_work *k, int side, struct arm_goes goes)
{
    const struct arm_bones *b = &s->w->arms[side];
    const struct quat *was = shot->arm_was[side];
    struct pose *pose = &shot->pose;
    for (int i = 0; i < ARM_PARTS; i++) put_turn(pose, s->arm_bones[side][i], was[i]);
    k->marked[b->upper] = true;
    shot_place_again(s, shot, k, b->upper);
    bool comes = hand_goes(&goes) >= IS_BESIDE;
    if (goes.out < IS_BESIDE && !comes) return;
    struct quat girdle = worn_round(s->her, pose, b->girdle), kept = worn_round(s->her, pose, b->hand);
    struct quat upper = comes ? hand_out(s, shot, k, side, goes) : was[UPPER];
    if (goes.out >= IS_BESIDE) put_turn(pose, b->upper, unit_quat(both(back(girdle), both(turn_of(times(outwards(s, pose, side), goes.out)), both(girdle, upper)))));
    struct quat hand = unit_quat(both(back(worn_round(s->her, pose, b->fore)), kept));
    double further = same_round(about_itself(hand) - about_itself(was[HAND]));
    put_turn(pose, b->hand, hand);
    for (int i = 0; i < PARTS_OF_WRIST; i++) put_turn(pose, b->wrist[i], unit_quat(both(turn_of((struct vec){ further * GO_ALONG[i], 0, 0 }), was[WRIST + i])));
    k->marked[b->upper] = true;
    shot_place_again(s, shot, k, b->upper);
}
