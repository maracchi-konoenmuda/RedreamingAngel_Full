/* arm.c: bends one arm so that its palm comes somewhere: first the shoulder girdle helps a little, then the elbow bends, one way only.
 * In:     how somebody's bones go; where the palm is to be, which way it looks, and how much of the way there it goes in a frame
 * Out:    the same with that arm bent; and by how much it is too short
 * Test:   tests/2_carry/test_reach.c */
#include "arm.h"
#include "agreed.h"
#include "goes_out.h"
#include "touch.h"
#include "wrists.h"
#include <stdlib.h>

static const double GIRDLE_SHARE = 0.15, GIRDLE_MOST = 6;    /* of the angle by which the arm turns, and degrees at most: more looks like a shrug */
enum { TRIES = 8 };                                  /* the hand goes on as the forearm does, and that goes by where the hand is: so often it is worked out */

/* In all figures an arm's bones lie along -x, and an elbow bends about z. */
static struct quat lies(struct vec along, struct vec hinge) { struct vec x = times(along, -1); return turn_of_axes(x, across(hinge, x), hinge); }

struct vec arm_grip(const struct skeleton *s, int side) { return touch_palm(s->place[s->is[on_side(FINGER, side)]]); }
struct vec palm_at(const struct posed *p, int side)
{
    int hand = p->s->is[on_side(HAND, side)];
    return plus(p->at[hand], turn_vec(p->round[hand], arm_grip(p->s, side)));
}
struct vec palm_looks(const struct posed *p, int side) { return turn_vec(p->round[p->s->is[on_side(HAND, side)]], PALM_LOOKS); }

/* Turns the arm wholly for it. Gives back by how much it is too short, m. */
static double bend_for(struct posed *p, int side, const struct goal *g)
{
    const struct skeleton *s = p->s;
    int girdle = s->is[on_side(CLAVICLE, side)], hand_bone = s->is[on_side(HAND, side)];
    struct limb arm = limb_of(s, UPPER_ARM, side);
    struct vec line = line_of(shortest(minus(p->at[arm.end], p->at[girdle]), minus(g->at, p->at[girdle])));
    struct vec helps = times(unit_vec(line), fmin(long_is(line) * GIRDLE_SHARE, GIRDLE_MOST / DEGREES));
    p->turn[girdle] = unit_quat(both(back(p->round[s->parent[girdle]]), both(turn_of(helps), p->round[girdle])));
    posed_follow(p);

    double a = long_is(s->place[arm.lower]), b = long_is(s->place[arm.end]), lacks = 0;
    double most = sqrt(a * a + b * b + 2 * a * b * cos(BENT_LEAST / DEGREES)), least = sqrt(a * a + b * b + 2 * a * b * cos(BENT_MOST / DEGREES));
    struct vec from = p->at[arm.upper], fingers = minus(g->at, from);
    struct quat upper = NO_TURN, lower = NO_TURN, hand = NO_TURN;
    for (int i = 0; i < TRIES; i++) {
        struct vec x = times(unit_vec(without(fingers, g->palm)), -1);
        hand = turn_of_axes(x, g->palm, across(x, g->palm));
        struct vec whole = minus(minus(g->at, turn_vec(hand, arm_grip(s, side))), from), way = unit_vec(whole), aside = unit_vec(without(g->elbow, way));
        double far = fmax(goes_out(long_is(whole), most), least), along = (a * a + far * far - b * b) / (2 * far);
        struct vec joint = plus(times(way, along), times(aside, sqrt(fmax(a * a - along * along, 0)))), hinge = across(aside, way);
        fingers = unit_vec(minus(times(way, far), joint));
        upper = lies(unit_vec(joint), hinge);
        lower = lies(fingers, hinge);
        lacks = fabs(long_is(whole) - far);
    }
    p->turn[arm.upper] = both(back(p->round[girdle]), upper);
    p->turn[arm.lower] = both(back(upper), lower);
    p->turn[hand_bone] = both(back(lower), hand);
    posed_follow(p);
    return lacks;
}

double arm_strain(struct posed *p, int side, const struct goal *g)
{
    static const double ROUND = 90, BENT = 60;       /* degrees: so far a wrist goes about the forearm, and bends, before it is hard */
    static const struct vec ALONG = { 1, 0, 0 };
    int bone = p->s->is[on_side(HAND, side)];
    struct quat built = p->s->turn[bone];
    bend_for(p, side, g);
    double round = wrist_round(p->turn[bone], built) / ROUND;
    double bent = acos(limit(inner(turn_vec(p->turn[bone], ALONG), turn_vec(built, ALONG)), -1, 1)) * DEGREES / BENT;
    return round * round * round * round + bent * bent * bent * bent;
}

static const int PARTS[] = { CLAVICLE, UPPER_ARM, FOREARM, HAND };
_Static_assert(_countof(PARTS) == PARTS_OF_ARM, "a way has room for each");

/* By what the arm's bones are turned when they are wholly there. A turn and the rest of the round the other way about come to the same, but the way there does not:
 * so it is chosen while the hand is held, and kept from frame to frame from there on, back to where it comes from and on to where it goes. Else an arm would flip over. */

static struct quat share_of_way(struct quat by, double share)
{
    struct vec about = { by.x, by.y, by.z };
    double sine = long_is(about), half = atan2(sine, by.w);
    if (sine < 1e-9) return NO_TURN;
    about = times(about, sin(half * share) / sine);
    return (struct quat){ about.x, about.y, about.z, cos(half * share) };
}

double arm_put(const struct skeleton *s, struct moves *m, struct posed *p, int side, int f, const struct goal *g, double share, struct arm_way *way)
{
    struct quat was[PARTS_OF_ARM];
    for (int i = 0; i < PARTS_OF_ARM; i++) was[i] = p->turn[s->is[on_side(PARTS[i], side)]];
    double lacks = bend_for(p, side, g), wrist = 0;
    for (int i = 0; i < PARTS_OF_ARM; i++) {
        int bone = s->is[on_side(PARTS[i], side)];
        struct quat by = both(p->turn[bone], back(was[i]));
        if (way->begun) by = near_to(by, way->by[i]);
        else if (PARTS[i] == HAND) by = wrist_way(by, was[i], s->turn[bone]);
        else by = near_to(by, NO_TURN);
        way->by[i] = by;
        by = share_of_way(by, share);
        if (PARTS[i] == HAND) wrist = wrist_turns(by, was[i]);
        moves_turn(m, s, bone)[f] = p->turn[bone] = unit_quat(both(by, was[i]));
    }
    way->begun = share < 1;
    wrist_goes_along(s, m, side, f, wrist);
    return lacks;
}
