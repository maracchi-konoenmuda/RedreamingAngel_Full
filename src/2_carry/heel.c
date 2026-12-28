/* heel.c: how far a heel goes up: over the ball of a foot that stands no further than her own shoes leave room for, and of a foot in the air no further than its ankle can stretch.
 * In:     how a foot is turned in the room, and what holds it: the floor, or only the shin that it hangs from
 * Out:    the same foot, turned back as far as it has to be
 * Test:   tests/2_carry/test_carry.c
 *
 * A dancer in flat shoes who turns on the ball of a foot lifts the heel by some 60 degrees. In high heels a foot slopes by as much already as it stands. Both together
 * would take it past the upright: it would fold over backwards on its toes, and point the other way.
 * In the air there is nothing to fold over. There the shin leans, and the foot hangs from it past the upright, so that the sole is seen from behind: in the game's own clips it does so however low it goes. */
#include "heel.h"

static const double STEEPEST = 85;                   /* degrees; in the game's own clips a foot whose ball is on the floor hardly ever slopes more, and never more than 90 */
static const double FREELY = 0.5;                    /* of the room that there is: so far a heel goes up as the dancer's does, and from there on less and less */
static const double NEAR_FLOOR = 0.05, OFF_FLOOR = 0.15;    /* m; up to the first the ball counts as on the floor, and from the second on a foot points wherever it likes */

static const double HANGS = 8;                       /* degrees; so far a foot at least stays off the line of its shin: in the game's clips one that is off the floor is 10 to 17 off it mostly, and in one of ten frames less than this */

double heel_room(const struct skeleton *s, int side)
{
    struct vec built = minus(s->at[s->is[on_side(TOE, side)]], s->at[s->is[on_side(FOOT, side)]]);
    return STEEPEST / DEGREES - atan2(-built.y, hypot(built.x, built.z));
}

double heel_holds(double high) { return fades(high, NEAR_FLOOR, OFF_FLOOR); }

/* Up to half of the room there is as it was; from there on less and less. */
static double held_softly(double up, double room)
{
    double free_until = room * FREELY, rest = fmax(room - free_until, 1e-6);
    return up <= free_until ? up : free_until + rest * (1 - exp((free_until - up) / rest));
}

/* How far a foot is tipped forward there, about its own axis from side to side. */
double foot_tipped(struct quat goes) { return atan2(-turn_vec(goes, (struct vec){ 0, 0, 1 }).y, turn_vec(goes, UPWARDS).y); }
static struct quat tip(struct quat round, struct quat goes, double by) { return unit_quat(both(turn_of(times(turn_vec(goes, (struct vec){ 1, 0, 0 }), by)), round)); }

struct quat heel_held(const struct skeleton *s, int side, struct quat round, double holds, const struct skeleton *held_for)
{
    const struct quat goes = both(round, back(s->round[s->is[on_side(FOOT, side)]]));    /* from how she was built, in which her feet are flat and point ahead */
    double up = foot_tipped(goes), room = heel_room(s, side), had = held_for ? heel_room(held_for, side) : INFINITY;
    double free_until = room * FREELY, further = up - free_until;
    if (further <= 0 || had <= room) return round;
    double held = !held_for ? held_softly(up, room) : up <= had ? free_until + further * (room - free_until) / (had - free_until) : up - (had - room);
    return tip(round, goes, (held - up) * holds);
}

struct quat foot_hangs(const struct skeleton *s, int side, struct quat round, struct quat shin, double how_much)
{
    int foot = s->is[on_side(FOOT, side)], calf = s->is[on_side(CALF, side)];
    struct vec toes = unit_vec(minus(s->at[s->is[on_side(TOE, side)]], s->at[foot])), down = unit_vec(minus(s->at[foot], s->at[calf]));
    const struct quat goes = both(round, back(s->round[foot])), against = both(back(both(shin, back(s->round[calf]))), goes);
    double up = foot_tipped(against), room = acos(limit(inner(toes, down), -1, 1)) - HANGS / DEGREES;
    return tip(round, goes, (fmin(held_softly(up, room), up) - up) * how_much);
}

struct quat toes_with_foot(const struct skeleton *s, int side, struct quat toes, struct quat foot)
{
    const struct quat foot_goes = both(foot, back(s->round[s->is[on_side(FOOT, side)]])), goes = both(toes, back(s->round[s->is[on_side(TOE, side)]]));
    return tip(toes, goes, fmin(-foot_tipped(both(back(foot_goes), goes)), 0));
}
