/* edges.c: where in a section the new dance goes over into what is around it: never in a fast stretch of a move.
 * In:     the frames asked for; what was read of all dancers in them, and the movement as it is; the moves of the dance's text
 * Out:    the frames that are carried over: the same, or somewhat fewer at an end, where all of them are calmer
 * Test:   tests/2_carry/test_edges.c */
#include "edges.h"
#include "memory.h"
#include <stdlib.h>

/* Where a section goes over the most of it does so in the middle of those frames: so many frames from the end that middle lies, and so many before and after it count. */
enum { MIDDLE_IN = IN_FROM + IN_OVER / 2, MIDDLE_OUT = (OUT_FROM + OUT_BEFORE) / 2, ABOUT = 9 };
enum { FURTHEST = 36 };                                      /* frames that an end may lie further in: more than one beat of a fast song, so that every beat's calm part is within reach */
enum { SETTLES = 12 };                                       /* frames after a key pose, if no moving hold is said: 0.2 s, in which a body comes to rest */
static const double FAST = 1.25;                              /* times as fast as they mostly go in these frames: only there it lies in a fast stretch, and gives way */
static const double WORTH_IT = 0.7;                          /* of how fast they go at the very end: only where they are slower than that, a gain of a third or so, it is worth the frames that it costs */

/* How fast bodies turn, those of the dance as it is and those that were read: degrees a frame, the mean of these parts and of all dancers. */
static double *find_speeds(const struct on_stage *all, int count, const struct skeleton *s, struct stretch of)
{
    static const int LOOKED_AT[] = { PELVIS, SPINE2, HEAD, THIGH, THIGH + OF_ONE_SIDE - THIGH, UPPER_ARM, UPPER_ARM + OF_ONE_SIDE - THIGH, FOREARM, FOREARM + OF_ONE_SIDE - THIGH };
    enum { PARTS = _countof(LOOKED_AT) };
    double *speeds = room_for(of.count, sizeof *speeds);
    struct vec *at = room_for(s->count, sizeof *at);
    struct quat *round = room_for(s->count, sizeof *round), was[PARTS] = { 0 };
    for (int who = 0; who < count; who++) {
        struct moves is;
        movement_take(&all[who].movement, s, of.first, of.count, &is);
        for (int f = 0; f < of.count; f++) {
            skeleton_pose(s, &is, f, at, round);
            for (int k = 0; k < PARTS; k++) {
                const struct quat *read = all[who].taken.turns[LOOKED_AT[k]];
                struct quat now = round[s->is[LOOKED_AT[k]]];
                if (f) speeds[f] += long_is(line_of(both(now, back(was[k])))) + (read ? long_is(line_of(unit_quat(both(read[f], back(read[f - 1]))))) : 0);
                was[k] = now;
            }
        }
        moves_free(&is);
    }
    for (int f = 0; f < of.count; f++) speeds[f] *= DEGREES / (2 * PARTS * count);
    free(at);
    free(round);
    return speeds;
}

static double about(const double *speeds, int count, int middle)
{
    double sum = 0;
    int first = max(middle - ABOUT, 1), last = min(middle + ABOUT, count - 1);
    for (int f = first; f <= last; f++) sum += speeds[f];
    return sum / max(last - first + 1, 1);
}

enum said { NOTHING_SAID, SAID_TO_MOVE, SAID_TO_SETTLE };
static enum said said_of(const struct dance_text *t, int frame)    /* what the lines "move" have there; a frame of the timeline */
{
    enum said is = NOTHING_SAID;
    for (int i = 0; i < t->move_count; i++) {
        const struct move_text *m = &t->moves[i];
        if (frame >= m->frames.last && frame <= max(m->held, m->frames.last + SETTLES)) return SAID_TO_SETTLE;
        if (frame > m->frames.first && frame < m->frames.last) is = SAID_TO_MOVE;
    }
    return is;
}

/* By how many frames an end is to lie further in. from: the middle of going over if it stays; way: 1 at the beginning, -1 at the end; most: that many at most. */
static int further_in(const double *speeds, int count, const struct dance_text *t, int begins, int from, int way, int most)
{
    int best = 0;
    enum said best_is = said_of(t, begins + from);
    double stays = about(speeds, count, from), least = stays * WORTH_IT, mean = 0;
    for (int f = 1; f < count; f++) mean += speeds[f] / (count - 1);
    if (best_is == NOTHING_SAID && stays <= FAST * mean) return 0;
    for (int by = 1; by <= most; by++) {
        enum said is = said_of(t, begins + from + by * way);
        double speed = about(speeds, count, from + by * way);
        bool calmer = speed < least, settles = is == SAID_TO_SETTLE && best_is != SAID_TO_SETTLE;
        if (is == SAID_TO_SETTLE ? settles || calmer : best_is != SAID_TO_SETTLE && calmer) { best = by; best_is = is; least = speed; }
    }
    return best;
}

struct stretch edges_find(const struct on_stage *all, int count, const struct skeleton *s, const struct dance_text *text, struct stretch of, int least)
{
    double *speeds = find_speeds(all, count, s, of);
    int begins = dance_text_frame(text->begins) + of.first, spare = max(of.count - least, 0), in = 0, out = 0;
    if (!of.free_in) in = further_in(speeds, of.count, text, begins, MIDDLE_IN, 1, min(spare, FURTHEST));
    if (!of.free_out) out = further_in(speeds, of.count, text, begins, of.count - 1 - MIDDLE_OUT, -1, min(spare - in, FURTHEST));
    free(speeds);
    of.first += in;
    of.count -= in + out;
    return of;
}
