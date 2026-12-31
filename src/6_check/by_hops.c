/* by_hops.c: the check of hops and leaps that the dancer makes and she does not, or the other way round.
 * In:     the scene
 * Out:    each such hop, with how high the feet of both go, the lines of the dance's text that move her there, and what it could not look at
 * Test:   tests/6_check/test_hops.c
 *
 * The camera of the rehearsal video stands still. So where the lower one of both feet goes up and comes down again and the hips with it, somebody is in the air. */
#include "all_held.h"
#include "checks.h"
#include "even.h"
#include "exact.h"
#include "limits.h"
#include "memory.h"
#include "moved_by.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum { UP_WITHIN = FRAMES_A_SECOND / 5 };     /* frames; so long before and after its highest a foot is down at the latest. They were off the floor for 8 to 12 in all, once on each beat of 23 */
enum { NOT_TOGETHER = FRAMES_A_SECOND / 10 };   /* frames; so much earlier or later than the dancer's a hop is the same one */
enum { HIPS_OFF = 4 };                        /* frames; so much before or after the foot the hips are highest at the most, as the foot stretches last and lands first */

/* One of both, frame by frame. m; feet: how high the ball of the lower one is, wherever the floor is; hips: how high they are; other: how far the other ball is above that one.
 * goes_up: how far that foot goes up from what is lowest before and after; hips_go_up: the same of the hips, the most near by. */
struct goes { double *feet, *hips, *other, *goes_up, *hips_go_up; };
static struct goes goes_for(int count) { return (struct goes){ room_for(count, sizeof(double)), room_for(count, sizeof(double)), room_for(count, sizeof(double)), room_for(count, sizeof(double)), room_for(count, sizeof(double)) }; }
static void goes_free(struct goes *g)
{
    free(g->feet);
    free(g->hips);
    free(g->other);
    free(g->goes_up);
    free(g->hips_go_up);
}
static void goes_take(struct goes *g, int i, const struct vec j[JOINTS], double larger)
{
    const double left = j[joint_of(TOE, LEFT)].y * larger, right = j[joint_of(TOE, RIGHT)].y * larger;
    g->feet[i] = fmin(left, right);
    g->other[i] = fabs(left - right);
    g->hips[i] = (j[joint_of(THIGH, LEFT)].y + j[joint_of(THIGH, RIGHT)].y) / 2 * larger;
}

static void goes_up(const double *high, int count, double *up)
{
    for (int i = UP_WITHIN; i < count - UP_WITHIN; i++) {
        double before = high[i], after = high[i];
        for (int k = 1; k <= UP_WITHIN; k++) { before = fmin(before, high[i - k]); after = fmin(after, high[i + k]); }
        up[i] = high[i] - fmax(before, after);
    }
}
static double most_near(const double *row, int count, int at, int near_by)
{
    double most = 0;
    for (int i = max(at - near_by, 0); i <= min(at + near_by, count - 1); i++) most = fmax(most, row[i]);
    return most;
}
static void work_out(const struct all_held *all, const struct stretch *t, bool is_even, struct goes *g)
{
    double *rows[] = { g->feet, g->hips }, *room = room_for(all->count, sizeof *room), *ups[] = { g->goes_up, room_for(all->count, sizeof(double)) };
    for (int k = 0; k < 2; k++) {
        all_held_whole(all, t, 1, rows[k]);
        even_softly(rows[k], all->count, JOINTS_EVENED, room);
        goes_up(is_even ? rows[k] : room, all->count, ups[k]);
    }
    for (int i = 0; i < all->count; i++) g->hips_go_up[i] = most_near(ups[1], all->count, i, HIPS_OFF);
    free(ups[1]);
    free(room);
}

static bool is_hop(const struct goes *g, int i)
{
    const bool on_one_leg = g->other[i] > OTHER_FOOT_UP;
    return g->goes_up[i] > (on_one_leg ? HOP_FROM : LEAP_FROM) && g->hips_go_up[i] > HIPS_HOP_FROM;
}

/* Every hop of one of both, held against what the other does at that time. */
static void look_at_hops(const struct stretch *t, const struct goes *both, int whose, const bool *judged, int count, const struct scene *s, int dancer, struct found *found, int outfit, const char *who)
{
    const struct goes *makes = &both[whose], *other = &both[!whose];
    bool *hops = room_for(count, sizeof *hops);
    double *ups = room_for(count, sizeof *ups);
    for (int i = 0; i < count; i++) if (is_hop(makes, i)) { hops[i] = true; ups[i] = makes->goes_up[i]; }
    for (struct run r = { 0 }; next_run(hops, count, &r);) {
        int highest = r.first;
        for (int i = r.first; i < r.after; i++) if (makes->goes_up[i] > makes->goes_up[highest]) highest = i;
        if (!judged[highest] || most_near(ups, count, highest, UP_WITHIN) > ups[highest]) continue;    /* a part of a higher one */
        const double up = makes->goes_up[highest], others = most_near(other->goes_up, count, highest, NOT_TOGETHER);
        const struct frames frames = { t->first + highest - UP_WITHIN / 2, t->first + highest + UP_WITHIN / 2 };
        char what[WHO_ROOM];
        sprintf_s(what, WHO_ROOM, "feet go up by %.0f cm, the dancer's by %.0f", (whose ? others : up) * 100, (whose ? up : others) * 100);
        moved_by_lines(s, dancer, LIMB_LEGS, LEFT, frames, what);
        found_add(found, others / up, frames.first, frames.last, outfit, who, what);
    }
    free(hops);
    free(ups);
}

static void compare_hops(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    struct goes both[2] = { goes_for(all.count), goes_for(all.count) };    /* hers, the dancer's */
    bool *shown = room_for(all.count, sizeof *shown);
    char who[WHO_ROOM];
    for (int i = 0; i < all.count; i++) {
        const struct held *h = &all.at[i];
        if (!h->laid) continue;
        const int lower = h->theirs[joint_of(TOE, LEFT)].y <= h->theirs[joint_of(TOE, RIGHT)].y ? LEFT : RIGHT;
        goes_take(&both[0], i, h->hers, h->as_long);          /* as if she were as large as the dancer */
        goes_take(&both[1], i, h->theirs, 1);
        shown[i] = h->laid->shown[joint_of(TOE, lower)][h->picture];
    }
    for (int i = 0; i < all.count; i++) for (int k = max(i - UP_WITHIN, 0); k <= min(i + UP_WITHIN, all.count - 1); k++) shown[i] &= all.there[k];    /* where they are guessed they go up and down for nothing */
    sprintf_s(who, WHO_ROOM, "%.80s's feet", s->text->dancers[dancer].name);
    for (int k = 0; k < 2; k++) work_out(&all, t, k, &both[k]);
    for (int k = 0; k < 2; k++) look_at_hops(t, both, k, shown, all.count, s, dancer, found, outfit, who);
    all_held_hidden(s, t, &all, shown, found, outfit, who);
    for (int k = 0; k < 2; k++) goes_free(&both[k]);
    free(shown);
    all_held_free(&all);
}
void look_for_missing_hops(const struct scene *s, struct found *found) { by_the_video(s, found, compare_hops); }
