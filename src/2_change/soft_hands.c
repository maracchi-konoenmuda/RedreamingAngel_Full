/* soft_hands.c: the kind of change by which no hand flops over at the wrist and no finger snaps open or shut, and the one by which no elbow jerks: what is too fast or too sudden takes more frames.
 * In:     how the hand is turned on its forearm, and the fingers on the hand, or the forearm on the upper arm, in the frames of the line; by how many degrees a frame at most a wrist or an elbow may turn
 * Out:    the same turns, as near to them as may be without going faster, or setting off and stopping more suddenly. It takes as much time more before as behind, so that it stays on the beat. What is slow enough already stays to the last bit
 * Test:   tests/2_change/test_change_soft_hands.c
 *
 * A motion that was carried over from figures with other hands had wrists that went round by 130 degrees in 8 frames, by up to 29 in one; in Drop 1 no wrist turns by more than 11.
 * It also went at one speed from key to key, as along a ruler, and so set off and stopped within a frame.
 * Its elbows, which a game's own tool had set from where the hand is, leapt through straight: 13 degrees in a frame between two of 4.
 * How it is found: slower_way.c takes the four numbers of a turn as a place, which moves by half as many radians as the bone turns. All fingers of a hand are one such place together, so that they go by one clock:
 * a hand of which each finger goes at a time of its own makes signs that nobody meant. */
#include "kinds.h"
#include "memory.h"
#include "slower_way.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum { MOST_JOINTS = 15, A_TURN = 4 };               /* of the fingers and the thumb of a hand; numbers */
static const double LEAST = 4, MOST = 40;            /* degrees a frame */
static const double FINGERS_MAY = 3;                 /* so many times as far as a wrist, all joints of a hand together: 33 degrees of 11, as in Drop 1, where it is 30 to 33 in 99 of 100 frames. A single one then turns by up to 18 */
static const double IS_OTHER = 0.05;                 /* degrees; what would go elsewhere by less stays */

struct together { int bones[MOST_JOINTS], count; };  /* that go by one clock */

/* Gives back in how many frames they are turned otherwise. */
static int soften(struct change *c, const struct together *t, double most, double *fastest)
{
    const int N = t->count * A_TURN;
    double *way = room_for((size_t)c->count * N, sizeof *way);
    int other = 0;
    #define TURN(f, i) ((struct quat *)(way + (size_t)(f) * N + (i) * A_TURN))
    for (int f = 0; f < c->count; f++) for (int i = 0; i < t->count; i++) {
        const struct quat is = danced_at(c->was, f)[t->bones[i]].turn;
        *TURN(f, i) = f ? near_to(is, *TURN(f - 1, i)) : is;    /* written down so that it does not flip from frame to frame */
        if (f) *fastest = fmax(*fastest, degrees_apart(is, *TURN(f - 1, i)));
    }
    slower_way(way, c->count, N, most / DEGREES / 2);
    for (int f = 0; f < c->count; f++) {
        double off = 0;
        for (int i = 0; i < t->count; i++) { *TURN(f, i) = unit_quat(*TURN(f, i)); off = fmax(off, degrees_apart(*TURN(f, i), danced_at(c->was, f)[t->bones[i]].turn)); }
        if (off < IS_OTHER) continue;
        other++;
        for (int i = 0; i < t->count; i++) other_rows(c->to, t->bones[i])[f].turn = *TURN(f, i);
    }
    #undef TURN
    free(way);
    return other;
}

static bool how_fast(const struct change *c, const char *words, unsigned parts, double *most)
{
    int end = 0;
    return sscanf(words, " %lf %n", most, &end) == 1 && end && !words[end] && *most >= LEAST && *most <= MOST && !(c->line->parts & ~parts);
}

static bool make_soft_elbows(struct change *c, const char *words, char *why)
{
    double most = 0, fastest = 0;
    int elbows = 0;
    const unsigned arms = 1u << CHANGES_LEFT_ARM | 1u << CHANGES_RIGHT_ARM, hands = 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND;    /* an arm is always asked for with its hand */
    if (!(c->line->parts & arms) || !how_fast(c, words, arms | hands, &most)) return refuse(why, "soft-elbows needs %s", c->kind->needs);
    for (int side = 0; side < SIDES; side++) {
        const struct together elbow = { { c->her->s.is[on_side(FOREARM, side)] }, 1 };
        if (!change_asks(c, CHANGES_LEFT_ARM + side)) continue;
        if (!c->was->turned[elbow.bones[0]]) return refuse(why, "the dance does not move that arm.");
        elbows += soften(c, &elbow, most, &fastest);
    }
    change_tell(c, "elbows turn otherwise in %d frames, the fastest had %.0f degrees in a frame; ", elbows, fastest);
    return true;
}
const struct kind KIND_SOFT_ELBOWS = { "soft-elbows", "left-arm, right-arm or arms, and by how many degrees a frame at most an elbow may turn, from 4 to 40, as in: arms soft-elbows 16",
                                       AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_soft_elbows };

static bool make_soft_hands(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    double most = 0, fastest = 0;
    int wrists = 0, fingers = 0;
    if (!how_fast(c, words, 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND, &most)) return refuse(why, "soft-hands needs %s", c->kind->needs);
    for (int side = 0; side < SIDES; side++) {
        const int hand = s->is[on_side(HAND, side)];
        if (!change_asks(c, CHANGES_LEFT_HAND + side)) continue;
        if (!c->was->turned[hand]) return refuse(why, "the dance does not move that hand.");
        const struct together wrist = { { hand }, 1 };
        struct together all = { 0 };
        for (int i = 0; i < s->count; i++) if (c->was->turned[i] && body_finger(s->names[i], side) >= 0 && all.count < MOST_JOINTS) all.bones[all.count++] = i;
        wrists += soften(c, &wrist, most, &fastest);
        if (all.count) fingers += soften(c, &all, most * FINGERS_MAY, &fastest);
    }
    change_tell(c, "wrists turn otherwise in %d frames and fingers in %d, the fastest had %.0f degrees in a frame; ", wrists, fingers, fastest);
    return true;
}
const struct kind KIND_SOFT_HANDS = { "soft-hands", "left-hand, right-hand or hands, and by how many degrees a frame at most a wrist may turn, from 4 to 40, and all fingers of a hand together by 3 times as many, as in: hands soft-hands 11",
                                      AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_soft_hands };
