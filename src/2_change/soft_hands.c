/* soft_hands.c: the kind of change by which no hand flops over at the wrist and no finger snaps open or shut: a way that is too fast takes more frames.
 * In:     how the hand is turned on its forearm, and the fingers on the hand, in the frames of the line; by how many degrees a frame at most a wrist may turn
 * Out:    the same way, pose after pose, at other times: a wrist lands later, as what follows through, and fingers set off as much earlier as they land later. What is slow enough already stays to the last bit
 * Test:   tests/2_change/test_change_soft_hands.c
 *
 * A motion that was carried over from figures with other hands had wrists that went round by 130 degrees in 8 frames, by up to 29 in one; in Drop 1 no wrist turns by more than 11.
 * It also went at one speed from key to key, as along a ruler, and so set off and stopped within a frame.
 * How it is found: how far the hand has turned since the first frame only grows, whatever way it turns. So its steps are cut out where they are too large and laid down again as a bell of the same sum,
 * so wide that its top is as much as may be. The hand is then shown where it has turned by as much, and goes by the same way to the same place; only where it turns back is the corner rounded. */
#include "kinds.h"
#include "memory.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MOST_JOINTS = 15 };                           /* of the fingers and the thumb of a hand */
static const double LEAST = 4, MOST = 40;            /* degrees a frame */
static const double FOOT_OF_IT = 0.1;                /* of its fastest step: what is slower before and after belongs to the hold */
static const double NEXT_ONE = 1.15;                 /* where the steps grow again by so much another way begins */
static const double SOFTLY_BY = 0.35;                /* of the most that it may turn in a frame: by so much at most that changes from one frame to the next. In Drop 1 it is less than 1.2 in 99 frames of 100 */
/* Of the frames that a way gains, which share comes before it. A wrist follows its arm, so most of them come behind. Fingers land with the arm: with 0.25 an index pointed only once the arm had long stood there,
 * and with 1 a hand left its shape while that was still to be seen. */
static const double WRIST_EARLIER = 0.25, FINGERS_EARLIER = 0.5;
static const double FINGERS_MAY = 1.4;               /* so many times as fast as a wrist: in Drop 1 a finger turns by up to 15 degrees in a frame at its root, and a wrist by up to 11 */
static const double NEAR_ENOUGH = 1.02;              /* of the most that may be: what two bells that overlap may come to */
enum { MOST_TURNS = 200 };                           /* so often a way that is too fast is looked for; two that grow into each other are one the next time */

/* ---- The steps ---- */

static double sudden(const double *step, int f) { return fabs(step[f] - step[f - 1]); }    /* f: 1 or more */

/* step: by how many degrees it turns from each frame to the next. Gives back how many ways were too fast, or set off or stopped too suddenly. */
static int widen(double *step, int count, double most, double earlier)
{
    const double softly = most * SOFTLY_BY;          /* degrees a frame, from one frame to the next */
    int ways = 0;
    for (; ways < MOST_TURNS; ways++) {
        int top = 0, jolt = 1;
        for (int f = 1; f < count; f++) {
            if (step[f] > step[top]) top = f;
            if (sudden(step, f) > sudden(step, jolt)) jolt = f;
        }
        if (step[top] <= most * NEAR_ENOUGH) {
            if (sudden(step, jolt) <= softly * NEAR_ENOUGH) break;
            top = step[jolt] > step[jolt - 1] ? jolt : jolt - 1;    /* the way that begins or ends there */
            while (top + 1 < count && step[top + 1] > step[top]) top++;
            while (top > 0 && step[top - 1] > step[top]) top--;
        }
        const double fastest = step[top];
        int first = top, last = top;
        while (first > 0 && step[first - 1] > FOOT_OF_IT * fastest && step[first - 1] <= step[first] * NEXT_ONE) first--;
        while (last + 1 < count && step[last + 1] > FOOT_OF_IT * fastest && step[last + 1] <= step[last] * NEXT_ONE) last++;
        double sum = 0, bells = 0;
        for (int f = first; f <= last; f++) { sum += step[f]; step[f] = 0; }
        /* The mean of a bell is half of its top, and where it is steepest it goes up by PI times its top over its width. */
        const int was = last - first + 1, wide = min(max(max((int)ceil(2 * sum / most), (int)ceil(sqrt(2 * HALF_ROUND * sum / softly))), was + 1), count);
        const int from = min(max(first - (int)((wide - was) * earlier), 0), count - wide);
        for (int k = 0; k < wide; k++) bells += 1 - cos(2 * HALF_ROUND * (k + 0.5) / wide);
        for (int k = 0; k < wide; k++) step[from + k] += sum * (1 - cos(2 * HALF_ROUND * (k + 0.5) / wide)) / bells;
    }
    return ways;
}

/* ---- The bones that go together: the hand alone, or all its fingers, as a hand of which each finger goes at a time of its own makes signs that nobody meant ---- */

/* Where a hand turns back it was slow, and may be fast there now: it would hit the turn like a wall. So where it is shown at another moment the turn is rounded, over the frames beside it. */
static void round_off(struct on_parent *rows, const bool *other, int count)
{
    enum { BESIDE = 4 };                             /* frames to either side; with 2 a wrist still changed its speed by up to 11 degrees a frame in one, and with more it gets less far over */
    struct quat *sharp = room_for(count, sizeof *sharp);
    for (int f = 0; f < count; f++) sharp[f] = rows[f].turn;
    for (int f = 0; f < count; f++) {
        struct quat sum = { 0 };
        if (!other[f]) continue;
        for (int k = -BESIDE; k <= BESIDE; k++) {
            const double counts = 1 + cos(HALF_ROUND * k / (BESIDE + 1));
            const struct quat q = near_to(sharp[min(max(f + k, 0), count - 1)], sharp[f]);
            sum = (struct quat){ sum.x + counts * q.x, sum.y + counts * q.y, sum.z + counts * q.z, sum.w + counts * q.w };
        }
        rows[f].turn = unit_quat(sum);
    }
    free(sharp);
}

struct together { int bones[MOST_JOINTS], count; double earlier; };

static int soften(struct change *c, const struct together *t, double most, double *fastest)
{
    static const double NOTHING = 1e-6;              /* degrees; what is left of adding up the same steps in another order */
    const int count = c->count;
    double *step = room_for(count, sizeof *step), *was = room_for(count, sizeof *was), *is = room_for(count, sizeof *is);
    for (int f = 0; f + 1 < count; f++) {
        for (int i = 0; i < t->count; i++) step[f] = fmax(step[f], degrees_apart(danced_at(c->was, f)[t->bones[i]].turn, danced_at(c->was, f + 1)[t->bones[i]].turn));
        was[f + 1] = was[f] + step[f];
        *fastest = fmax(*fastest, step[f]);
    }
    const int ways = widen(step, count - 1, most, t->earlier);
    for (int f = 0; ways && f + 1 < count; f++) is[f + 1] = is[f] + step[f];
    bool *other = room_for(count, sizeof *other);    /* it is shown at another moment there */
    for (int f = 0, seen = 0; ways && f < count; f++) {
        other[f] = fabs(is[f] - was[f]) >= NOTHING;
        if (!other[f]) continue;
        while (seen + 2 < count && was[seen + 1] < is[f]) seen++;    /* both only grow */
        const double wide = was[seen + 1] - was[seen], share = wide > 0 ? limit((is[f] - was[seen]) / wide, 0, 1) : 0;
        for (int i = 0; i < t->count; i++) {
            const struct quat from = danced_at(c->was, seen)[t->bones[i]].turn, to = danced_at(c->was, seen + 1)[t->bones[i]].turn;
            other_rows(c->to, t->bones[i])[f].turn = unit_quat(turn_by_share(from, near_to(to, from), share));
        }
    }
    for (int i = 0; ways && i < t->count; i++) round_off(other_rows(c->to, t->bones[i]), other, count);
    free(other);
    free(step);
    free(was);
    free(is);
    return ways;
}

static bool make_soft_hands(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    const unsigned hands = 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND;
    double most = 0, fastest = 0;
    int end = 0, ways = 0;
    if (sscanf(words, " %lf %n", &most, &end) != 1 || !end || words[end] || !(most >= LEAST && most <= MOST) || c->line->parts & ~hands) return refuse(why, "soft-hands needs %s", c->kind->needs);
    for (int side = 0; side < SIDES; side++) {
        const int hand = s->is[on_side(HAND, side)];
        if (!change_asks(c, CHANGES_LEFT_HAND + side)) continue;
        if (!c->was->turned[hand]) return refuse(why, "the dance does not move that hand.");
        const struct together wrist = { { hand }, 1, WRIST_EARLIER };
        struct together fingers = { .earlier = FINGERS_EARLIER };
        for (int i = 0; i < s->count; i++) if (c->was->turned[i] && body_finger(s->names[i], side) >= 0 && fingers.count < MOST_JOINTS) fingers.bones[fingers.count++] = i;
        ways += soften(c, &wrist, most, &fastest);
        if (fingers.count) ways += soften(c, &fingers, most * FINGERS_MAY, &fastest);
    }
    change_tell(c, "%d ways of wrists and fingers take longer, the fastest had %.0f degrees in a frame; ", ways, fastest);
    return true;
}
const struct kind KIND_SOFT_HANDS = { "soft-hands", "left-hand, right-hand or hands, and by how many degrees a frame at most a wrist may turn, from 4 to 40, and fingers 1.4 times as many, as in: hands soft-hands 11",
                                      AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_soft_hands };
