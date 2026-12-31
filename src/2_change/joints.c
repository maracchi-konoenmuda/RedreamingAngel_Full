/* joints.c: how far her joints bend: knees and elbows one way, and wrists no further than a wrist can.
 * In:     how she went, and how she goes with a change
 * Out:    the same, held where a joint would bend further than it can; and how a hand lies on its forearm, in words that somebody can think in
 * Test:   tests/2_change/test_change_hands.c
 *         Knees and elbows are tested by tests/2_change/test_change_limits.c. */
#include "joints.h"
#include "agreed.h"
#include <stdlib.h>

static const char *const SIDE[SIDES] = { "left", "right" };
enum { TOLD = 5, MOST_HELD = 45 };                    /* degrees; less is nothing that anybody sees, and more is no longer the movement that was asked for */

/* ---- Held ---- */

static double held(double x, double soft)             /* degrees beyond a limit, softly kept above 0; soft: within so many of it that begins */
{
    return x >= soft ? x : x <= -soft ? 0 : (x + soft) * (x + soft) / (4 * soft);
}
/* A joint that was bent further than that already may stay so, but goes no further. */
static double hold_between(double before, double now, double least, double most, double soft)
{
    double low = fmax(now, held(now - least, soft) + least - fmax(held(before - least, soft) + least - before, 0)), high = most - held(most - low, soft) + fmax(held(most - before, soft) - most + before, 0);
    return fmin(low, high);
}

/* ---- Knees and elbows ---- */

static double bends(struct quat q) { return same_round(2 * atan2(q.z, q.w)) * DEGREES; }    /* in all figures they bend about z */
static double hold_hinge(struct quat was, struct quat *goes)                                  /* gives back by how many degrees it was held */
{
    static const double SOFT = 4;
    double now = bends(*goes), is = hold_between(bends(was), now, BENT_LEAST, BENT_MOST, SOFT);
    if (is != now) *goes = unit_quat(both(*goes, turn_of((struct vec){ 0, 0, (is - now) / DEGREES })));
    return fabs(is - now);
}

/* ---- Wrists ---- */

/* The hand is first twisted about the length of its forearm, and then bent; x runs back along the forearm, y out of the palm, and z of the left hand to the little finger. */
static struct quat as_left(struct quat q, int side) { return side == LEFT ? q : (struct quat){ -q.x, -q.y, q.z, q.w }; }    /* the right hand is the left one's mirror picture */
static double twisted(struct quat q) { return 2 * atan2(q.x, q.w) * DEGREES; }
static double built_twisted(const struct skeleton *s, int side) { return twisted(as_left(s->turn[s->is[on_side(HAND, side)]], side)); }

struct wrist wrist_of(const struct skeleton *s, int side, struct quat hand)
{
    struct quat q = as_left(hand, side);
    double in = twisted(q);
    struct vec line = line_of(both(turn_of((struct vec){ -in / DEGREES, 0, 0 }), q));
    return (struct wrist){ line.z * DEGREES, line.y * DEGREES, same_round((in - built_twisted(s, side)) / DEGREES) * DEGREES };
}
struct quat wrist_turn(const struct skeleton *s, int side, struct wrist w)
{
    struct quat twist = turn_of((struct vec){ (w.in + built_twisted(s, side)) / DEGREES, 0, 0 });
    return as_left(unit_quat(both(twist, turn_of((struct vec){ 0, w.little / DEGREES, w.back / DEGREES }))), side);
}

/* Gives back by how many degrees it was held. */
static double hold_wrist(const struct skeleton *s, int side, struct quat was, struct quat *goes)
{
    /* Degrees. A hand that somebody pushes up to the ceiling goes back by up to a right angle, but her glove folds from here on; the others are what people's wrists do. In her dance they stay within them but for 1 frame in 100. */
    static const double BACK = 85, PALM = 80, THUMB = 30, LITTLE = 45, TWIST = 95, SOFT = 6;
    const struct wrist before = wrist_of(s, side, was), now = wrist_of(s, side, *goes);
    const struct wrist is = { hold_between(before.back, now.back, -PALM, BACK, SOFT), hold_between(before.little, now.little, -THUMB, LITTLE, SOFT), hold_between(before.in, now.in, -TWIST, TWIST, SOFT) };
    const double by = fmax(fmax(fabs(is.back - now.back), fabs(is.little - now.little)), fabs(is.in - now.in));
    if (by > 0) *goes = near_to(wrist_turn(s, side, is), *goes);
    return by;
}

double wrist_is_held(const struct skeleton *s, int side, struct quat was, struct quat goes) { return hold_wrist(s, side, was, &goes); }

/* The arm stays, so that nothing has taken its small bones along yet: those round the wrist go on as they do in her dance, and share the twist along the forearm. */
static void follow_wrist(const struct change *c, struct otherwise *goes, int side)
{
    const struct skeleton *s = &c->her->s;
    const int hand = s->is[on_side(HAND, side)];
    struct posed p;
    struct quat was[LIMB_JOINTS];
    posed_begin(&p, s);
    for (int f = 0; f < c->count; f++) {
        if (same_quat(danced_at(c->was, f)[hand].turn, goes->rows[hand][f].turn)) continue;
        other_pose(&p, goes, f);
        for (int j = 0; j < LIMB_JOINTS; j++) was[j] = danced_at(c->was, f)[small_joint(c->small_ones, ARMS, side, j)].turn;
        small_follow(c->small_ones, ARMS, side, was, &p);
        for (int k = 0, bone; small_is_on(c->small_ones, ARMS, side, k, &bone); k++) other_store(&p, bone, goes, f);
    }
    posed_end(&p);
}

/* ---- All of them ---- */

static bool tell_held(struct change *c, const char *side, const char *joint, double most, int at, char *why)
{
    if (most > MOST_HELD) return refuse(why, "her %s %s would have to bend by %.0f degrees more than it can, in frame %d; a smaller change, or by with a smaller share, may do.", side, joint, most, at + c->when.all.first);
    if (most > TOLD) change_tell(c, "her %s %s is held, as it would bend by %.0f degrees more than it can; ", side, joint, most);
    return true;
}

bool joints_hold(struct change *c, struct otherwise *goes, char *why)
{
    static const struct { int joint; const char *called; enum changed_part of; } JOINTS[] = { { CALF, "knee", CHANGES_LEFT_LEG }, { FOREARM, "elbow", CHANGES_LEFT_ARM }, { HAND, "wrist", CHANGES_LEFT_HAND } };
    const struct skeleton *s = &c->her->s;
    for (int k = 0; k < _countof(JOINTS); k++) for (int side = 0; side < SIDES; side++) {
        const int bone = s->is[on_side(JOINTS[k].joint, side)];
        struct on_parent *to = goes->rows[bone];     /* NULL: it goes as before, and so nothing is held */
        const bool wrist = JOINTS[k].joint == HAND;
        double most = 0;
        int at = 0;
        if (!to || !c->was->turned[bone] || !change_asks(c, JOINTS[k].of + side) || (wrist && change_asks(c, CHANGES_LEFT_ARM + side))) continue;    /* a hand that goes with its arm goes as that kind of change has it */
        for (int f = 0; f < c->count; f++) {
            const struct quat was = danced_at(c->was, f)[bone].turn;
            if (same_quat(was, to[f].turn)) continue;
            const double by = wrist ? hold_wrist(s, side, was, &to[f].turn) : hold_hinge(was, &to[f].turn);
            if (by > most) { most = by; at = f; }
        }
        if (!tell_held(c, SIDE[side], JOINTS[k].called, most, at, why)) return false;
        if (wrist) follow_wrist(c, goes, side);
    }
    return true;
}
