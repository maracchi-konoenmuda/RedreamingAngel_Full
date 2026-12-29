/* steady_number.c: steadies one number that is a thing of its own, such as how far a heel is lifted or a knee is swung out.
 * In:     the number, frame by frame, and how far it may go elsewhere at most
 * Out:    it on the calmest way: ripples are gone, and what is meant goes as far as it did, and when it did
 * Test:   tests/2_change/test_change_steady.c
 *
 * A way that may go elsewhere everywhere takes all of that room to be shorter: a foot that stood flat would hover, and each lift of a heel would be lower. So here it may go elsewhere only as far as it ripples
 * there, and by a bit of its own way where it goes quickly. Where a swing turns that is larger than a ripple it stays where it was.
 * All is measured in how far it may go elsewhere at most: 1 is that far. */
#include "steady_number.h"
#include "calmest_way.h"
#include "memory.h"
#include "steady_way.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* From end to end. For 3 degrees: up to 3.6 a ripple, from 4.2 on meant, as heels are lifted by 6 to 8 degrees in small steps. */
static const double RIPPLE = 1.2, IS_MEANT = 1.4;
static const double IS_SEEN = 0.1;                   /* what goes to and fro by less is no ripple: 0.3 degrees */
static const double OF_A_SWING = 0.01;               /* where a swing turns that is meant it may go elsewhere by so much of the swing: it loses 2 % of its way at both ends together */
static const double AT_LEAST = 0.07;                 /* so far it may always go elsewhere, as it needs some room to be looked for in: 0.2 degrees */
static const double FRAMES_OFF = 0.7;                /* of its way in one frame: where it goes quickly it may be so much early or late */
static const double SPARE = 1.4;                     /* times half of a ripple: as much as takes it out, and some more for one that lies on a slope */
enum { CLOSE = 5, AHEAD = 5 };                       /* frames to either side: in which a ripple has to be seen, or a way that creeps for a second would be one; and in twice which the room for it opens and closes */

void widen_softly(double *by, int frames, int ahead)
{
    double *most = room_for(frames, sizeof *most);
    for (int f = 0; f < frames; f++) for (int k = max(f - ahead, 0); k <= min(f + ahead, frames - 1); k++) most[f] = fmax(most[f], by[k]);
    for (int f = 0; f < frames; f++) {
        double sum = 0, all = 0;
        for (int k = -ahead; k <= ahead; k++) { const double counts = 1 + cos(HALF_ROUND * k / (ahead + 1)); all += counts; sum += counts * most[max(0, min(f + k, frames - 1))]; }
        by[f] = sum / all;
    }
    free(most);
}

/* How far the way goes to and fro around each frame: half of a ripple's height, and 0 where it only goes one way or stands. */
static void ripples_around(const double *way, int frames, double *ripples)
{
    int *turns = room_for(frames, sizeof *turns);
    const int count = find_turns(way, frames, 1, IS_SEEN, turns);
    for (int k = 0; k + 1 < count; k++) {
        const double high = fabs(way[turns[k + 1]] - way[turns[k]]), counts = 1 - limit((high - RIPPLE) / (IS_MEANT - RIPPLE), 0, 1);
        for (int f = turns[k]; f <= turns[k + 1]; f++) ripples[f] = fmax(ripples[f], high / 2 * counts);
    }
    for (int f = 0; f < frames; f++) {
        double low = way[f], high = low;
        for (int k = max(f - CLOSE, 0); k <= min(f + CLOSE, frames - 1); k++) { low = fmin(low, way[k]); high = fmax(high, way[k]); }
        ripples[f] = fmin(ripples[f], high - low);
    }
    widen_softly(ripples, frames, AHEAD);
    free(turns);
}

/* narrow: one over how far it may go elsewhere in each frame. */
static void find_room(const double *way, int frames, double within, bool has_rest, double *narrow)
{
    double *room = room_for(frames, sizeof *room);
    int *turns = room_for(frames, sizeof *turns);
    ripples_around(way, frames, room);
    for (int f = 0; f < frames; f++) {
        const double goes = f && f + 1 < frames ? fabs(way[f + 1] - way[f - 1]) / 2 : 0;
        room[f] = fmin(AT_LEAST + FRAMES_OFF * goes + SPARE * room[f], 1);
        if (has_rest) room[f] = fmin(room[f], AT_LEAST + fabs(same_round(way[f] * within)) / within);    /* the nearer to rest, the less: what lies flat stays flat, also once it has gone round */
    }
    const int count = find_turns(way, frames, 1, RIPPLE, turns);
    for (int k = 1; k + 1 < count; k++) {
        const double here = way[turns[k]], swing = fmin(fabs(here - way[turns[k - 1]]), fabs(here - way[turns[k + 1]]));
        const double stays = limit((swing - RIPPLE) / (IS_MEANT - RIPPLE), 0, 1);
        room[turns[k]] = fmin(room[turns[k]], 1 + (OF_A_SWING * swing - 1) * stays);
    }
    for (int f = 0; f < frames; f++) narrow[f] = 1 / room[f];
    free(room);
    free(turns);
}

static bool stands_still(const double *way, int frames)
{
    for (int f = 1; f < frames; f++) if (way[f] != way[0]) return false;
    return true;
}

void steady_number(double *way, int frames, double within, bool has_rest, struct known_way *known)
{
    if (stands_still(way, frames)) return;
    struct wall wall = { room_for(frames, sizeof *wall.middle), room_for(frames, sizeof *wall.narrow) };
    for (int f = 0; f < frames; f++) wall.middle[f] = way[f] /= within;
    find_room(way, frames, within, has_rest, wall.narrow);
    calmest_way(way, frames, 1, &wall, 1, known);
    for (int f = 0; f < frames; f++) way[f] *= within;
    free(wall.middle);
    free(wall.narrow);
}
