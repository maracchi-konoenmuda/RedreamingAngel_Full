/* wrists.c: keeps a hand from going round about its forearm: what turns further than a wrist can is made narrower, and the bones in the forearm go along.
 * In:     how the hand and those bones are turned, frame by frame, as their parents see them
 * Out:    the same, calmed. The hand stays where it is
 * Test:   tests/2_carry/test_carry.c */
#include "wrists.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

static const double FREELY = 90, AT_MOST = 125;      /* degrees that a hand turns about the forearm as it was read, and that it ever does */
static const double GO_ALONG[PARTS_OF_WRIST] = { 0.24, 0.49 };    /* so much of it the two bones in the forearm go along, as in all clips of the game */
static const double EVENED = 0.7;                    /* frames; the sigma of a bell curve */
enum { REACH = 9 };                                  /* frames before and after that are looked at */

/* The bones lie along x. */
static double about(struct quat q) { return 2 * atan2(q.x, q.w) * DEGREES; }
static double short_way_round(double degrees) { return degrees - 360 * floor(degrees / 360 + 0.5); }
static struct quat by_degrees(double degrees) { return (struct quat){ sin(degrees / DEGREES / 2), 0, 0, cos(degrees / DEGREES / 2) }; }
static double narrower(double angle)
{
    double beyond = fabs(angle) - FREELY;
    return beyond < 0 ? angle : copysign(FREELY + (AT_MOST - FREELY) * tanh(beyond / (AT_MOST - FREELY)), angle);
}

int wrist_part(const struct skeleton *s, int side, int which)
{
    char name[NAME_ROOM];
    sprintf_s(name, sizeof name, "Skn_%c_ForeArm_Twist%02d", side == LEFT ? 'L' : 'R', which + 2);
    return skeleton_find(s, name);
}

/* As a wrist would go: from how the hand is turned about the forearm to how it is to be, and never through what no wrist can. */
struct quat wrist_way(struct quat by, struct quat was, struct quat built)
{
    double to = short_way_round(about(both(by, was)) - about(built)) - short_way_round(about(was) - about(built));
    return fabs(about(other_way(by)) - to) < fabs(about(by) - to) ? other_way(by) : by;
}

double wrist_turns(struct quat by, struct quat was) { return about(by) + short_way_round(about(both(by, was)) - about(was) - about(by)); }

void wrist_goes_along(const struct skeleton *s, struct moves *m, int side, int frame, double by)
{
    for (int k = 0; k < PARTS_OF_WRIST; k++) {
        int bone = wrist_part(s, side, k);
        if (bone < 0 || !m->turns[bone]) continue;
        m->turns[bone][frame] = unit_quat(both(by_degrees(by * GO_ALONG[k]), m->turns[bone][frame]));
    }
}

void wrist_calm(struct quat *hand, struct quat built, struct quat *const along[PARTS_OF_WRIST], int frames)
{
    int round = frames - 1;
    double *was = room_for(frames, sizeof *was), *now = room_for(frames, sizeof *now), sum = 0;
    for (int f = 0; f < frames; f++) {
        was[f] = short_way_round(about(hand[f]) - about(built));
        if (f) was[f] = was[f - 1] + short_way_round(was[f] - was[f - 1]);    /* on the same way round as a frame ago */
        sum += was[f];
    }
    double rounds = 360 * floor(sum / frames / 360 + 0.5);
    for (int f = 0; f < frames; f++) now[f] = narrower(was[f] - rounds);
    for (int f = 0; f < frames; f++) {
        double evened = 0, all = 0;
        for (int k = -REACH; k <= REACH; k++) {
            double weight = exp(-k * k / (2 * EVENED * EVENED));
            evened += weight * now[((min(f, round) + k) % round + round) % round];
            all += weight;
        }
        double by = evened / all - (was[f] - rounds);
        hand[f] = unit_quat(both(by_degrees(by), hand[f]));
        for (int k = 0; k < PARTS_OF_WRIST; k++) if (along[k]) along[k][f] = unit_quat(both(by_degrees(by * GO_ALONG[k]), along[k][f]));
    }
    free(was);
    free(now);
}
