/* swung.c: finds each way of her elbows or her knees by itself, and how far the joint has to swing on it for the way to bow by so much more than the shortest turn does.
 * In:     how she goes in the default outfit, in the frames of a line and some around them; which joint, and by how much more the ways are to bow
 * Out:    of each frame by how many radians the joint is swung round the line from shoulder to hand, or from hip to ankle; and what was done with each way
 * Test:   tests/2_change/test_change_round_ways.c
 *
 * A way is found, and its bow measured, by the code of ways.exe. On a way the joint swings out and back by A sin^2(pi u), where u is the share of the way that is gone: so it has no speed at either end, and is
 * fastest where the joint is. A is tried on each way by itself, to both sides; which side it is to be is settled after that.
 * The joint can only go round its line, and where that line lies in the way itself a swing takes it along the way and bows nothing. So a swing is held against one that goes straight across: it moves the joint
 * little further than that one would, and is not made if it brings less than half as much. A joint goes on a ball, on which the shortest turn is a bow already: so the longer the turn, the less even a swing that
 * is square to it brings. */
#include "swung.h"
#include "agreed.h"
#include "joints.h"
#include "memory.h"
#include "way_bow.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

enum { AROUND_IT = 60 };                             /* frames beyond both ends of the line that are looked at too, so that a way at an end is found as it is, and not cut off */
static const double LONG_ENOUGH = 0.15;              /* legs, as in 7_ways; in a shorter way nobody sees whether it is straight */
static const double HAS_A_SIDE = 0.01;               /* above the shortest turn, as a share of the straight line: a way that bows by more has a side of its own */
static const double TURNS_BACK = -0.5;               /* the cosine of 120 degrees: where two ways are turned against each other by more, the joint goes to and fro */
static const double GOES_BY = 0.35;                  /* the sine of 20 degrees, as for curve: a neighbour whose side lies closer to the way itself than that has no say */
static const double STRAIGHT = 15;                   /* degrees of bend; below that a swing goes nowhere */
static const double MAY_COME_NEAR[] = { 0, 0.01 };   /* m, of each joint: nearer to her spine or to the other knee than at the nearer end of the way. An elbow not at all, as her hair, her face and her chest are there */
static const double MOST_OF_NEED = 1.5;              /* times as far as the missing bow is high a joint may be moved: a swing that goes straight across needs 1 */
static const double MOST_MOVED = 0.06;               /* m, anywhere on a way: an elbow that goes further aside takes another pose */
static const double PAYS_FROM = 0.5;                 /* of how far it moves the joint a swing has to bow the way higher, or it is not made */
static const double WRIST_MAY = 5;                   /* degrees beyond what a wrist can, as more of it is told of when it is held */
static const double STAYS_CALM = 0.5;                /* of a jump: a joint changes its speed by no more within a frame, if it did not before */
const double MOST_SWUNG[] = { 40 / 57.29577951308232, 15 / 57.29577951308232 };    /* an elbow, a knee; further, an arm looks like a wing, and a knee leaves its foot. MOST_MOVED holds most of them before that */

/* ---- How she goes ---- */

/* One arm or one leg, as chest or pelvis sees it: the shoulder, the elbow and the hand, or hip, knee and ankle. */
struct limb_seen {                                   /* in a frame */
    struct vec from, line;                           /* the shoulder; from there to the hand, 1 long. Where the elbow is stands by itself */
    struct vec keeps_off, along;                     /* what the joint is not to come near: her spine, which goes on along that way, or the other knee, where along is 0 */
    struct vec behind;                               /* from her chest straight out of her back, 1 long; 0 for a leg */
    struct quat lower, end;                          /* how forearm and hand are turned */
    double bent, reach;                              /* degrees; from shoulder to elbow, in legs */
};
struct limb_goes {
    enum swung_joint joint;
    const struct skeleton *s;
    int side, count;
    struct limb_seen *is;                            /* of each frame */
    struct vec *at;                                  /* the elbow */
    double *legs, *speeds;                           /* as way_bow.h has them */
    struct point_way *found;                         /* all of its ways, short ones too */
    int found_count;
};

static struct limb_goes limb_goes_begin(enum swung_joint joint, const struct skeleton *s, int side, int count)
{
    return (struct limb_goes){ joint, s, side, count, room_for(count, sizeof(struct limb_seen)), room_for(count, sizeof(struct vec)), room_for(3 * (size_t)count, sizeof(double)), room_for(count, sizeof(double)), room_for(count, sizeof(struct point_way)), 0 };
}
static void limb_goes_end(struct limb_goes *l)
{
    free(l->is); free(l->at); free(l->legs); free(l->speeds); free(l->found);
}

static void see_limb(const struct danced *one, struct limb_goes *l, int f)
{
    const struct skeleton *s = l->s;
    const bool arm = l->joint == SWUNG_ELBOWS;
    const struct limb limb = limb_of(s, arm ? UPPER_ARM : THIGH, l->side);
    const int by = s->is[arm ? SPINE2 : PELVIS];
    const struct vec middle = danced_is_at(one, 0, by);
    const struct quat upright = back(danced_round(one, 0, by));
#define SEEN(bone_) turn_vec(upright, minus(danced_is_at(one, 0, bone_), middle))
    const struct vec end = SEEN(limb.end);
    l->is[f].from = SEEN(limb.upper);
    l->at[f] = SEEN(limb.lower);
    l->is[f].line = unit_vec(minus(end, l->is[f].from));
    l->is[f].keeps_off = SEEN(s->is[arm ? SPINE : on_side(CALF, !l->side)]);
    if (arm) {
        l->is[f].along = unit_vec(minus(SEEN(s->is[NECK]), l->is[f].keeps_off));
        l->is[f].behind = unit_vec(across(l->is[f].along, minus(SEEN(s->is[on_side(UPPER_ARM, RIGHT)]), SEEN(s->is[on_side(UPPER_ARM, LEFT)]))));    /* up her spine, then to her right shoulder: that way round, as the axes are left-handed */
    }
#undef SEEN
    l->is[f].lower = both(upright, danced_round(one, 0, limb.lower));
    l->is[f].end = both(upright, danced_round(one, 0, limb.end));
    l->is[f].reach = long_is(minus(l->at[f], l->is[f].from)) / s->leg;
    l->is[f].bent = acos(limit(inner(unit_vec(minus(l->at[f], l->is[f].from)), unit_vec(minus(end, l->at[f]))), -1, 1)) * DEGREES;
}

static void find_ways(struct limb_goes *l)
{
    struct vec *even = room_for(l->count, sizeof *even);
    joint_legs(l->at, l->count, l->s->leg, l->legs);
    joint_speeds(l->legs, l->count, l->speeds);
    point_even(l->at, l->count, even);
    l->found_count = point_ways(even, l->count, l->found);
    for (int k = 0; k < l->found_count; k++) l->found[k] = way_moving(l->speeds, l->found[k]);
    free(even);
}

/* ---- One way, swung ---- */

enum { STEPS = 40 };                                 /* in which a swing is tried: a degree of an elbow each */
enum try_ends { CANNOT_BE, DOES_NOT_PAY, CAN_BE };   /* her body cannot do it, or the joint would come where it is not to be; it hardly bows the way; it is good */
struct tried { double swing, over; bool gets_there; enum try_ends ends; };    /* swing: with its sign */
struct one_way {
    struct point_way in;
    bool asked, is_round;                            /* long enough and wholly in the line; and it bows as far as is asked for */
    double straight, over, shortest;
    double *share;                                   /* of each of its frames, how much of the swing is there */
    struct vec ahead, across;                        /* the way itself, and square to the ball on which the shortest turn lies: a bow goes to that side, or to the other */
    struct vec goes_to;                              /* where a swing above 0 takes the joint */
    double own_side;                                 /* how far it goes to the side of across by itself, m */
    struct tried to[SIDES];                          /* by a swing below 0, and above it */
};

static struct vec swung_at(const struct limb_goes *l, int f, double swing) { return plus(l->is[f].from, turn_vec(turn_of(times(l->is[f].line, swing)), minus(l->at[f], l->is[f].from))); }
/* By how many m a swing moves the joint in a frame. */
static double off_its_line(const struct limb_goes *l, int f) { return long_is(without(minus(l->at[f], l->is[f].from), l->is[f].line)); }
static double moves_joint(const struct limb_goes *l, const struct one_way *w, double swing)    /* where that is most */
{
    double most = 0;
    for (int f = w->in.from + 1; f < w->in.to; f++) most = fmax(most, 2 * off_its_line(l, f) * sin(fabs(swing) * w->share[f - w->in.from] / 2));
    return most;
}
static double may_swing(const struct limb_goes *l, const struct one_way *w, double least)    /* radians: by as much as the missing bow needs, and no further than an arm or a leg may */
{
    const double may_move = fmin(MOST_OF_NEED * (least - w->over) * w->straight * l->s->leg, MOST_MOVED);
    double most = MOST_SWUNG[l->joint];
    for (int f = w->in.from + 1; f < w->in.to; f++) {
        const double wide = 2 * off_its_line(l, f), share = w->share[f - w->in.from];
        if (wide * sin(most * share / 2) > may_move) most = 2 * asin(may_move / wide) / share;
    }
    return most;
}

static double stays_off(const struct limb_goes *l, int f, struct vec at) { return long_is(without(minus(at, l->is[f].keeps_off), l->is[f].along)); }    /* m */

static double over_with(const struct limb_goes *l, const struct one_way *w, double swing)    /* by how much more than the shortest turn it bows then, measured as in ways.exe */
{
    const int first = max(w->in.from - BOW_REACH, 0), last = min(w->in.to + BOW_REACH, l->count - 1), count = last - first + 1;
    struct vec *at = room_for(count, sizeof *at);
    double *legs = room_for(3 * (size_t)count, sizeof *legs);
    for (int f = first; f <= last; f++) at[f - first] = f > w->in.from && f < w->in.to ? swung_at(l, f, swing * w->share[f - w->in.from]) : l->at[f];
    joint_legs(at, count, l->s->leg, legs);
    const double bow = way_bow(legs, w->in.from - first, w->in.to - first);
    free(at);
    free(legs);
    return bow - w->shortest;
}

/* Whether the body can do that: no joint jumps by it, and no wrist and no ankle is bent further than it goes, or than it was. */
static bool body_can(const struct limb_goes *l, const struct one_way *w, double swing)
{
    const int end = l->s->is[on_side(l->joint == SWUNG_ELBOWS ? HAND : FOOT, l->side)];
    for (int f = max(w->in.from, 1); f <= min(w->in.to, l->count - 2); f++) {
        struct vec at[3];
        for (int k = 0; k < 3; k++) { const int i = f - 1 + k; at[k] = i > w->in.from && i < w->in.to ? swung_at(l, i, swing * w->share[i - w->in.from]) : l->at[i]; }
        const double was_sudden = long_is(plus(minus(l->at[f + 1], l->at[f]), minus(l->at[f - 1], l->at[f]))), is_sudden = long_is(plus(minus(at[2], at[1]), minus(at[0], at[1])));
        if (is_sudden > fmax(was_sudden, STAYS_CALM * PLACE_MAY_JUMP / 1000)) return false;
        const struct quat was = unit_quat(both(back(l->is[f].lower), l->is[f].end)), is = unit_quat(both(back(both(turn_of(times(l->is[f].line, swing * w->share[f - w->in.from])), l->is[f].lower)), l->is[f].end));
        if (l->joint == SWUNG_ELBOWS ? wrist_is_held(l->s, l->side, was, is) > fmax(WRIST_MAY, wrist_is_held(l->s, l->side, was, was)) : degrees_apart(is, l->s->turn[end]) > fmax(FOOT_MAY_BEND, degrees_apart(was, l->s->turn[end]))) return false;
    }
    return true;
}

/* Whether the joint would come nearer to her spine or her other knee than at the nearer end of the way, or an elbow further behind her than at the end that lies further back: there are her hair, her face and her chest. */
static bool goes_wrong(const struct limb_goes *l, const struct one_way *w, double swing)
{
    const int from = w->in.from, to = w->in.to;
    const double nearest = fmin(stays_off(l, from, l->at[from]), stays_off(l, to, l->at[to])) - MAY_COME_NEAR[l->joint];
    const double furthest_back = fmax(inner(l->at[from], l->is[from].behind), inner(l->at[to], l->is[to].behind));
    for (int f = from + 1; f < to; f++) {
        const struct vec at = swung_at(l, f, swing * w->share[f - from]);
        const double off = stays_off(l, f, at), back_by = inner(at, l->is[f].behind);
        if (off < nearest && off < stays_off(l, f, l->at[f])) return true;    /* where it is so near by itself already the swing is not to blame, unless it goes on */
        if (back_by > furthest_back && back_by > inner(l->at[f], l->is[f].behind)) return true;
    }
    return false;
}

/* The least swing to that side by which it bows enough; or, if none does that it may make, the one by which it bows the most. */
static struct tried try_side(const struct limb_goes *l, const struct one_way *w, double sign, double least)
{
    enum { HALVINGS = 12 };                          /* so the swing is known to a 4,000th of a step */
    struct tried best = { 0, w->over, false, CANNOT_BE };
    const double step = may_swing(l, w, least) / STEPS;
    for (int k = 1; k <= STEPS && !best.gets_there; k++) {
        double fits = sign * step * k, short_of = sign * step * (k - 1);
        if (!body_can(l, w, fits)) break;
        best.ends = DOES_NOT_PAY;
        const double over = over_with(l, w, fits);
        if (over < least) { if (over > best.over) best = (struct tried){ fits, over, false, DOES_NOT_PAY }; continue; }
        for (int i = 0; i < HALVINGS; i++) { const double half = (fits + short_of) / 2; if (over_with(l, w, half) >= least) fits = half; else short_of = half; }
        best = (struct tried){ fits, over_with(l, w, fits), true, DOES_NOT_PAY };
    }
    if (best.swing == 0) return best;
    if (goes_wrong(l, w, best.swing)) best.ends = CANNOT_BE;
    else if ((best.over - w->over) * w->straight * l->s->leg >= PAYS_FROM * moves_joint(l, w, best.swing)) best.ends = CAN_BE;
    return best;
}

static double lies_across(const struct limb_goes *l, const struct one_way *w)    /* the most that it is to that side of the ball's shortest turn, m */
{
    double most = 0;
    for (int f = w->in.from + 1; f < w->in.to; f++) { const double off = inner(minus(l->at[f], mix_vecs(l->at[w->in.from], l->at[w->in.to], w->share[f - w->in.from])), w->across); if (fabs(off) > fabs(most)) most = off; }
    return most;
}

static void work_out(const struct limb_goes *l, struct point_way in, struct frames line, double least, struct one_way *w)
{
    const int from = in.from, to = in.to;
    const double length = way_long(l->legs, from, to);
    double gone = 0, reach = 0;
    *w = (struct one_way){ .in = in, .share = room_for((size_t)to - from + 1, sizeof *w->share) };
    for (int f = from; f <= to; f++) {
        if (f > from) gone += way_long(l->legs, f - 1, f);
        w->share[f - from] = gone / length;          /* so much of the way is gone */
        reach += l->is[f].reach / (to - from + 1);
    }
    w->straight = way_straight(l->legs, from, to);
    w->shortest = shortest_bow(w->straight, reach);
    w->over = way_bow(l->legs, from, to) - w->shortest;
    w->ahead = unit_vec(minus(l->at[to], l->at[from]));
    w->across = unit_vec(across(minus(l->at[from], l->is[from].from), minus(l->at[to], l->is[to].from)));
    w->own_side = lies_across(l, w);
    for (int f = from; f <= to; f++) {
        const double sine = sin(HALF_ROUND * w->share[f - from]);
        w->share[f - from] = sine * sine;            /* so much of the swing is there */
        w->goes_to = plus_times(w->goes_to, across(l->is[f].line, minus(l->at[f], l->is[f].from)), w->share[f - from]);
    }
    w->asked = length > LONG_ENOUGH && from >= line.first && to <= line.last;
    w->is_round = w->over >= least;
    if (!w->asked || w->is_round) return;
    int middle = from;
    while (middle < to && w->share[middle - from] < 0.99) middle++;
    if (l->is[middle].bent < STRAIGHT) return;          /* it stays: a straight limb has no joint to swing */
    for (int side = 0; side < SIDES; side++) w->to[side] = try_side(l, w, side ? 1 : -1, least);
}

/* ---- To which side ---- */

/* What a neighbour says of the side: where the joint turns back it takes the other one, so that to and fro make a loop, and where it goes on the same. 0 if it says nothing. */
static double told_by(const struct one_way *w, const struct one_way *beside, struct vec its_side)
{
    const double to = inner(its_side, w->across) * (inner(w->ahead, beside->ahead) < TURNS_BACK ? -1 : 1);
    return fabs(to) > GOES_BY ? to : 0;
}
/* Which of both swings a way gets, if that one can be and pays. sides: of each way before this one to which side it bows, 1 long, or 0. */
static const struct tried *pick_side(const struct limb_goes *l, const struct one_way *ways, int count, int k, const struct vec *sides)
{
    const struct one_way *w = &ways[k];
    double to = w->over > HAS_A_SIDE ? w->own_side : 0;
    if (to == 0 && k > 0 && w->in.from - ways[k - 1].in.to <= WAY_SHORTEST) to = told_by(w, &ways[k - 1], sides[k - 1]);
    if (to == 0 && k + 1 < count && ways[k + 1].in.from - w->in.to <= WAY_SHORTEST) to = told_by(w, &ways[k + 1], sides[k + 1]);
    int side = to * inner(w->goes_to, w->across) > 0;
    if (to == 0) {                                   /* away from her body */
        const double little = MOST_SWUNG[l->joint] / STEPS;
        double off = 0;
        for (int f = w->in.from; f <= w->in.to; f++) off += stays_off(l, f, swung_at(l, f, little * w->share[f - w->in.from])) - stays_off(l, f, swung_at(l, f, -little * w->share[f - w->in.from]));
        side = off > 0;
    }
    if (w->to[side].ends == CANNOT_BE || w->to[side].swing == 0) side = !side;    /* nor does a side help to which no swing bows it at all; but where one does and does not pay, the other one would not go on where the neighbours do */
    return &w->to[side];
}

static void swing_limb(const struct limb_goes *l, struct frames line, int begins, double least, struct swung *swung)
{
    struct one_way *ways = room_for(l->found_count, sizeof *ways);
    struct vec *sides = room_for(l->found_count, sizeof *sides);
    int k;
#pragma omp parallel for schedule(dynamic, 1)
    for (k = 0; k < l->found_count; k++) work_out(l, l->found[k], line, least, &ways[k]);
    for (k = 0; k < l->found_count; k++) if (ways[k].over > HAS_A_SIDE) sides[k] = times(ways[k].across, ways[k].own_side < 0 ? -1 : 1);    /* before any is picked, as the next one counts too */
    for (k = 0; k < l->found_count; k++) {
        const struct one_way *w = &ways[k];
        const struct tried *takes = w->asked && !w->is_round ? pick_side(l, ways, l->found_count, k, sides) : NULL;
        const bool does_not_pay = takes && takes->ends == DOES_NOT_PAY;
        if (takes && takes->ends != CAN_BE) takes = NULL;
        for (int f = w->in.from + 1; takes && f < w->in.to; f++) swung->by[l->side][f - line.first] = takes->swing * w->share[f - w->in.from];
        if (takes) sides[k] = times(w->across, inner(w->goes_to, w->across) * takes->swing < 0 ? -1 : 1);
        if (w->asked) {
            swung->ways = more_room(swung->ways, swung->count, sizeof *swung->ways);
            swung->ways[swung->count++] = (struct swung_way){ l->side, { begins + w->in.from, begins + w->in.to }, w->is_round ? WAS_ROUND : takes && takes->gets_there ? IS_BOWED : FALLS_SHORT, does_not_pay, takes ? takes->swing : 0, takes ? moves_joint(l, w, takes->swing) : 0, w->over, takes ? takes->over : w->over };
        } else if (way_long(l->legs, w->in.from, w->in.to) > LONG_ENOUGH && w->in.to > line.first && w->in.from < line.last) swung->reach_out++;
    }
    for (k = 0; k < l->found_count; k++) free(ways[k].share);
    free(ways);
    free(sides);
}

void swung_find(const struct change *c, enum swung_joint joint, double least, struct swung *swung)
{
    const int count = c->count + 2 * AROUND_IT, begins = c->when.all.first - AROUND_IT;
    const struct frames line = { AROUND_IT, AROUND_IT + c->count - 1 };
    struct change in_default = *c;                   /* in another outfit some bones of an arm have a movement of their own and others borrow theirs: so all swing by what the default one says */
    struct limb_goes limbs[SIDES];
    int f, side;
    in_default.her = c->sources[c->dancer].bodies[0];
    in_default.all = c->all_in_default;
    *swung = (struct swung){ 0 };
    for (side = 0; side < SIDES; side++) limbs[side] = limb_goes_begin(joint, &in_default.her->s, side, count);
#pragma omp parallel for schedule(static)
    for (f = 0; f < count; f++) {
        struct danced one;
        const bool is_own = change_frame(&in_default, max(begins + f, c->sources[c->dancer].begins), &one);
        for (int i = 0; i < SIDES; i++) see_limb(&one, &limbs[i], f);
        if (is_own) danced_free(&one);
    }
    for (side = 0; side < SIDES; side++) {
        if (change_asks(c, (joint == SWUNG_ELBOWS ? CHANGES_LEFT_ARM : CHANGES_LEFT_LEG) + side)) {
            swung->by[side] = room_for(c->count, sizeof **swung->by);
            find_ways(&limbs[side]);
            swing_limb(&limbs[side], line, begins, least, swung);
        }
        limb_goes_end(&limbs[side]);
    }
}

void swung_free(struct swung *swung)
{
    free(swung->ways);
    for (int side = 0; side < SIDES; side++) free(swung->by[side]);
    *swung = (struct swung){ 0 };
}
