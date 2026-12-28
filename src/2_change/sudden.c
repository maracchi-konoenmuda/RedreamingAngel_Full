/* sudden.c: whether a change comes or goes so fast that it is no accent any more, but a jump.
 * In:     a change that was laid on a dancer, how she goes with it, and how she went before
 * Out:    how much of a jump it adds where it comes and where it goes, against the most that the check of faults lets pass
 * Test:   tests/2_change/test_change_limits.c */
#include "sudden.h"
#include "agreed.h"
#include <windows.h>

enum { THREE = 3 };                                  /* frames of which it takes to see a jump */
enum { BEFORE, WHOLLY, NOW, WAYS };                  /* how she went, how she would go if the change were wholly there, and how she goes */

static double jumps_in_place(const struct posed p[THREE], int bone) { return long_is(plus(minus(p[2].at[bone], p[1].at[bone]), minus(p[0].at[bone], p[1].at[bone]))); }
static double jumps_in_turn(const struct posed p[THREE], int bone)    /* degrees: the turn from the second to the third against that from the first to the second */
{
    struct quat first = both(back(p[0].turn[bone]), p[1].turn[bone]), then = both(back(p[1].turn[bone]), p[2].turn[bone]);
    return long_is(line_of(near_to(both(back(first), then), NO_TURN))) * DEGREES;
}

static void take_pose(const struct change *c, const struct moves *moves, int f, struct posed *p)    /* outside of the change she goes on as she did */
{
    if (f >= 0 && f < c->count) posed_take(p, moves, f);
    else change_pose_at(c, f + c->when.all.first, p);
}
static bool is_in_dance(const struct change *c, int f)
{
    int at = f + c->when.all.first - c->sources[c->dancer].begins;
    return at >= 0 && at < (int)c->her->clip->frames;
}

void sudden_of(const struct change *c, const struct moves *goes, double adds[SUDDEN_ENDS])
{
    const struct skeleton *s = &c->her->s;
    const struct moves *const moves[WAYS] = { c->was, c->to, goes };
    const struct frames ends[SUDDEN_ENDS] = { { 0, c->when.whole.first - c->when.all.first }, { c->when.whole.last - c->when.all.first, c->count - 1 } };
    struct posed p[WAYS][THREE];
    for (int w = 0; w < WAYS; w++) for (int k = 0; k < THREE; k++) posed_begin(&p[w][k], s);
    for (int end = 0; end < SUDDEN_ENDS; end++) {
        adds[end] = 0;
        for (int f = ends[end].first; f <= ends[end].last; f++) {
            if (!is_in_dance(c, f - 1) || !is_in_dance(c, f + 1)) continue;
            for (int w = 0; w < WAYS; w++) for (int k = 0; k < THREE; k++) take_pose(c, moves[w], f - 1 + k, &p[w][k]);
            const bool inside = f > 0 && f < c->count - 1;    /* at the very ends it goes over from the one way to the other, which nobody would do */
            for (int k = 0; k < PARTS_OF_BODY; k++) {
                const int bone = s->is[k];
                double place = jumps_in_place(p[BEFORE], bone), turn = jumps_in_turn(p[BEFORE], bone);
                if (inside && c->kind->comes == SOFTLY) { place = fmax(place, jumps_in_place(p[WHOLLY], bone)); turn = fmax(turn, jumps_in_turn(p[WHOLLY], bone)); }
                adds[end] = fmax(adds[end], fmax((jumps_in_place(p[NOW], bone) - place) * 1000 / PLACE_MAY_JUMP, (jumps_in_turn(p[NOW], bone) - turn) / TURN_MAY_JUMP));
            }
        }
    }
    for (int w = 0; w < WAYS; w++) for (int k = 0; k < THREE; k++) posed_end(&p[w][k]);
}
