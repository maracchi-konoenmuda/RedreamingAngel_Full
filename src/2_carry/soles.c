/* soles.c: puts a dancer as far away as the line of her soles says while her feet stand, and evenly in between.
 * In:     what was read of her; how far away each sole is, frame by frame; which foot stands when
 * Out:    her legs and hips, further away or nearer
 * Test:   tests/2_carry/test_camera_moves.c */
#include "soles.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double HANDS_OVER = 6;                /* frames; so softly what one foot says of all of her goes over into what the other says. The two may be 20 cm apart, and where one lifts as the other lands, only a frame lies
                                                    * between them: by less she leaps there, by more she is still where the foot before had her as she stands on the next */
enum { LEAST_FRAMES_SEEN = 6 };                    /* in which a stand has to show its sole: the middle one of fewer may be a wrong one */
static const double HIPS_EVENED = 3;               /* frames; the hips lie between both feet, and take over from the one to the other softly. What was read is evened out already, so more than this puts them elsewhere */

static struct vec sole_middle(const struct taken *t, int side, int f) { return mix_vecs(t->joints[leg_on(AT_ANKLE, side)][f], t->joints[leg_on(AT_BALL, side)][f], 0.5); }

/* Where the ball of the foot stands: on the way of sight on which it was read, as far away as the line of the sole says. False if that was not seen. */
static bool stands_at(const struct taken *t, int side, struct run r, double *x, double *z)
{
    double *across = room_for(r.after - r.first, sizeof *across), *away = room_for(r.after - r.first, sizeof *away);
    int count = 0;
    for (int f = r.first; f < r.after; f++) {
        double sole = t->soles[side][f];
        struct vec middle = sole_middle(t, side, f), ball = t->joints[leg_on(AT_BALL, side)][f];
        if (isnan(sole)) continue;
        across[count] = middle.x * sole / middle.z + ball.x - middle.x;
        away[count++] = sole + ball.z - middle.z;
    }
    bool seen = count >= LEAST_FRAMES_SEEN;
    if (seen) { *x = middle_of(across, count); *z = middle_of(away, count); }
    free(across);
    free(away);
    return seen;
}

/* How far a foot has to go in each frame in which it stands, and its stand shows the sole. */
static void foot_goes(const struct taken *t, int side, const struct stands *feet, struct vec *by, bool *known)
{
    const struct vec *ball = t->joints[leg_on(AT_BALL, side)];
    for (int i = 0; i < feet->count; i++) {
        struct run r = feet->runs[i];
        struct vec to = { 0 };
        if (!stands_at(t, side, r, &to.x, &to.z)) continue;
        for (int f = r.first; f < r.after; f++) { by[f] = (struct vec){ to.x - ball[f].x, 0, to.z - ball[f].z }; known[f] = true; }
    }
}

/* What is not known goes over evenly from what was known last to what is known next; before the first and after the last it stays. */
static void fill(struct vec *row, const bool *known, int count)
{
    int last = -1;
    for (int f = 0; f <= count; f++) {
        if (f < count && !known[f]) continue;
        for (int k = last + 1; k < f && (last >= 0 || f < count); k++) row[k] = last < 0 ? row[f] : f == count ? row[last] : mix_vecs(row[last], row[f], eased((double)(k - last) / (f - last)));
        last = f;
    }
}

/* Where it is another foot that says it, or where both begin or end to, the row may step, and that is evened out. While the same feet say it, a step is one that the reading made, and is put right as sharply. */
static void hand_over_softly(const struct vec *whole, bool *const known[SIDES], int count, struct vec *to)
{
    struct vec *steps = room_for(count, sizeof *steps), *even = room_for(count, sizeof *even);
    for (int f = 1; f < count; f++) {
        bool same = known[LEFT][f] == known[LEFT][f - 1] && known[RIGHT][f] == known[RIGHT][f - 1] && (known[LEFT][f] || known[RIGHT][f]);
        steps[f] = same ? steps[f - 1] : plus(steps[f - 1], minus(whole[f], whole[f - 1]));
    }
    even_columns(&steps->x, count, 3, HANDS_OVER, true, &even->x);
    for (int f = 0; f < count; f++) to[f] = plus(whole[f], minus(even[f], steps[f]));
    free(steps);
    free(even);
}

/* Both feet are off by about as much, as it is all of her that seems too near or too far; how much more the one is than the other is known only while both stand.
 * So a foot in the air goes along with all of her, and what it is off besides goes over evenly from its last stand to its next: nothing leaps when the feet take turns. */
void soles_hold(struct taken *t, const struct stands feet[SIDES])
{
    if (!t->soles[LEFT]) return;
    int n = t->count;
    struct vec *by[SIDES], *whole = room_for(n, sizeof *whole), *apart = room_for(n, sizeof *apart), *hips = room_for(n, sizeof *hips), *all = room_for(n, sizeof *all), *besides = room_for(n, sizeof *besides);
    bool *known[SIDES], *some = room_for(n, sizeof *some), *two = room_for(n, sizeof *two);
    for (int side = 0; side < SIDES; side++) {
        by[side] = room_for(n, sizeof *by[side]);
        known[side] = room_for(n, sizeof *known[side]);
        foot_goes(t, side, &feet[side], by[side], known[side]);
    }
    for (int f = 0; f < n; f++) if ((two[f] = known[LEFT][f] && known[RIGHT][f]) != false) apart[f] = times(minus(by[RIGHT][f], by[LEFT][f]), 0.5);
    fill(apart, two, n);
    for (int f = 0; f < n; f++) {
        some[f] = known[LEFT][f] || known[RIGHT][f];
        whole[f] = two[f] ? mix_vecs(by[LEFT][f], by[RIGHT][f], 0.5) : known[LEFT][f] ? plus(by[LEFT][f], apart[f]) : minus(by[RIGHT][f], apart[f]);
    }
    fill(whole, some, n);
    hand_over_softly(whole, known, n, all);
    even_columns(&all->x, n, 3, HIPS_EVENED, false, &hips->x);
    for (int f = 0; f < n; f++) t->joints[AT_HIPS][f] = plus(t->joints[AT_HIPS][f], hips[f]);
    for (int side = 0; side < SIDES; side++) {
        for (int f = 0; f < n; f++) besides[f] = known[side][f] ? minus(by[side][f], all[f]) : (struct vec){ 0 };
        fill(besides, known[side], n);
        for (int f = 0; f < n; f++) {
            t->joints[leg_on(AT_LEG, side)][f] = plus(t->joints[leg_on(AT_LEG, side)][f], hips[f]);
            for (int j = AT_ANKLE; j < LEG_JOINTS_OF_ONE; j++) t->joints[leg_on(j, side)][f] = plus(t->joints[leg_on(j, side)][f], plus(all[f], besides[f]));
        }
    }
    for (int side = 0; side < SIDES; side++) { free(by[side]); free(known[side]); }
    free(whole);
    free(all);
    free(besides);
    free(apart);
    free(hips);
    free(some);
    free(two);
}
