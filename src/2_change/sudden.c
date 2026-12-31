/* sudden.c: whether a change comes or goes so fast that it is no accent any more, but a jump.
 * In:     a change that was laid on a dancer, how she goes with it, and how she went before
 * Out:    how much of a jump it adds where it comes and where it goes, against the most that the check of faults lets pass
 * Test:   tests/2_change/test_change_limits.c */
#include "sudden.h"
#include "agreed.h"
#include <windows.h>

enum { THREE = 3 };                                  /* frames of which it takes to see a jump */
enum { BEFORE, WHOLLY, NOW, WAYS };                  /* how she went, how she would go if the change were wholly there, and how she goes */

/* One frame of one of these ways: how her bones hang, and where the needed ones are in the room. */
struct seen { const struct otherwise *with; const struct danced *in; int frame; };    /* with: NULL, or whose rows count before those of in */
static struct vec place_in(const struct seen *s, int bone) { return danced_is_at(s->in, s->frame, bone); }
static struct quat turn_of_bone(const struct seen *s, int bone) { return s->with ? other_at(s->with, s->frame, bone)->turn : danced_at(s->in, s->frame)[bone].turn; }

static double jumps_in_place(const struct seen p[THREE], int bone)
{
    const struct vec at = place_in(&p[1], bone);
    return long_is(plus(minus(place_in(&p[2], bone), at), minus(place_in(&p[0], bone), at)));
}
static double jumps_in_turn(const struct seen p[THREE], int bone)    /* degrees: the turn from the second to the third against that from the first to the second */
{
    const struct quat middle = turn_of_bone(&p[1], bone), first = both(back(turn_of_bone(&p[0], bone)), middle), then = both(back(middle), turn_of_bone(&p[2], bone));
    return long_is(line_of(near_to(both(back(first), then), NO_TURN))) * DEGREES;
}

static bool is_in_dance(const struct change *c, int f)
{
    int at = f + c->when.all.first - c->sources[c->dancer].begins;
    return at >= 0 && at < (int)c->her->clip->frames;
}

void sudden_of(const struct change *c, const struct otherwise *goes, double adds[SUDDEN_ENDS])
{
    const struct skeleton *s = &c->her->s;
    const bool softly = c->kind->comes == SOFTLY;
    const struct frames ends[SUDDEN_ENDS] = { { 0, c->when.whole.first - c->when.all.first }, { c->when.whole.last - c->when.all.first, c->count - 1 } };
    struct danced beyond[SUDDEN_ENDS];               /* the frame before the change, and the one behind it: there she goes on as she did */
    bool is_own[SUDDEN_ENDS];
    for (int end = 0; end < SUDDEN_ENDS; end++) {
        is_own[end] = change_frame(c, end ? c->when.all.last + 1 : c->when.all.first - 1, &beyond[end]);
        if (softly) { const int first = max(ends[end].first - 1, 0); other_follow(c->to, first, min(ends[end].last + 1, c->count - 1) - first + 1); }
    }
    for (int end = 0; end < SUDDEN_ENDS; end++) {
        adds[end] = 0;
        for (int f = ends[end].first; f <= ends[end].last; f++) {
            struct seen p[WAYS][THREE];
            if (!is_in_dance(c, f - 1) || !is_in_dance(c, f + 1)) continue;
            for (int k = 0; k < THREE; k++) {
                const int at = f - 1 + k;
                const bool is_beyond = at < 0 || at >= c->count;
                const struct seen before = { NULL, is_beyond ? &beyond[at >= 0] : c->was, is_beyond ? 0 : at };
                p[BEFORE][k] = before;
                p[WHOLLY][k] = is_beyond ? before : (struct seen){ c->to, &c->to->goes, at };
                p[NOW][k] = is_beyond ? before : (struct seen){ goes, &goes->goes, at };
            }
            const bool inside = f > 0 && f < c->count - 1;    /* at the very ends it goes over from the one way to the other, which nobody would do */
            for (int k = 0; k < PARTS_OF_BODY; k++) {
                const int bone = s->is[k];
                double place = jumps_in_place(p[BEFORE], bone), turn = jumps_in_turn(p[BEFORE], bone);
                if (inside && softly) { place = fmax(place, jumps_in_place(p[WHOLLY], bone)); turn = fmax(turn, jumps_in_turn(p[WHOLLY], bone)); }
                adds[end] = fmax(adds[end], fmax((jumps_in_place(p[NOW], bone) - place) * 1000 / PLACE_MAY_JUMP, (jumps_in_turn(p[NOW], bone) - turn) / TURN_MAY_JUMP));
            }
        }
    }
    for (int end = 0; end < SUDDEN_ENDS; end++) if (is_own[end]) danced_free(&beyond[end]);
}
