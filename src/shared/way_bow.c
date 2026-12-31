/* way_bow.c: how far a way of a joint bows, how fast the joint goes on it, and how far it would bow by the shortest turn round the joint that carries it.
 * In:     where the joint is in each frame, m; how long her leg is; the first and the last frame of a way
 * Out:    the places in lengths of her own leg, evened out; speeds; the bow as a share of the straight line between both ends
 * Test:   tests/7_ways/test_ways.c */
#include "way_bow.h"
#include "dance_text.h"
#include "even.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>

static const double SOFTLY = 1.0;            /* frames, the sigma of a bell curve, as in 7_flow; BOW_REACH is four of it: the game's clips have 30 frames a second, and would speed up and slow down in every second one of ours */
static const double STANDS = 0.02;           /* legs a second, as in 7_flow; what is slower does not move to the eye */
static const double LEAST_CHORD = 0.01;      /* legs; a way that ends where it began is counted as bowed against this, and not against nothing */

void joint_legs(const struct vec *at, int count, double leg, double *legs)
{
    double *row = room_for(3 * (size_t)count, sizeof *row);
    for (int i = 0; i < count; i++) { row[3 * i] = at[i].x / leg; row[3 * i + 1] = at[i].y / leg; row[3 * i + 2] = at[i].z / leg; }
    even_columns(row, count, 3, SOFTLY, true, legs);
    free(row);
}

static struct vec place(const double *legs, int i) { return vec_of(&legs[3 * i]); }

void joint_speeds(const double *legs, int count, double *speeds)
{
    for (int i = 0; i < count; i++) {
        const int before = max(i - 1, 0), after = min(i + 1, count - 1);
        speeds[i] = after > before ? long_is(minus(place(legs, after), place(legs, before))) * FRAMES_A_SECOND / (after - before) : 0;
    }
}

/* Where the joint stands before it sets off and after it has come it is not on its way: the ways are looked for in places evened more broadly, and so begin and end a few frames too far out. */
struct point_way way_moving(const double *speeds, struct point_way way)
{
    while (way.from + 1 < way.to && speeds[way.from] < STANDS) way.from++;
    while (way.to - 1 > way.from && speeds[way.to] < STANDS) way.to--;
    return way;
}

double way_long(const double *legs, int from, int to)
{
    double all = 0;
    for (int i = from + 1; i <= to; i++) all += long_is(minus(place(legs, i), place(legs, i - 1)));
    return all;
}
double way_straight(const double *legs, int from, int to) { return long_is(minus(place(legs, to), place(legs, from))); }
double way_bow(const double *legs, int from, int to)
{
    const struct vec begins = place(legs, from), ahead = unit_vec(minus(place(legs, to), begins));
    double most = 0;
    for (int i = from + 1; i < to; i++) most = fmax(most, long_is(without(minus(place(legs, i), begins), ahead)));
    return most / fmax(way_straight(legs, from, to), LEAST_CHORD);
}

double shortest_bow(double straight, double reach)
{
    const double half = fmin(straight / 2, reach);   /* no two places on a ball are further apart than it is wide; as both are evened, and the shoulder goes a little too, that may be missed by a hair */
    return (reach - sqrt(reach * reach - half * half)) / fmax(straight, LEAST_CHORD);
}
