/* section.c: has what hangs on one dancer in one outfit go along with a section of her dance, and lays that on the dance.
 * In:     her file and her dance, which are open; the section; the lines of the dance's text
 * Out:    the dance, whose hair and clothes swing by it in the section and are as they were elsewhere; and how far they went
 * Test:   tests/3_swing/test_hang.c */
#include "section.h"
#include "follow.h"
#include "memory.h"
#include "stage.h"
#include <stdlib.h>

enum { RUN_UP = 150 };       /* frames; after them the longest cape goes as if it had begun long before: 0.4 degrees off at most, and mostly 0.01 */
enum { JOINS = 45 };         /* frames in which what the dance has otherwise before the section goes over into it, as in the joins of the earlier project */

static double goes_by(struct quat a, struct quat b) { return long_is(line_of(both(a, back(b)))); }    /* rad, from one to the other */

/* If the dance was worked out otherwise before the section, that does not end at once: what is there, against what would be, dies away. */
static void join_before(const struct hanging *h, const struct stage *s, struct quat *turns, int first, int last, double *joins)    /* first, last: of the section, in frames of the stage */
{
    for (int i = 0; i < h->count; i++) {
        const struct piece *p = &h->pieces[i];
        const struct quat *round = stage_round(s, first - 1);
        struct quat there = unit_quat(both(back(round[p->parent]), round[p->bone])), otherwise = both(there, back(turns[(size_t)(first - 1) * h->count + i]));
        *joins = fmax(*joins, goes_by(otherwise, NO_TURN));
        for (int f = first; f <= last && f < first + JOINS; f++) {
            struct quat *q = &turns[(size_t)f * h->count + i];
            *q = unit_quat(both(turn_by_share(NO_TURN, otherwise, fades(f - first + 1, 0, JOINS)), *q));
        }
    }
}

static void lay_on_dance(const struct hanging *h, struct tracks *dance, const struct quat *turns, int count, int first)    /* turns: from the section's first frame on */
{
    for (int i = 0; i < h->count; i++) {
        float *keys = tracks_keys(dance, h->pieces[i].bone, TRACK_TURN);
        for (int f = 0; f < count; f++) {
            float *key = keys + (size_t)(first + f) * 4;
            struct quat q = turns[(size_t)f * h->count + i];
            if (first + f) q = near_to(q, (struct quat){ key[-4], key[-3], key[-2], key[-1] });
            key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
        }
    }
}

bool section_swing(const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, struct frames of, struct frames within, bool *used, struct swung *swung, char why[REASON_ROOM])
{
    struct hanging h;
    struct stage s;
    *swung = (struct swung){ 0 };
    if (!hanging_begin(&h, her, dance, text, dancer, used, why)) { hanging_end(&h); return false; }
    swung->pieces = h.count;
    if (h.count) {
        int begins = of.first - 1 - RUN_UP;
        bool still = begins < within.first;
        if (still) begins = within.first - RUN_UP;    /* so long she stands in the first frame, until all hangs */
        int count = of.last + EVENED_OVER - begins + 1, first = of.first - begins, last = of.last - begins;
        struct quat *turns = room_for((size_t)count * h.count, sizeof *turns), *evened = room_for((size_t)count * h.count, sizeof *evened);
        stage_begin(&s, her, &dance->dance->clip, begins, count, within.first, within.last);
        follow(&h, &s, still, dance->dance->clip.rate, turns);
        follow_even(&h, turns, count, evened);
        if (of.first > within.first) join_before(&h, &s, evened, first, last, &swung->joins);
        for (int f = first; f <= last; f++) for (int i = 0; i < h.count; i++) swung->furthest = fmax(swung->furthest, goes_by(evened[(size_t)f * h.count + i], h.pieces[i].rest));
        lay_on_dance(&h, dance, evened + (size_t)first * h.count, last - first + 1, of.first);
        stage_end(&s);
        free(turns);
        free(evened);
    }
    hanging_end(&h);
    return true;
}
