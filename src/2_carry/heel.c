/* heel.c: how far a heel goes up over the ball of a foot that is on the floor: no further than her own shoes leave room for.
 * In:     how a foot is turned in the room, and how high its ball is over the floor
 * Out:    the same foot, turned back about its ball as far as it has to be
 * Test:   tests/2_carry/test_carry.c
 *
 * A dancer in flat shoes who turns on the ball of a foot lifts the heel by some 60 degrees. In high heels a foot slopes by as much already as it stands. Both together
 * would take it past the upright: it would fold over backwards on its toes, and point the other way. */
#include "heel.h"

static const double STEEPEST = 85;                   /* degrees; in the game's own clips a foot whose ball is on the floor hardly ever slopes more, and never more than 90 */
static const double FREELY = 0.5;                    /* of the room that there is: so far a heel goes up as the dancer's does, and from there on less and less */
static const double NEAR_FLOOR = 0.05, OFF_FLOOR = 0.15;    /* m; up to the first the ball counts as on the floor, and from the second on a foot points wherever it likes */

static double room_for_heel(const struct skeleton *s, int side)
{
    struct vec built = minus(s->at[s->is[on_side(TOE, side)]], s->at[s->is[on_side(FOOT, side)]]);
    return STEEPEST / DEGREES - atan2(-built.y, hypot(built.x, built.z));
}

double heel_holds(double high) { return fades(high, NEAR_FLOOR, OFF_FLOOR); }

struct quat heel_held(const struct skeleton *s, int side, struct quat round, double holds, const struct skeleton *held_for)
{
    const struct quat goes = both(round, back(s->round[s->is[on_side(FOOT, side)]]));    /* from how she was built, in which her feet are flat and point ahead */
    double up = atan2(-turn_vec(goes, (struct vec){ 0, 0, 1 }).y, turn_vec(goes, UPWARDS).y), room = room_for_heel(s, side), had = held_for ? room_for_heel(held_for, side) : INFINITY;
    double free_until = room * FREELY, rest = fmax(room - free_until, 1e-6), further = up - free_until;
    if (further <= 0 || had <= room) return round;
    double held = free_until + (held_for ? further * rest / (had - free_until) : rest * (1 - exp(-further / rest)));
    return unit_quat(both(turn_of(times(turn_vec(goes, (struct vec){ 1, 0, 0 }), (held - up) * holds)), round));
}
