/* onto_stored.c: step 1: a reading goes onto the skeleton that the movement is stored on, and gives way at both ends to what is there.
 * In:     what was read of all dancers in a stretch; the movement as it is
 * Out:    the movement in that stretch
 * Test:   tests/2_carry/test_carry.c */
#include "onto_stored.h"
#include "even.h"
#include "feet.h"
#include "flights.h"
#include "heel.h"
#include "legs.h"
#include "limbs.h"
#include "memory.h"
#include "soles.h"
#include "ways.h"
#include <stdlib.h>
#include <string.h>

/* All these numbers are those of the earlier project, which gives no reason for their size; the accepted sections were made with them.
 * Coming in or going out over fewer frames she is seen to be pulled from the one dance into the other, over more less of the section is as it was read. */
static const double COMES_FROM = IN_FROM, COMES = IN_OVER, GOES = OUT_FROM, GONE_BEFORE = OUT_BEFORE;
static const double GOES_LATER = 0.6;                                          /* of how much later a bone comes in than her hips. By 1 the hands would not be gone by the end */
static const double HAND_CALMED = 0.035;                                       /* s; an upper arm half as much. By more a quick hand gets round corners, by less it goes on shaking */
enum { STANDS_AT_LEAST = 6, STEPS_AT_LEAST = 6 };                              /* frames: a shorter stand near the edge does not hold a foot back, and after a later one no time is left for a step */
enum { SPEED_IN = 12, SPEED_OUT = 10, SPEED_LASTS = 18 };                      /* frames in which what is left of a difference at the edges goes, and of another speed there: over fewer it is seen as a jerk */

/* So many frames after her hips each bone goes over, hips first and hands last. */
static double comes_later(int part)
{
    static const double LATER[OF_ONE_SIDE] = { [SPINE] = 1, [SPINE1] = 2, [SPINE2] = 3, [NECK] = 5, [HEAD] = 7, [CLAVICLE] = 4, [UPPER_ARM] = 5, [FOREARM] = 7, [HAND] = 9 };
    return LATER[part < OF_ONE_SIDE ? part : part - OF_ONE_SIDE + THIGH];
}
static double how_much(struct stretch of, int part, int f)    /* the reading counts, of 1 */
{
    double later = comes_later(part), share = 1;
    if (!of.free_in) share *= eased((f - COMES_FROM - later) / COMES);
    if (!of.free_out) share *= 1 - eased((f - (of.count - GOES) - later * GOES_LATER) / (GOES - GONE_BEFORE));
    return share;
}

/* ---- How the stored figure stands ---- */

struct figure {
    const struct skeleton *s;
    struct vec *still;                   /* m; where her bones are in the clip in which she stands, its first frame */
    double lift;                         /* m; how much higher her feet are then than as she was built */
};

static void take_figure(const struct stored *stored, struct figure *figure)
{
    const struct skeleton *s = &stored->skeleton;
    struct quat *round = room_for(s->count, sizeof *round);
    *figure = (struct figure){ s, room_for(s->count, sizeof *figure->still) };
    skeleton_pose(s, &stored->clips[0], 0, figure->still, round);
    for (int side = 0; side < SIDES; side++) figure->lift += (figure->still[s->is[on_side(FOOT, side)]].y - s->at[s->is[on_side(FOOT, side)]].y) / SIDES;
    free(round);
}

/* As the dancer stands in the game, on the stored skeleton: what of her soles is on the floor. */
static void take_soles(const struct figure *figure, const struct on_stage *who, struct soles *soles)
{
    static const double HEEL_BEHIND = 0.35;                  /* of the way from ankle to ball */
    const struct skeleton *s = figure->s, *own = &who->skeleton;
    struct vec *place = room_for(s->count, sizeof *place), *at = room_for(s->count, sizeof *at);
    struct quat *turn = room_for(s->count, sizeof *turn), *round = room_for(s->count, sizeof *round);
    for (int i = 0; i < s->count; i++) { place[i] = s->place[i]; turn[i] = s->turn[i]; }
    for (int part = 0; part < EYE; part++) for (int side = 0; side < (part < THIGH ? 1 : SIDES); side++) {
        int bone = part < THIGH ? part : on_side(part, side);
        turn[s->is[bone]] = turn_in(own, &who->stands, own->is[bone], 0);
    }
    place[s->is[HIPS]] = times(place_of(own, &who->stands, own->is[HIPS], 0), 1 / who->larger);
    skeleton_follow(s, place, turn, at, round);
    double high = 0;
    for (int side = 0; side < SIDES; side++) high += (figure->still[s->is[on_side(FOOT, side)]].y - at[s->is[on_side(FOOT, side)]].y) / SIDES;
    for (int side = 0; side < SIDES; side++) {
        int foot = s->is[on_side(FOOT, side)];
        struct vec ankle = plus_times(at[foot], UPWARDS, high), ball = plus_times(at[s->is[on_side(TOE, side)]], UPWARDS, high), ahead = minus(ball, ankle);
        struct vec under[2] = { { ball.x, 0, ball.z }, { ankle.x - ahead.x * HEEL_BEHIND, 0, ankle.z - ahead.z * HEEL_BEHIND } };
        for (int spot = 0; spot < 2; spot++) soles->spots[side][spot] = turn_vec(back(round[foot]), minus(under[spot], ankle));
    }
    free(place);
    free(at);
    free(turn);
    free(round);
}

/* ---- What is read, turned onto the skeleton ---- */

/* The reading says how far a bone is turned from a figure with its arms held out. */
static struct quat held_out(const struct skeleton *s, int part)
{
    static const struct { enum part_of_body part, next; } ARM[] = { { UPPER_ARM, FOREARM }, { FOREARM, HAND }, { HAND, FINGER } };
    for (int side = 0; side < SIDES; side++) for (int i = 0; i < _countof(ARM); i++)
        if (part == on_side(ARM[i].part, side)) return shortest(minus(s->at[s->is[on_side(ARM[i].next, side)]], s->at[s->is[part]]), (struct vec){ side == LEFT ? -1 : 1, 0, 0 });
    return NO_TURN;
}

/* How each part is turned in the room; near the ends it goes over into the movement as it is. NULL for one that goes by what it hangs on. */
static void take_world(const struct skeleton *s, const struct taken *t, struct quat *const as_it_is[PARTS_OF_BODY], struct stretch of, struct quat *world[PARTS_OF_BODY])
{
    for (int part = 0; part < PARTS_OF_BODY; part++) {
        const struct quat *read = t->turns[part];
        if (!read) continue;
        struct quat own = both(held_out(s, part), s->round[s->is[part]]);
        world[part] = room_for(t->count, sizeof *world[part]);
        for (int f = 0; f < t->count; f++) world[part][f] = unit_quat(both(read[f], own));
        turns_same_way_round(world[part], t->count);
        for (int f = 0; f < t->count; f++) world[part][f] = mix_quats(as_it_is[part][f], world[part][f], how_much(of, part, f));
    }
}

/* ---- Hips and feet ---- */

struct legs_at { struct vec *hips, *ankles[SIDES], *balls[SIDES], *offs[SIDES]; };    /* m; balls: of the dancer's feet, which are not as long as ours; offs: from the hips to where the thighs begin */

static void legs_begin(struct legs_at *l, int count)
{
    l->hips = room_for(count, sizeof *l->hips);
    for (int side = 0; side < SIDES; side++) { l->ankles[side] = room_for(count, sizeof *l->ankles[side]); l->balls[side] = room_for(count, sizeof *l->balls[side]); l->offs[side] = room_for(count, sizeof *l->offs[side]); }
}
static void legs_end(struct legs_at *l)
{
    free(l->hips);
    for (int side = 0; side < SIDES; side++) { free(l->ankles[side]); free(l->balls[side]); free(l->offs[side]); }
}

/* As large as the stored figure's legs are, and on the floor. */
static struct vec as_read(const struct on_stage *who, const struct figure *figure, const struct vec *added, int joint, int f)
{
    double larger = leg_long(figure->s, LEFT) / READ_LEG;
    double high = figure->s->at[figure->s->is[on_side(FOOT, LEFT)]].y + figure->lift;
    struct vec v = who->taken.joints[joint][f], by = times(minus(added[f], who->mark), 1 / who->larger);
    return (struct vec){ v.x * larger + by.x, high + larger * (v.y - READ_ANKLE * who->taken.feet), v.z * larger + by.z };
}

/* A foot that the dance's text has elsewhere: all of a stand is as far off as she is in its middle, and the step before takes the foot there. So it does not slide, and each step is as much longer as is wanted. */
static void feet_elsewhere(const struct stands *stands, const struct vec *elsewhere, int count, struct vec *foot)
{
    if (!stands->count) { memcpy(foot, elsewhere, count * sizeof *foot); return; }
    for (int f = 0, next = 0; f < count; f++) {
        while (next < stands->count && stands->runs[next].after <= f) next++;
        struct run to = stands->runs[min(next, stands->count - 1)], from = stands->runs[max(next - 1, 0)];
        double gone = f >= to.first ? 1 : eased((double)(f - from.after) / (to.first - from.after));
        foot[f] = mix_vecs(elsewhere[(from.first + from.after) / 2], elsewhere[(to.first + to.after) / 2], next ? gone : 1);
    }
}

static void take_legs(const struct on_stage *who, const struct figure *figure, const struct way *way, const struct stands stands[SIDES], const struct quat *pelvis, struct legs_at *l)
{
    struct vec *foot = room_for(who->taken.count, sizeof *foot);
    const struct skeleton *s = figure->s;
    struct quat built = back(s->round[s->is[PELVIS]]);
    for (int f = 0; f < who->taken.count; f++) {
        struct vec hips = { 0 };
        for (int side = 0; side < SIDES; side++) {
            l->offs[side][f] = turn_vec(both(pelvis[f], built), minus(s->at[s->is[on_side(THIGH, side)]], s->at[s->is[PELVIS]]));
            hips = plus(hips, minus(as_read(who, figure, way->added, leg_on(AT_LEG, side), f), l->offs[side][f]));
        }
        l->hips[f] = times(hips, 1.0 / SIDES);
    }
    for (int side = 0; side < SIDES; side++) {
        feet_elsewhere(&stands[side], way->elsewhere, who->taken.count, foot);
        for (int f = 0; f < who->taken.count; f++) {
            foot[f] = plus(minus(way->added[f], way->elsewhere[f]), foot[f]);
            l->ankles[side][f] = as_read(who, figure, foot, leg_on(AT_ANKLE, side), f);
            l->balls[side][f] = as_read(who, figure, foot, leg_on(AT_BALL, side), f);
        }
    }
    free(foot);
}

/* The floor holds a foot that stands, and lets go of it as it leaves: the heel then goes up as the dancer's does, however low the foot is. If it were let go at once, the foot would snap round.
 * A foot that rests while the other one carries her is free too, and goes onto the tip of its shoe. It does so if its heel is up by so much more than the other's. */
enum { LETS_HEEL_GO = 6 };                                   /* frames after a stand, and before the next one */
static const double BOTH_CARRY = 15, ONE_CARRIES = 30;       /* degrees; up to the first a dancer turns on both balls, or just goes over from one foot to the other */
static const double FREE_EVENED = 2;                         /* frames */

/* How much of 1 a foot is in one of its stands, frame by frame. */
static double *in_stand(const struct stands *stands, int count)
{
    double *holds = room_for(count, sizeof *holds);
    for (int i = 0; i < stands->count; i++) for (int f = max(stands->runs[i].first - LETS_HEEL_GO, 0); f < min(stands->runs[i].after + LETS_HEEL_GO, count); f++) {
        int away = max(max(stands->runs[i].first - f, f - (stands->runs[i].after - 1)), 0);
        holds[f] = fmax(holds[f], fades(away, 0, LETS_HEEL_GO + 1));
    }
    return holds;
}

/* How much of 1 the floor holds each foot. */
static void floor_holds(const struct taken *t, const struct stands stands[SIDES], double *holds[SIDES])
{
    int n = t->count;
    double *down[SIDES], *rests = room_for(n, sizeof *rests), *even = room_for(n, sizeof *even);
    for (int side = 0; side < SIDES; side++) { down[side] = in_stand(&stands[side], n); holds[side] = room_for(n, sizeof *holds[side]); }
    for (int side = 0; side < SIDES; side++) {
        for (int f = 0; f < n; f++) {
            double more = (foot_tipped(t->turns[on_side(FOOT, side)][f]) - foot_tipped(t->turns[on_side(FOOT, 1 - side)][f])) * DEGREES;
            rests[f] = down[1 - side][f] * (1 - fades(more, BOTH_CARRY, ONE_CARRIES));
        }
        even_softly(rests, n, FREE_EVENED, even);
        for (int f = 0; f < n; f++) holds[side][f] = down[side][f] * (1 - even[f]);
    }
    for (int side = 0; side < SIDES; side++) free(down[side]);
    free(rests);
    free(even);
}

/* Feet of the reading, before they go over into the movement as it is. */
static void hold_heels(const struct skeleton *s, struct taken *t, double *const holds[SIDES])
{
    for (int side = 0; side < SIDES; side++) {
        struct quat *turns = t->turns[on_side(FOOT, side)], built = s->round[s->is[on_side(FOOT, side)]];
        for (int f = 0; f < t->count; f++) turns[f] = unit_quat(both(heel_held(s, side, both(turns[f], built), holds[side][f], NULL), back(built)));
    }
}

/* ---- The movement as it is, in the room ---- */

struct as_it_is { struct vec *hips, *ankles[SIDES]; struct quat *world[PARTS_OF_BODY]; struct ends ends; };

enum { FIRST_ONES = 4 };                                     /* frames */

/* How high the ball of a foot is that stands: the middle one of the first frames, of the feet that do stand there. Most of the time one of them
 * stands, so the middle height of the lower one, over the whole stretch, tells which those are; and if none does, it is taken itself. */
static double balls_floor(struct vec balls[SIDES][FIRST_ONES], const double *lower, int n)
{
    double some = middle_of(lower, n), high[SIDES * FIRST_ONES];
    int count = 0;
    for (int side = 0; side < SIDES; side++) for (int f = 0; f < FIRST_ONES; f++) if (balls[side][f].y < some + FOOT_IS_UP) high[count++] = balls[side][f].y;
    return count ? middle_of(high, count) : some;
}

static void take_as_it_is(const struct skeleton *s, const struct moves *m, struct as_it_is *is)
{
    struct vec *at = room_for(s->count, sizeof *at), first[SIDES][FIRST_ONES] = { 0 };
    struct quat *round = room_for(s->count, sizeof *round);
    int n = m->frames;
    double *lower = room_for(n, sizeof *lower);              /* m; how high the lower one of the two balls is */
    *is = (struct as_it_is){ .hips = room_for(n, sizeof *is->hips) };
    for (int side = 0; side < SIDES; side++) is->ankles[side] = room_for(n, sizeof *is->ankles[side]);
    for (int part = 0; part < PARTS_OF_BODY; part++) is->world[part] = room_for(n, sizeof *is->world[part]);
    for (int f = 0; f < n; f++) {
        skeleton_pose(s, m, f, at, round);
        is->hips[f] = at[s->is[PELVIS]];
        for (int part = 0; part < PARTS_OF_BODY; part++) is->world[part][f] = round[s->is[part]];
        for (int side = 0; side < SIDES; side++) {
            struct vec ball = at[s->is[on_side(TOE, side)]];
            is->ankles[side][f] = at[s->is[on_side(FOOT, side)]];
            if (f < FIRST_ONES) first[side][f] = ball;
            lower[f] = side ? fmin(lower[f], ball.y) : ball.y;
            if (!f) is->ends.first[side] = ball;
            is->ends.last[side] = ball;
        }
    }
    is->ends.floor = balls_floor(first, lower, n);
    free(lower);
    for (int part = 0; part < PARTS_OF_BODY; part++) turns_same_way_round(is->world[part], n);
    free(at);
    free(round);
}
static void as_it_is_end(struct as_it_is *is)
{
    free(is->hips);
    for (int side = 0; side < SIDES; side++) free(is->ankles[side]);
    for (int part = 0; part < PARTS_OF_BODY; part++) free(is->world[part]);
}

/* ---- The edges ---- */

/* How much is left of a difference so many frames after the edge; and how far one goes on that was as fast as one a frame. */
static double left_of(int after, int takes) { double x = fmin((double)after / takes, 1); return (1 - x) * (1 - x) * (1 + 2 * x); }
static double goes_on(int after, int takes) { double x = fmin((double)after / min(takes, SPEED_LASTS), 1); return after * (1 - x) * (1 - x); }

/* Frame by frame from an edge on, going so many frames each time: it begins as it was there, and as fast. edge: the frame there; before: the one before that. */
static void turns_from(struct quat *turns, int count, int step, struct quat edge, struct quat before, int takes)
{
    struct vec off = line_of(both(edge, back(turns[0]))), fast = line_of(both(edge, back(before)));
    for (int f = 0; f < min(takes, count); f++) turns[f * step] = unit_quat(both(turn_of(plus(times(off, left_of(f + 1, takes)), times(fast, goes_on(f + 1, takes)))), turns[f * step]));
}
static void places_from(struct vec *places, int count, int step, struct vec edge, struct vec before, int takes)
{
    struct vec off = minus(edge, places[0]), fast = minus(edge, before);
    for (int f = 0; f < min(takes, count); f++) places[f * step] = plus(places[f * step], plus(times(off, left_of(f + 1, takes)), times(fast, goes_on(f + 1, takes))));
}

static void join_edges(struct on_stage *who, const struct skeleton *s, const struct beside *beside, struct stretch of)
{
    struct moves near_by;                                   /* two frames before the stretch, and two after it */
    int n = of.count, last = n - 1;
    movement_take(&who->movement, s, of.first - 2, n + 4, &near_by);
    for (int i = 0; i < s->count; i++) {
        if (!who->moved[i] || beside_has(beside, i) || !who->moves.turns[i]) continue;
        const struct quat *is = near_by.turns[i];
        if (!of.free_out) turns_from(who->moves.turns[i] + last, n, -1, is[n + 2], is[n + 3], SPEED_OUT);
        if (!of.free_in) turns_from(who->moves.turns[i], n, 1, is[1], is[0], SPEED_IN);
    }
    int hips = s->is[HIPS];
    const struct vec *is = near_by.places[hips];
    if (!of.free_out) places_from(who->moves.places[hips] + last, n, -1, is[n + 2], is[n + 3], SPEED_OUT);
    if (!of.free_in) places_from(who->moves.places[hips], n, 1, is[1], is[0], SPEED_IN);
    moves_free(&near_by);
}

/* ---- One dancer ---- */

static void put_turns(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], struct on_stage *who)
{
    int n = who->taken.count;
    struct quat *hips = room_for(n, sizeof *hips);
    for (int f = 0; f < n; f++) hips[f] = both(both(world[PELVIS][f], back(s->round[s->is[PELVIS]])), s->round[s->is[HIPS]]);
    for (int part = 0; part < PARTS_OF_BODY; part++) {
        const struct quat *own = part == HIPS ? hips : world[part], *above = NULL;
        if (!own) continue;
        int bone = s->is[part];
        for (int other = 0; other < PARTS_OF_BODY; other++) if (s->is[other] == s->parent[bone]) above = other == HIPS ? hips : world[other];
        struct quat *to = moves_turn(&who->moves, s, bone);
        for (int f = 0; f < n; f++) to[f] = unit_quat(above ? both(back(above[f]), own[f]) : own[f]);
        turns_same_way_round(to, n);
        who->moved[bone] = true;
    }
    free(hips);
}

/* How much a foot goes by the movement as it is towards the end of the stretch: nothing while it stands, or it would slide; it goes over with the step that it takes after its last stand.
 * feet_set_down has already put the last of its stands to where the other movement has it, if it is still there at the end. all: how much she does otherwise. */
static double foot_over(const struct stands *feet, struct stretch of, int f, double all)
{
    int n = of.count, left = -1;                             /* the frame in which it stands for the last time before it goes over */
    if (of.free_out) return 0;
    for (int i = 0; i < feet->count; i++) {
        struct run r = feet->runs[i];
        if (r.after - r.first < STANDS_AT_LEAST) continue;
        if (r.after > n - STEPS_AT_LEAST) return 0;
        left = r.after - 1;
    }
    return left < n - GOES ? all : eased((double)(f - left) / (n - 1 - left));
}

static void carry_one(struct on_stage *who, const struct figure *figure, const struct beside *beside, struct stretch of, const struct way *way)
{
    const struct skeleton *s = figure->s;
    struct quat *world[PARTS_OF_BODY] = { 0 };
    struct as_it_is is;
    struct legs_at l;
    struct stands stands[SIDES] = { 0 };
    struct soles soles;
    int n = of.count;
    double *share = room_for(n, sizeof *share), *holds[SIDES];

    movement_take(&who->movement, s, of.first, n, &who->moves);
    who->moved = room_for(s->count, sizeof *who->moved);
    take_as_it_is(s, &who->moves, &is);
    stands_find(&who->taken, leg_long(s, LEFT) / READ_LEG, &who->said, stands);
    floor_holds(&who->taken, stands, holds);
    hold_heels(s, &who->taken, holds);
    take_world(s, &who->taken, is.world, of, world);
    for (int f = 0; f < n; f++) share[f] = how_much(of, CLAVICLE, f);
    shoulders_raise(s, world, share, who->shoulders, n);
    collarbones_limit(s, world, n);
    elbows_as_hinges(s, world, n);

    legs_begin(&l, n);
    take_legs(who, figure, way, stands, world[PELVIS], &l);
    who->stance = feet_set_down(s, l.ankles, l.balls, l.hips, (struct quat *[SIDES]){ world[on_side(FOOT, LEFT)], world[on_side(FOOT, RIGHT)] }, who->taken.fast, stands, &is.ends, &who->said);
    for (int f = 0; f < n; f++) {
        double begins = of.free_in ? 0 : 1 - eased((f - COMES_FROM) / COMES), ends = of.free_out ? 0 : eased((f - (n - GOES)) / (GOES - GONE_BEFORE));
        l.hips[f] = plus(times(l.hips[f], 1 - begins - ends), times(is.hips[f], begins + ends));
        for (int side = 0; side < SIDES; side++) l.ankles[side][f] = mix_vecs(l.ankles[side][f], is.ankles[side][f], foot_over(&stands[side], of, f, ends));
    }
    hips_over_feet(s, l.hips, l.offs, l.ankles, n);
    hips_within_reach(s, l.hips, l.offs, l.ankles, n);
    for (int side = 0; side < SIDES; side++) {
        struct quat *thigh = world[on_side(THIGH, side)], *calf = world[on_side(CALF, side)] = room_for(n, sizeof *calf);
        struct quat *foot = world[on_side(FOOT, side)], *toes = world[on_side(TOE, side)];
        for (int f = 0; f < n; f++) {
            leg_bend(s, side, &thigh[f], &calf[f], plus(l.hips[f], l.offs[side][f]), l.ankles[side][f]);
            foot[f] = foot_hangs(s, side, foot[f], calf[f], (1 - holds[side][f]) * how_much(of, on_side(FOOT, side), f));
            if (how_much(of, on_side(TOE, side), f) > 0) toes[f] = toes_with_foot(s, side, toes[f], foot[f]);
        }
    }
    put_turns(s, world, who);
    for (int side = 0; side < SIDES; side++) for (int part = UPPER_ARM; part <= HAND; part++)
        turns_calm(moves_turn(&who->moves, s, s->is[on_side(part, side)]), n, part == UPPER_ARM ? HAND_CALMED / 2 : HAND_CALMED);
    memcpy(moves_place(&who->moves, s, s->is[HIPS]), l.hips, n * sizeof *l.hips);
    take_soles(figure, who, &soles);
    stand_on_feet(s, &who->moves, &soles, &who->said);
    for (int i = 0; i < s->count; i++) {
        if (beside_has(beside, i)) who->moved[i] = true;
        if (who->moved[i] && who->moves.turns[i]) turns_same_way_round(who->moves.turns[i], n);
    }
    join_edges(who, s, beside, of);
    beside_follow(beside, s, &who->moves);

    for (int part = 0; part < PARTS_OF_BODY; part++) free(world[part]);
    as_it_is_end(&is);
    legs_end(&l);
    stands_free(stands);
    for (int side = 0; side < SIDES; side++) free(holds[side]);
    free(share);
}

void onto_stored(struct on_stage *all, int count, const struct stored *stored, const struct beside *beside, struct stretch of, const struct dance_text *text)
{
    struct figure figure;
    struct way ways[MOST_DANCERS];
    take_figure(stored, &figure);
    for (int i = 0; i < count; i++) {
        struct moves ends[2];
        struct stands stands[SIDES] = { 0 };
        stands_find(&all[i].taken, leg_long(&stored->skeleton, LEFT) / READ_LEG, &all[i].said, stands);
        flights_even(&all[i].taken, stands);
        soles_hold(&all[i].taken, stands);
        stands_free(stands);
        int hips = stored->skeleton.is[HIPS];
        movement_take(&all[i].movement, &stored->skeleton, of.first, 1, &ends[0]);
        movement_take(&all[i].movement, &stored->skeleton, of.first + of.count, 1, &ends[1]);
        ways[i] = (struct way){ .dancer = i, .hips = all[i].taken.joints[AT_HIPS], .strides = leg_long(&stored->skeleton, LEFT) / READ_LEG * all[i].larger, .legs = all[i].taken.legs_rounded, .larger = all[i].larger,
                                .before = plus_times(all[i].mark, ends[0].places[hips][0], all[i].larger), .after = plus_times(all[i].mark, ends[1].places[hips][0], all[i].larger) };
        moves_free(&ends[0]);
        moves_free(&ends[1]);
    }
    ways_find(ways, count, of, text);
    int i;    /* OpenMP gives each core one of its own */
#pragma omp parallel for schedule(dynamic, 1)
    for (i = 0; i < count; i++) carry_one(&all[i], &figure, beside, of, &ways[i]);
    for (i = 0; i < count; i++) { free(ways[i].added); free(ways[i].elsewhere); }
    free(figure.still);
}
