/* find.c: finds where a dancer holds a pose, that is where both wrists are slow for long enough, and what is left between.
 * In:     where her hands are and how fast they go, frame by frame
 * Out:    the poses, one after the other as they are danced
 * Test:   tests/1_poses/test_poses.c */
#include "poses.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

const char *const TOLD_WORDS[TOLD] = { "left hand", "right hand", "gaze", "means" };

/* m/s, of the faster wrist against the neck: a pose is held once it is slower than the first, until it is faster than the second. Dancers let a pose drift on at up to 1 m/s with
 * arms held out, and strike the next at 3 to 10. There are two limits, as one about which the speed shakes would cut a moving hold in pieces. */
static const double HELD_BELOW = 1.0, HELD_UNTIL = 1.2;
enum { SHORTEST_HELD = FRAMES_A_SECOND / 5 };        /* frames; hands that turn round in a move are slow for less */
/* Two poses may follow each other so softly that the hands never get faster than a drift: an arm that is held up, and then bent. The hands are seen to set off between them, and to come to rest again. */
static const double SETS_OFF = 0.7, RESTS = 0.6;     /* m/s, how fast they get at least; and to which share of that they come down on both sides */
enum { SHORTEST_OF_TWO = 9 };                        /* frames of each of the two; less is the shaking of the reading */
enum { LONGEST_UNTOLD = FRAMES_A_SECOND };           /* frames without a moving hold; longer stretches get poses of their own */
static const double LEAST_SURE = 0.6;                /* below it a hand is mostly behind somebody, or behind herself; hands in plain view have 0.7 to 1 */
static const double AS_GOOD_AS_NONE = 100;           /* so much worse than any other is a frame in which she cannot be seen */

static bool is_covered(const struct sighted *at, int side) { return !at->is_read || at->sure[side] < LEAST_SURE; }
/* Somebody of whom most is covered may still hold both hands where they are seen, and then she is not out of sight. */
static bool is_gone(const struct sighted *at) { return !at->is_read || (at->hidden && is_covered(at, LEFT) && is_covered(at, RIGHT)); }
bool is_out_of_sight(const struct followed *f, int frame) { return is_gone(&f->at[frame - f->of.first]); }
bool is_hand_hidden(const struct followed *f, int frame, int side) { return is_covered(&f->at[frame - f->of.first], side); }

bool says_hidden(const char *told) { return !strncmp(told, HIDDEN_WORD, strlen(HIDDEN_WORD)); }

/* The frame in which the hands are slowest, and so sharpest, and seen most surely. */
static int calmest(const struct followed *f, int first, int after)
{
    int best = (first + after - 1) / 2;
    double least = INFINITY;
    for (int i = first; i < after; i++) {
        const double doubt = 1 - fmin(f->at[i].sure[LEFT], f->at[i].sure[RIGHT]), is = f->at[i].faster / HELD_BELOW + doubt + is_gone(&f->at[i]) * AS_GOOD_AS_NONE;    /* a hand that is not seen weighs as much as one that is not held */
        if (is < least) { least = is; best = i; }
    }
    return best;
}
static bool add(struct pose *poses, int *count, const struct followed *f, int dancer, bool held, int first, int after, int shown, char *why)
{
    if (*count == MOST_POSES) return refuse(why, "there are more than %d poses; take a shorter stretch by --frames.", MOST_POSES);
    poses[(*count)++] = (struct pose){ .dancer = dancer, .held = held, .frames = { first + f->of.first, after - 1 + f->of.first }, .shown = shown + f->of.first };
    return true;
}

static double slowest(const struct followed *f, int first, int after)
{
    double least = INFINITY;
    for (int i = first; i < after; i++) least = fmin(least, f->at[i].faster);
    return least;
}
/* A stretch in which the hands are slow is one pose, or several between which they set off. */
static bool add_held(struct pose *poses, int *count, const struct followed *f, int dancer, int first, int after, char *why)
{
    int splits = 0;
    for (int i = first + SHORTEST_OF_TWO; i <= after - SHORTEST_OF_TWO; i++) {
        const double is = f->at[i].faster;
        if (is >= SETS_OFF && (!splits || is > f->at[splits].faster) && slowest(f, first, i) <= RESTS * is && slowest(f, i, after) <= RESTS * is) splits = i;
    }
    if (splits) return add_held(poses, count, f, dancer, first, splits, why) && add_held(poses, count, f, dancer, splits, after, why);
    return add(poses, count, f, dancer, true, first, after, calmest(f, first, after), why);
}

/* What is left between two moving holds. A move that goes on for some seconds has several gestures, so each second of it gets a pose of its own, about the middle of that. */
static bool add_between(struct pose *poses, int *count, const struct followed *f, int dancer, int first, int after, char *why)
{
    const int frames = after - first, pieces = frames > LONGEST_UNTOLD ? frames / LONGEST_UNTOLD : 0;
    bool right = true;
    for (int k = 0; right && k < pieces; k++) {
        const int from = first + frames * k / pieces, until = first + frames * (k + 1) / pieces, aside = (until - from) / 4;
        right = add(poses, count, f, dancer, false, from, until, calmest(f, from + aside, until - aside), why);
    }
    return right;
}

static int as_danced(const void *a, const void *b)
{
    const struct pose *one = a, *other = b;
    return one->shown != other->shown ? one->shown - other->shown : one->dancer - other->dancer;
}

bool poses_find(const struct followed *followed, int dancers, struct pose *poses, int *count, char why[REASON_ROOM])
{
    bool right = true;
    *count = 0;
    for (int i = 0; right && i < dancers; i++) {
        const struct followed *f = &followed[i];
        const int frames = f->of.last - f->of.first + 1;
        bool now = false, *slow = room_for(frames, sizeof *slow);
        int told = 0;                                /* up to there each frame is spoken for */
        for (int k = 0; k < frames; k++) slow[k] = now = !is_gone(&f->at[k]) && f->at[k].faster < (now ? HELD_UNTIL : HELD_BELOW);
        for (struct run r = { 0 }; right && next_run(slow, frames, &r);) {
            if (r.after - r.first < SHORTEST_HELD) continue;
            right = add_between(poses, count, f, i, told, r.first, why) && add_held(poses, count, f, i, r.first, r.after, why);
            told = r.after;
        }
        right = right && add_between(poses, count, f, i, told, frames, why);
        free(slow);
    }
    qsort(poses, *count, sizeof *poses, as_danced);
    for (int k = 0; k < *count; k++) poses[k].number = k + 1;
    return right;
}
