/* warp.c: time that goes otherwise: which moment of a movement is seen in each frame. It only ever goes forwards, and never changes its pace at once.
 * In:     some moments, and in which frames they are to be seen; a movement
 * Out:    the moment that is seen in any frame; and how a bone is at a moment between two frames
 * Test:   tests/2_change/test_change.c
 *
 * Between two knots goes a curve of the third degree. It cannot turn back as long as the pace at neither end is more than three times that between them (Fritsch and Carlson). */
#include "warp.h"
#include <windows.h>

static const double FASTEST = 3;                     /* times as fast, or as slow, as before: beyond that a curve could turn back, and nobody would dance so */
static const double WHOLE = 1e-9;                    /* frames; so near to one it is that one, bit by bit */

bool warp_make(struct warp *w, double at_ends, int names, char why[REASON_ROOM])
{
    double pace[MOST_KNOTS] = { 0 };
    for (int i = 0; i + 1 < w->count; i++) {
        double takes = w->at[i + 1] - w->at[i], shows = w->seen[i + 1] - w->seen[i];
        if (takes <= 0 || shows <= 0) return refuse(why, "time would run backwards or stand still between frames %.0f and %.0f.", w->at[i] + names, w->at[i + 1] + names);
        pace[i] = shows / takes;
        if (at_ends > 0 && (pace[i] > FASTEST || pace[i] < 1 / FASTEST))
            return refuse(why, "from frame %.0f to %.0f she would go %.1f times as %s as before, and %.0f times is the most.", w->at[i] + names, w->at[i + 1] + names, pace[i] > 1 ? pace[i] : 1 / pace[i], pace[i] > 1 ? "fast" : "slow", FASTEST);
    }
    for (int i = 0; i < w->count; i++) {             /* the paces on both sides, the slower one counting more */
        if (!i || i == w->count - 1) { w->pace[i] = at_ends > 0 ? at_ends : pace[i ? i - 1 : 0]; continue; }
        double a = w->at[i] - w->at[i - 1], b = w->at[i + 1] - w->at[i];
        w->pace[i] = 3 * (a + b) / ((2 * b + a) / pace[i - 1] + (b + 2 * a) / pace[i]);
    }
    return true;
}

double warp_at(const struct warp *w, double f)
{
    int i = 0;
    if (f <= w->at[0]) return w->seen[0];
    if (f >= w->at[w->count - 1]) return w->seen[w->count - 1];
    while (f >= w->at[i + 1]) i++;
    double takes = w->at[i + 1] - w->at[i], x = (f - w->at[i]) / takes, y = 1 - x;
    return y * y * (1 + 2 * x) * w->seen[i] + x * x * (3 - 2 * x) * w->seen[i + 1] + takes * (x * y * y * w->pace[i] - x * x * y * w->pace[i + 1]);
}

/* ---- Between two frames ---- */

static int frame_before(double at, int count, double *beyond)    /* beyond: 0 if it is that frame itself */
{
    double near_one = floor(at + 0.5);
    int f = fabs(at - near_one) < WHOLE ? (int)near_one : (int)floor(at);
    *beyond = fabs(at - near_one) < WHOLE ? 0 : at - f;
    if (f < 0 || f >= count - 1) { *beyond = 0; return f < 0 ? 0 : count - 1; }
    return f;
}
/* Catmull and Rom's curve through b and c, seen from b. */
static struct vec curve(struct vec a, struct vec c, struct vec d, double x)
{
    struct vec first = minus(c, a), second = minus(plus(times(a, 2), times(c, 4)), d), third = plus(minus(d, a), times(c, -3));
    return times(plus(plus(times(first, x), times(second, x * x)), times(third, x * x * x)), 0.5);
}

struct vec place_seen(const struct danced *d, int bone, double at)
{
    double x;
    int f = frame_before(at, d->frames, &x);
    struct vec b = danced_at(d, f)[bone].place;
    return x == 0 ? b : plus(b, curve(minus(danced_at(d, max(f - 1, 0))[bone].place, b), minus(danced_at(d, f + 1)[bone].place, b), minus(danced_at(d, min(f + 2, d->frames - 1))[bone].place, b), x));
}

struct quat turn_seen(const struct danced *d, int bone, double at)
{
    double x;
    int f = frame_before(at, d->frames, &x);
    struct quat b = danced_at(d, f)[bone].turn, from = back(b);
    if (x == 0) return b;
    return unit_quat(both(turn_of(curve(line_of(both(danced_at(d, max(f - 1, 0))[bone].turn, from)), line_of(both(danced_at(d, f + 1)[bone].turn, from)), line_of(both(danced_at(d, min(f + 2, d->frames - 1))[bone].turn, from)), x)), b));
}
