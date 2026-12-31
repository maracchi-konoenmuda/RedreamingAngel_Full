/* cuts.c: chooses which part of each picture the model is shown: the cheapest way to part the frames into stretches with a cut each.
 * In:     the box round the dancers in each frame
 * Out:    a cut for each frame
 * Test:   tests/1_maps/test_make_maps.c */
#include "cuts.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

static const double ROOM_ROUND = 32;                         /* pixels on each side of the dancers, so that the model sees where they stand */
enum { MULTIPLE = 16, MOST_WIDE = VIDEO_WIDE, MOST_HIGH = VIDEO_HIGH / MULTIPLE * MULTIPLE };    /* pixels: such sides alone fit the model */
enum { LEAST_HELD = 30, MOST_HELD = 150 };                   /* maps, 1 and 5 s: so long a cut stays */
static const double CHANGE_COSTS = 40000. * 30;              /* pixels: a new cut has to save as many, or it is not worth its flicker */

static int in_multiples(double pixels, int most) { return (int)fmin(ceil(pixels / MULTIPLE) * MULTIPLE, most); }
static int begins_at(double from, double to, int side, int whole) { return (int)fmin(fmax((from + to - side) / 2, 0), whole - side); }    /* in the middle, but within the picture */
static struct file_cut cut_round(struct box b)
{
    b.left -= ROOM_ROUND, b.top -= ROOM_ROUND, b.right += ROOM_ROUND, b.bottom += ROOM_ROUND;
    const int wide = in_multiples(b.right - b.left, MOST_WIDE), high = in_multiples(b.bottom - b.top, MOST_HIGH);
    return (struct file_cut){ .left = begins_at(b.left, b.right, wide, VIDEO_WIDE), .top = begins_at(b.top, b.bottom, high, VIDEO_HIGH), .wide = wide, .high = high };
}
static struct box box_round(struct box a, struct box b) { return (struct box){ fmin(a.left, b.left), fmin(a.top, b.top), fmax(a.right, b.right), fmax(a.bottom, b.bottom) }; }

static bool fill_gaps(struct outlines *o)    /* a frame without dancers gets the box of the nearest one that has some; false if none has */
{
    for (int i = 0; i < o->count; i++) {
        if (o->any[i]) continue;
        int from = -1;
        for (int k = 0; k < o->count; k++) if (o->any[k] && (from < 0 || abs(k - i) < abs(from - i))) from = k;
        if (from < 0) return false;
        o->boxes[i] = o->boxes[from];
    }
    return true;
}

bool plan_cuts(struct outlines *o, struct file_cut *cuts, char why[REASON_ROOM])
{
    const int n = o->count;
    if (!fill_gaps(o)) return refuse(why, "there is no dancer in any of these frames.");
    double *best = room_for(n + 1, sizeof *best);            /* what the first so many frames cost at least */
    int *came = room_for(n + 1, sizeof *came);               /* where the last stretch of these begins */
    for (int end = 1; end <= n; end++) {
        struct box all = o->boxes[end - 1];
        const int least = min(LEAST_HELD, n);                /* fewer frames than that are one stretch */
        best[end] = INFINITY;
        for (int begin = end - 1; begin >= max(0, end - MOST_HELD); begin--) {
            all = box_round(all, o->boxes[begin]);
            if (end - begin < least || isinf(best[begin])) continue;
            const struct file_cut c = cut_round(all);
            const double costs = best[begin] + (double)c.wide * c.high * (end - begin) + CHANGE_COSTS;
            if (costs <= best[end]) best[end] = costs, came[end] = begin;    /* of two that cost the same the longer one */
        }
    }
    for (int end = n; end > 0; end = came[end]) {
        struct box all = o->boxes[end - 1];
        for (int i = came[end]; i < end; i++) all = box_round(all, o->boxes[i]);
        const struct file_cut c = cut_round(all);
        for (int i = came[end]; i < end; i++) cuts[i] = c, cuts[i].frame = o->first + i * EACH_FRAME;
    }
    free(best);
    free(came);
    return true;
}
