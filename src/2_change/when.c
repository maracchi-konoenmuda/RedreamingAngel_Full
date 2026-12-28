/* when.c: when a change is there: from which frame to which it is laid on, and how softly it comes and goes.
 * In:     a line of the dance's text, and the moves that it may name
 * Out:    its frames, and how much of it is there in each
 * Test:   tests/2_change/test_change.c
 *         What begins with the dance, or one part after another, is tested by tests/2_change/test_change_alive.c. */
#include "kinds.h"
#include "touch.h"
#include <windows.h>

enum { GOES_OVER = 42 };                             /* frames; to go over to another movement both feet have to step, one after the other */
enum { LONG_AFTER = 120 };                           /* frames; what begins later than that after a move is not what follows it */
enum { LEAST = 4 };                                  /* frames; what is shorter has nothing between its ends that could change */

static const unsigned STEPPING = 1u << CHANGES_HIPS | 1u << CHANGES_LEFT_LEG | 1u << CHANGES_RIGHT_LEG;    /* parts for which feet may have to step, and that takes time */

static int soft_way(const struct kind *kind) { return kind->feet == FEET_GO_OVER ? GOES_OVER : TOUCH_COMES; }

/* A move is laid on from the key pose before it to the one after it; what follows only later than usual does not count. */
static void on_a_move(const struct dance_text *t, const struct change_text *l, const struct kind *kind, bool on_the_way, struct when *w)
{
    const struct move_text *m = &t->moves[l->move], *next = l->move + 1 < t->move_count ? m + 1 : NULL;
    int held = m->held != NO_FRAME ? m->held : m->frames.last, reaches = kind->there == INTO_THE_NEXT ? LONG_AFTER : soft_way(kind);
    w->before = m->frames.first;
    w->key = m->frames.last;
    if (on_the_way) return;
    w->whole = (struct frames){ m->frames.last, held };
    w->all.last = held + soft_way(kind);
    if (next && next->frames.first <= held + reaches && next->frames.last > held) {
        w->whole.last = max(held, next->frames.first);
        w->all.last = next->frames.last;
    }
}

bool when_of(const struct dance_text *t, const struct change_text *l, const struct kind *kind, struct when *w, char why[REASON_ROOM])
{
    bool on_the_way = kind->there == ON_THE_WAY || l->about == ABOUT_KEY;    /* what goes by the key pose leaves that as it is */
    int goes = l->goes, comes = l->comes;
    *w = (struct when){ l->frames, l->frames, NO_FRAME, NO_FRAME };
    if (l->move != NO_MOVE) on_a_move(t, l, kind, on_the_way, w);
    if (w->all.last - w->all.first < LEAST) return refuse(why, "frames %d to %d are too few to change anything between them.", w->all.first, w->all.last);
    if (kind->comes == BY_ITSELF && (comes != NOT_SAID || goes != NOT_SAID)) return refuse(why, "%s comes and goes by itself: comes and goes say nothing here.", kind->word);
    if (l->move == NO_MOVE || on_the_way) {
        int soft = min(soft_way(kind), (w->all.last - w->all.first) / 3);
        if (comes == NOT_SAID && w->all.first == dance_text_frame(t->begins) && (kind->keeps_feet || !(l->parts & STEPPING))) comes = 0;    /* nothing was before it from which it could come */
        if (comes == NOT_SAID) comes = soft;
        if (goes == NOT_SAID) goes = soft;
    }
    if (comes != NOT_SAID) w->whole.first = w->all.first + comes;
    if (goes != NOT_SAID) w->whole.last = w->all.last - goes;
    return w->whole.first <= w->whole.last || refuse(why, "it takes longer to come and to go than there are frames from %d to %d.", w->all.first, w->all.last);
}

void when_share(const struct when *w, double by, double waits, double *share)
{
    double comes = w->whole.first - w->all.first, goes = w->all.last - w->whole.last;
    for (int f = w->all.first; f <= w->all.last; f++) {
        double there = comes > 0 ? eased(((f - w->all.first) / comes - waits) / (1 - waits)) : 1;
        *share++ = by * there * eased((w->all.last - f) / max(goes, 1) / (1 - waits));
    }
}
