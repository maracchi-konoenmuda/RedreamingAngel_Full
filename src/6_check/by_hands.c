/* by_hands.c: the check of how quickly a hand opens or closes that the arm does not carry along.
 * In:     the scene
 * Out:    each such move of a hand, with the lines of the dance's text that move that arm there, and what it could not look at
 * Test:   tests/6_check/test_hands.c
 *
 * No reading of the video knows fingers. So hers are held against what the game's animators do. */
#include "checks.h"
#include "even.h"
#include "exact.h"
#include "limits.h"
#include "memory.h"
#include "moved_by.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static const double CLOSING_EVENED = 0.8;     /* frames, the sigma of a bell curve; takes the shaking of single frames away, and makes the quickest hand slower by a tenth of a frame */
static const double TURNS_BACK = 15;          /* degrees; a hand that goes back by less is still on the same way */
static const double MOST_OF_IT = 0.8;         /* of its way; how it creeps out of a pose and into one is not seen */
enum { TRIES = 20 };                          /* where in its way the most of it may begin */

/* From one turning point of a row to the next; false if there is none after it. Begin with none: from the first frame on. */
struct one_way { int first, last; };
static bool next_way(const double *row, int count, struct one_way *way)
{
    int highest = way->last, lowest = way->last;             /* since the last turning point, and that may yet move on: a hand that opens a little more first closes from there */
    for (int i = way->last; i < count; i++) {
        if (row[i] > row[highest]) highest = i;
        if (row[i] < row[lowest]) lowest = i;
        const bool came_down = row[highest] - row[i] > TURNS_BACK, went_up = row[i] - row[lowest] > TURNS_BACK;
        if (came_down && highest > lowest) { *way = (struct one_way){ lowest, highest }; return true; }
        if (went_up && lowest > highest) { *way = (struct one_way){ highest, lowest }; return true; }
    }
    if (way->last >= count - 1) return false;                 /* the last way goes to where it is furthest, and nothing is asked after it */
    *way = (struct one_way){ min(highest, lowest), max(highest, lowest) };
    if (way->first == way->last) return false;
    return true;
}

/* When it passes a height, between two frames: for the first time from a frame on, or before it for the last time. */
static double passes(const double *row, int before, int after, double height) { return before + limit((height - row[before]) / (row[after] - row[before]), 0, 1); }

/* The quickest that it goes the most of its way: so a hand that drifts first and then snaps is as quick as its snap. */
static double quickest(const double *row, struct one_way way, double *begins)
{
    const double goes = row[way.last] - row[way.first], up = goes > 0 ? 1 : -1;
    double least = way.last - way.first;
    *begins = way.first;
    for (int k = 0; k <= TRIES; k++) {
        const double from = row[way.first] + goes * (1 - MOST_OF_IT) * k / TRIES, to = from + goes * MOST_OF_IT;
        int ends = way.first + 1;
        while (ends < way.last && (row[ends] - to) * up < 0) ends++;
        int starts = ends - 1;
        while (starts > way.first && (row[starts] - from) * up > 0) starts--;
        const double first = passes(row, starts, starts + 1, from), takes = passes(row, ends - 1, ends, to) - first;
        if (takes < least) { least = takes; *begins = first; }
    }
    return least;
}

static struct vec hand_from_hips(const struct measured *m, int side, int f) { return minus(exactly(m->joints[joint_of(HAND, side)][f]), exactly(m->joints[PELVIS][f])); }

static void look_at_hand(const struct scene *s, const struct measured *m, int dancer, int side, struct found *found, int outfit, const char *who)
{
    double *raw = room_for(m->frames, sizeof *raw), *closed = room_for(m->frames, sizeof *closed);
    for (int f = 0; f < m->frames; f++) raw[f] = m->closed[side][f];
    even_softly(raw, m->frames, CLOSING_EVENED, closed);
    for (struct one_way way = { 0 }; next_way(closed, m->frames, &way);) {
        const double by = closed[way.last] - closed[way.first];
        if (fabs(by) < HAND_CLOSES_FROM) continue;
        double begins;
        const double takes = quickest(closed, way, &begins);
        const struct frames frames = { (int)begins, (int)ceil(begins + takes) };
        char what[WHO_ROOM];
        if (long_is(minus(hand_from_hips(m, side, frames.last), hand_from_hips(m, side, frames.first))) > ARM_CARRIES) continue;
        sprintf_s(what, WHO_ROOM, "%s by %.0f degrees", by > 0 ? "closes" : "opens", fabs(by));
        moved_by_lines(s, dancer, LIMB_ARM, side, frames, what);
        found_add(found, takes, frames.first, frames.last, outfit, who, what);
    }
    free(raw);
    free(closed);
}

void look_for_quick_hands(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        found_looked(found, 0, m->frames - 1);
        for (int side = 0; side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "hand", who);
            if (m->closed[side]) look_at_hand(s, m, i, side, found, outfit, who);
            else scene_not(s, found, outfit, who, "as she has no four fingers with three joints each");
        }
    }
}
