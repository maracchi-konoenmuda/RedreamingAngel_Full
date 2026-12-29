/* steady_way.c: steadies one way: finds how far it may go elsewhere in each frame, and has it go the calmest way in that room.
 * In:     a way of so many numbers a frame, and how far it may go elsewhere; and on which leashes it goes, as hips do that hang over feet which stand
 * Out:    the calmest way: ripples are gone, and swings that are larger than these go as far as they did
 * Test:   tests/2_change/test_change_steady.c
 *
 * The calmest way cuts each corner by as much as it may, that of a bounce as well as that of a ripple. So where a swing turns that is larger than any ripple could be, it may hardly go elsewhere: in that one frame, as all around it follows.
 * All is measured in how far the way may go elsewhere: 1 is that far. */
#include "steady_way.h"
#include "calmest_way.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double RIPPLE = 2;                      /* from top to low; what is smaller can go out wholly, as each side gives way by 1 */
static const double IS_MEANT = 2.5;                  /* from so much on a swing stays; in between it is less and less held back, or a bit more of a swing would make all the difference */
static const double HARDLY = 0.2;                    /* how far a swing that stays may end elsewhere: a tenth or less of it, which nobody sees; with 0 a ripple on its top would come through */
static const double MOST_ASIDE = 0.8;                /* so far at most from where it was the way is held or begins to be looked for: some room has to be left in all directions */

static const double STAYS_LEVEL = 0.01;              /* how far up or down a way may go that is steadied level: half a millimeter of the 5 cm that hips may go at most */

enum { THE_BALL, THE_SWINGS, FIRST_LEASH, WALLS = FIRST_LEASH + MOST_LEASHES };

int find_turns(const double *way, int frames, int numbers, double least, int *turns)
{
    int low = 0, high = 0, count = 0, goes = 0;      /* goes: 1 up, -1 down, 0 not known yet */
    for (int f = 1; f < frames; f++) {
        const double is = way[f * numbers];
        if (is > way[high * numbers]) { high = f; if (goes > 0) low = f; }
        if (is < way[low * numbers]) { low = f; if (goes < 0) high = f; }
        if (goes <= 0 && is - way[low * numbers] > least) { turns[count++] = low; goes = 1; high = low = f; }
        else if (goes >= 0 && way[high * numbers] - is > least) { turns[count++] = high; goes = -1; high = low = f; }
    }
    turns[count++] = goes < 0 ? low : high;
    return count;
}

/* How far the way goes to and fro at most where it turns, on the top of a swing or, up: -1, in its low: how deep water would stand there. */
static double ripples_on(const double *way, int frames, int numbers, int turn, double up)
{
    const double top = up * way[turn * numbers];
    double deepest = 0;
    for (int side = -1; side <= 1; side += 2) {      /* the turn itself is the highest, so that the water only needs a rim on the other side */
        int end = turn;
        while (end + side >= 0 && end + side < frames && top - up * way[(end + side) * numbers] < RIPPLE) end += side;
        double rim = -INFINITY;
        for (int f = end; f != turn; f -= side) { rim = fmax(rim, up * way[f * numbers]); deepest = fmax(deepest, rim - up * way[f * numbers]); }
    }
    return deepest;
}

/* Holds the way where its swings turn: in the middle of the ripples that are on there. from: where it may be there. */
static void hold_swings(const double *way, int frames, int numbers, double *from, double *narrow)
{
    int *turns = room_for(frames, sizeof *turns);
    for (int n = 0; n < numbers; n++) {
        const double *is = way + n;
        const int count = find_turns(is, frames, numbers, RIPPLE, turns);
        for (int k = 1; k + 1 < count; k++) {
            const double here = is[turns[k] * numbers], before = here - is[turns[k - 1] * numbers], after = here - is[turns[k + 1] * numbers], up = before > 0 ? 1 : -1;
            const double stays = fmin((fmin(fabs(before), fabs(after)) - RIPPLE) / (IS_MEANT - RIPPLE), 1);
            const double ripple = ripples_on(is, frames, numbers, turns[k], up) / RIPPLE, may = HARDLY + (1 - HARDLY) * ripple;    /* the more it ripples up there, the less is known of how far the swing itself goes */
            const int row = turns[k] * numbers + n;
            from[row] -= up * stays * ripple;        /* by half of how far these go to and fro */
            narrow[row] = 1 / (1 + (may - 1) * stays);
        }
    }
    free(turns);
    for (int f = 0; f < frames; f++) {               /* several numbers together may go no further than one alone */
        double aside = 0;
        for (int n = 0; n < numbers; n++) { const double by = from[f * numbers + n] - way[f * numbers + n]; aside += by * by; }
        for (int n = 0; n < numbers && aside > MOST_ASIDE * MOST_ASIDE; n++) from[f * numbers + n] = way[f * numbers + n] + (from[f * numbers + n] - way[f * numbers + n]) * MOST_ASIDE / sqrt(aside);
    }
}

/* Holds the way as high as it is. from: where it may be; hold_swings may have put it higher or lower. */
static void stay_level(const double *way, int frames, double *from, double *narrow)
{
    for (int f = 0; f < frames; f++) { const int up = f * A_PLACE + 1; from[up] = way[up]; narrow[up] = 1 / STAYS_LEVEL; }
}

/* Has the way begin so low that no leash is too short there, unless it is to stay level. One that would still be is made longer. */
static void come_onto(const struct leash *leash, double within, const double *way, int frames, bool level, double *from, struct wall *wall)
{
    static const double SOME_ROOM = 1e-4;            /* of a leash: less than a tenth of a millimeter of a leg */
    for (int f = 0; f < frames; f++) {
        const double at[] = { leash->at[f].x / within, leash->at[f].y / within, leash->at[f].z / within }, *was = way + f * A_PLACE;
        double *is = from + f * A_PLACE, reach = leash->is_long[f] / within * (1 - SOME_ROOM);
        const double aside2 = (is[0] - at[0]) * (is[0] - at[0]) + (is[2] - at[2]) * (is[2] - at[2]), highest = at[1] + sqrt(fmax(reach * reach - aside2, 0));
        if (!level && is[1] > highest) is[1] = fmax(highest, fmin(is[1], was[1] - MOST_ASIDE));
        reach = fmax(reach, sqrt(aside2 + (is[1] - at[1]) * (is[1] - at[1])));
        for (int n = 0; n < A_PLACE; n++) { wall->middle[f * A_PLACE + n] = at[n]; wall->narrow[f * A_PLACE + n] = (1 - SOME_ROOM) / reach; }
    }
}

void steady_way(double *way, int frames, int numbers, double within, const struct leash *leashes, int leash_count, bool level, struct known_way *known)
{
    const size_t rows = (size_t)frames * numbers;
    struct wall walls[WALLS];
    double *from = room_for(rows, sizeof *from);
    const int count = FIRST_LEASH + leash_count;
    for (int k = 0; k < count; k++) walls[k] = (struct wall){ room_for(rows, sizeof(double)), room_for(rows, sizeof(double)) };
    for (size_t i = 0; i < rows; i++) { way[i] /= within; walls[THE_BALL].narrow[i] = 1; }
    memcpy(from, way, rows * sizeof *from);
    memcpy(walls[THE_BALL].middle, way, rows * sizeof *way);
    hold_swings(way, frames, numbers, from, walls[THE_SWINGS].narrow);
    if (level) stay_level(way, frames, from, walls[THE_BALL].narrow);
    for (int k = 0; k < leash_count; k++) come_onto(&leashes[k], within, way, frames, level, from, &walls[FIRST_LEASH + k]);
    memcpy(walls[THE_SWINGS].middle, from, rows * sizeof *from);
    calmest_way(from, frames, numbers, walls, count, known);
    for (size_t i = 0; i < rows; i++) way[i] = from[i] * within;
    for (int k = 0; k < count; k++) { free(walls[k].middle); free(walls[k].narrow); }
    free(from);
}
