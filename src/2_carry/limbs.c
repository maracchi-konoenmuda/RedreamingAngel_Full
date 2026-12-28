/* limbs.c: what a reading has wrong of shoulders, elbows and wrists, put right by how the game's animators have them.
 * In:     how the bones are turned in the room, frame by frame
 * Out:    the same, with shoulders that go up with the arms, collarbones that do not twist, and elbows that bend one way only. The arms keep their directions
 * Test:   tests/2_carry/test_carry.c */
#include "limbs.h"
#include "dance_text.h"
#include "even.h"
#include "legs.h"
#include "memory.h"
#include "shoulder.h"
#include <stdlib.h>
#include <string.h>

/* ---- Shoulders ---- */

enum { ARM_STEP = 15, ARM_STEPS = 11, LEAST_FRAMES = 12 };    /* degrees; so many steps of them; and of fewer frames nothing usual is found */
static const double ARM_BESIDE = 11;                 /* degrees; frames in which an arm is no further from a step count for it */
static const double OWN_MOST = 12;                   /* degrees; so much higher or lower than usual at that height of her arm the dancer may have a shoulder */
static const double GOAL_EVENED = 2;                 /* frames */
static const double HIGH_ENOUGH = 26, HIGHER = 7;    /* degrees; beyond the first a shoulder goes up less and less, and never by more than the second */
enum { RAISE_TIMES = 4 }; static const double RAISE_BY = 1.15;    /* each time so many times of what is missing, as the arm's place moves with the shoulder */

struct upper_body { struct vec neck, spine, shoulder[SIDES], elbow[SIDES]; };

/* Where they are if her hips are in the middle of the room. */
static struct upper_body pose_upper(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], int f, struct vec *at, struct quat *round)
{
    struct quat hips = unit_quat(both(both(world[PELVIS][f], back(s->round[s->is[PELVIS]])), s->round[s->is[HIPS]]));
    for (int k = 0; k < s->needed_count; k++) {
        int i = s->needed[k], parent = s->parent[i], part = 0;
        while (part < PARTS_OF_BODY && s->is[part] != i) part++;
        at[i] = i == s->is[HIPS] || parent < 0 ? (struct vec){ 0 } : plus(at[parent], turn_vec(round[parent], s->place[i]));
        round[i] = part == HIPS ? hips : part < PARTS_OF_BODY && world[part] ? world[part][f] : parent < 0 ? s->turn[i] : unit_quat(both(round[parent], s->turn[i]));
    }
    struct upper_body u = { .neck = at[s->is[NECK]], .spine = at[s->is[SPINE1]] };
    for (int side = 0; side < SIDES; side++) { u.shoulder[side] = at[s->is[on_side(UPPER_ARM, side)]]; u.elbow[side] = at[s->is[on_side(FOREARM, side)]]; }
    return u;
}

static double lies(const struct upper_body *u, int side)    /* degrees; how far the shoulder is above the neck, seen along the back */
{
    return asin(limit(inner(unit_vec(minus(u->shoulder[side], u->neck)), unit_vec(minus(u->neck, u->spine))), -1, 1)) * DEGREES;
}
static double arm_high(const struct upper_body *u, int side)    /* degrees; 0 where it hangs */
{
    return acos(limit(-inner(unit_vec(minus(u->elbow[side], u->shoulder[side])), unit_vec(minus(u->neck, u->spine))), -1, 1)) * DEGREES;
}

/* How high the reading usually has a shoulder with the arm so high: step by step, and how many steps are known. */
static int usual_shoulder(const double *high, const double *read, int count, double *arms, double *shoulders)
{
    double *some = room_for(count, sizeof *some), middles[ARM_STEPS];
    int known = 0;
    for (int step = 1; step <= ARM_STEPS; step++) {
        int near_it = 0;
        for (int i = 0; i < count; i++) if (fabs(high[i] - step * ARM_STEP) < ARM_BESIDE) some[near_it++] = read[i];
        if (near_it <= LEAST_FRAMES) continue;
        arms[known] = step * ARM_STEP;
        middles[known++] = middle_of(some, near_it);
    }
    free(some);
    if (known) even_columns(middles, known, 1, 1, true, shoulders);
    return known;
}

void shoulders_raise(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], const double *share, double higher, int count)
{
    struct vec *at = room_for(s->count, sizeof *at);
    struct quat *round = room_for(s->count, sizeof *round);
    double *high = room_for(SIDES * (size_t)count, sizeof *high), *read = room_for(SIDES * (size_t)count, sizeof *read), *raw = room_for(count, sizeof *raw), *goal[SIDES];
    double arms[ARM_STEPS], shoulders[ARM_STEPS], built[SIDES];
    struct upper_body as_built = { .neck = s->at[s->is[NECK]], .spine = s->at[s->is[SPINE1]] };
    for (int side = 0; side < SIDES; side++) { as_built.shoulder[side] = s->at[s->is[on_side(UPPER_ARM, side)]]; built[side] = lies(&as_built, side); }
    for (int f = 0; f < count; f++) {
        struct upper_body u = pose_upper(s, world, f, at, round);
        for (int side = 0; side < SIDES; side++) { high[side * count + f] = arm_high(&u, side); read[side * count + f] = lies(&u, side) - built[side]; }
    }
    int known = usual_shoulder(high, read, SIDES * count, arms, shoulders);
    for (int side = 0; side < SIDES; side++) {
        goal[side] = room_for(count, sizeof *goal[side]);
        for (int f = 0; f < count; f++) {
            double arm = high[side * count + f], usual = known ? between(arm, arms, shoulders, known) : read[side * count + f];
            raw[f] = shoulder_rises(arm) + higher + limit(read[side * count + f] - usual, -OWN_MOST, OWN_MOST);
        }
        even_softly(raw, count, GOAL_EVENED, goal[side]);
        for (int f = 0; f < count; f++) {
            double over = goal[side][f] - higher - HIGH_ENOUGH;
            if (over > 0) goal[side][f] = higher + HIGH_ENOUGH + HIGHER * tanh(over / HIGHER);
        }
    }
    for (int time = 0; time < RAISE_TIMES; time++) for (int f = 0; f < count; f++) {
        struct upper_body u = pose_upper(s, world, f, at, round);
        for (int side = 0; side < SIDES; side++) {
            double lacks = (goal[side][f] - (lies(&u, side) - built[side])) * share[f];
            struct vec about = unit_vec(across(unit_vec(minus(u.shoulder[side], u.neck)), unit_vec(minus(u.neck, u.spine))));
            struct quat *collarbone = &world[on_side(CLAVICLE, side)][f];
            *collarbone = unit_quat(both(turn_of(times(about, lacks * RAISE_BY / DEGREES)), *collarbone));
        }
    }
    for (int side = 0; side < SIDES; side++) free(goal[side]);
    free(at);
    free(round);
    free(high);
    free(read);
    free(raw);
}

/* About its own length a collarbone turns no further than in the game's clips. */
void collarbones_limit(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], int count)
{
    static const double LEAST[SIDES] = { -15, -2 }, MOST[SIDES] = { 2, 15 }, SOFTLY = 3;    /* degrees */
    for (int side = 0; side < SIDES; side++) {
        int bone = s->is[on_side(CLAVICLE, side)], above = 0;
        while (above < PARTS_OF_BODY && s->is[above] != s->parent[bone]) above++;
        if (above == PARTS_OF_BODY || !world[above]) continue;
        double middle = (LEAST[side] + MOST[side]) / 2, half = (MOST[side] - LEAST[side]) / 2;
        for (int f = 0; f < count; f++) {
            struct quat own = both(world[above][f], s->turn[bone]), *now = &world[on_side(CLAVICLE, side)][f];
            struct vec line = line_of(both(back(own), *now));
            double off = line.x * DEGREES - middle, far = fabs(off);
            if (far > half - SOFTLY) off = copysign(half - SOFTLY + SOFTLY * tanh((far - half + SOFTLY) / SOFTLY), off);
            line.x = (middle + off) / DEGREES;
            *now = unit_quat(both(own, turn_of(line)));
        }
    }
}

/* ---- Elbows ---- */

static const double SURELY_BENT = 38;                /* degrees; so far bent an elbow shows by itself which way it bends */
static const double NEARLY_STRAIGHT = 14, KNOWN_OVER = 26;    /* degrees; from the first on it is known a little, and so many later wholly */
static const double KNOWN_EVENED = 2, HINGE_EVENED = 1.5, LEAST_KNOWN = 0.35;    /* frames, frames, of 1 */
static const double LEAST_BENT = 0.035;              /* radians; an arm is never straighter */

/* An elbow is a hinge about its z: the upper arm is turned round itself until bending alone brings the forearm where it is. What the forearm is twisted goes into the hand. */
static void hinge_elbow(const struct skeleton *s, struct quat *upper, struct quat *fore, int side, int count)
{
    const struct vec hinge = { 0, 0, 1 };
    struct vec along_upper = unit_vec(s->place[s->is[on_side(FOREARM, side)]]), along_fore = unit_vec(s->place[s->is[on_side(HAND, side)]]);
    double way = copysign(1, across(along_upper, turn_vec(turn_of(times(hinge, 0.5)), along_fore)).z), straight = atan2(along_fore.y, along_fore.x), all_x = 0, all_y = 0;
    double *off = room_for(count, sizeof *off), *known = room_for(count, sizeof *known), *a = room_for(count, sizeof *a), *b = room_for(count, sizeof *b);
    for (int f = 0; f < count; f++) {
        struct vec u = turn_vec(upper[f], along_upper), v = turn_vec(fore[f], along_fore), c = across(u, v);
        struct vec is = times(unit_vec(plus(c, (struct vec){ 1e-9, 1e-9, 1e-9 })), way), read = unit_vec(without(turn_vec(upper[f], hinge), u));
        double bent = atan2(long_is(c), inner(u, v)) * DEGREES;
        off[f] = atan2(inner(is, across(u, read)), inner(is, read));
        known[f] = eased((bent - NEARLY_STRAIGHT) / KNOWN_OVER);
        if (bent > SURELY_BENT) { all_x += cos(off[f]); all_y += sin(off[f]); }
    }
    double usual = all_x != 0 || all_y != 0 ? atan2(all_y, all_x) : 0;
    for (int f = 0; f < count; f++) off[f] = same_round(off[f] - usual) * known[f];
    even_softly(off, count, KNOWN_EVENED, a);
    even_softly(known, count, KNOWN_EVENED, b);
    for (int f = 0; f < count; f++) a[f] /= fmax(b[f], LEAST_KNOWN);
    even_softly(a, count, HINGE_EVENED, off);
    struct quat of_bone = back(turn_of_two(along_upper, hinge));
    for (int f = 0; f < count; f++) {
        struct vec u = turn_vec(upper[f], along_upper), v = turn_vec(fore[f], along_fore), read = unit_vec(without(turn_vec(upper[f], hinge), u));
        struct vec about = plus(times(read, cos(usual + off[f])), times(across(u, read), sin(usual + off[f])));
        struct quat now = unit_quat(both(turn_of_two(u, about), of_bone));
        struct vec inside = turn_vec(back(now), v);
        double bend = way * fmax(way * same_round(atan2(inside.y, inside.x) - straight), LEAST_BENT);
        upper[f] = now;
        fore[f] = unit_quat(both(now, turn_of(times(hinge, bend))));
    }
    free(off);
    free(known);
    free(a);
    free(b);
}

void elbows_as_hinges(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], int count)
{
    for (int side = 0; side < SIDES; side++) hinge_elbow(s, world[on_side(UPPER_ARM, side)], world[on_side(FOREARM, side)], side, count);
}

/* ---- Calm turns ---- */

void turns_same_way_round(struct quat *turns, int count) { for (int f = 1; f < count; f++) turns[f] = near_to(turns[f], turns[f - 1]); }

void turns_calm(struct quat *turns, int count, double seconds)
{
    enum { SPEED_AROUND = 3, SHARE_AROUND = 6 };                /* frames before and after */
    static const double RESTS = 40, FASTER = 160;               /* degrees a second: slower than the first it only shakes, and is wholly calmed; so many faster it is danced, and stays as it is */
    double width = seconds * FRAMES_A_SECOND, mean[2 * SPEED_AROUND + 1], ends[2 * SHARE_AROUND + 1];
    int reach = (int)(width * 2);
    double *weights = room_for(2 * (size_t)reach + 1, sizeof *weights), *speed = room_for(count, sizeof *speed), *share = room_for(count, sizeof *share);
    struct quat *smooth = room_for(count, sizeof *smooth);
    for (int k = -reach; k <= reach; k++) weights[k + reach] = exp(-0.5 * (k / width) * (k / width));
    for (int k = 0; k <= 2 * SPEED_AROUND; k++) mean[k] = 1;
    bell(ends, 2 * SHARE_AROUND + 1);
    turns_same_way_round(turns, count);
    even_by(&turns->x, count, 4, weights, reach, true, &smooth->x);
    for (int f = 1; f < count; f++) speed[f] = 2 * acos(limit(fabs(alike(turns[f], turns[f - 1])), 0, 1)) * DEGREES * FRAMES_A_SECOND;
    even_by(speed, count, 1, mean, SPEED_AROUND, true, share);
    for (int f = 0; f < count; f++) speed[f] = 1 - limit((share[f] - RESTS) / FASTER, 0, 1);
    even_by(speed, count, 1, ends, SHARE_AROUND, true, share);
    for (int f = 0; f < count; f++) turns[f] = mix_quats(turns[f], unit_quat(smooth[f]), share[f]);
    free(weights);
    free(speed);
    free(share);
    free(smooth);
}
