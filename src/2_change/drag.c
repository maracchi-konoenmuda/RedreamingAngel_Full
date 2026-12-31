/* drag.c: the kind of change in which a hand drags behind its arm: it hangs back as the arm sets off, is straight again where that is fastest, and folds over as the arm brakes: drag, and then follow-through.
 * In:     how the arm carries the hand past the chest
 * Out:    the hand bent at the wrist by it; where the arm rests it is as it was. Her fingers go along
 * Test:   tests/2_change/test_change_counter.c */
#include "kinds.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { EVENED = 4, LATER = 1, SEEN_AROUND = 3 * EVENED, SEEN_BEFORE = SEEN_AROUND + LATER };    /* frames; a hand is too heavy to follow faster, so it is straight some 8 frames after the arm has stopped. It follows by one: in 48 swings of the game's own dance hands hang back by 6 degrees until the arm is fastest, are straight a frame after that, and fold over as far */
static const double LEAST_HARD = 6;                  /* m a second, a second: an arm that nowhere sets off so hard moves calmly, and its hand is to do so too */

/* How hard the arm pulled the hand along a little before each frame, m a second, a second, as the stage sees it. The body's own way does not count: she carries both along. */
static struct vec *pulls(const struct change *c, int side)
{
    const int all = c->count + SEEN_BEFORE + SEEN_AROUND, *is = c->her->s.is;
    struct vec *at = room_for(all, sizeof *at), *pull = room_for(c->count, sizeof *pull);
    struct posed p;
    posed_begin(&p, &c->her->s);
    for (int f = 0; f < all; f++) {
        change_pose_at(c, c->when.all.first + f - SEEN_BEFORE, &p);
        at[f] = minus(p.at[is[on_side(HAND, side)]], p.at[is[SPINE2]]);
    }
    posed_end(&p);
    for (int f = 0; f < c->count; f++) {
        double counted = 0, spread = 0;
        for (int k = -SEEN_AROUND; k <= SEEN_AROUND; k++) { const double counts = exp(-0.5 * k * k / (double)(EVENED * EVENED)); counted += counts; spread += counts * k * k; }
        for (int k = -SEEN_AROUND; k <= SEEN_AROUND; k++) {    /* the second slope of the evened way: that of a bell laid over it */
            const double counts = exp(-0.5 * k * k / (double)(EVENED * EVENED)) / counted, bell = counts * (k * k - spread / counted) / (double)(EVENED * EVENED * EVENED * EVENED);
            pull[f] = plus_times(pull[f], at[f + SEEN_AROUND + k], bell * FRAMES_A_SECOND * FRAMES_A_SECOND);
        }
    }
    free(at);
    return pull;
}

static int harder(const void *a, const void *b) { const double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static double as_a_rule_at_most(const struct vec *pull, int count)    /* what nineteen of twenty frames stay below */
{
    double *hard = room_for(count, sizeof *hard);
    for (int f = 0; f < count; f++) hard[f] = long_is(pull[f]);
    qsort(hard, count, sizeof *hard, harder);
    const double most = hard[count * 19 / 20];
    free(hard);
    return most;
}

static bool make_drag(struct change *c, const char *words, char *why)
{
    static const double MOST = 40;                   /* degrees; the animators' hands drag by 6 to 15 */
    const struct skeleton *s = &c->her->s;
    const unsigned hands = 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND;
    double by;
    int end = 0;
    if (sscanf(words, " %lf %n", &by, &end) != 1 || !end || words[end] || !(by > 0 && by <= MOST) || c->line->parts & ~hands) return refuse(why, "drag needs %s", c->kind->needs);
    struct posed p;
    posed_begin(&p, s);
    for (int side = 0; side < SIDES; side++) {
        const int hand = s->is[on_side(HAND, side)], fingers = s->is[on_side(FINGER, side)];
        if (!change_asks(c, CHANGES_LEFT_HAND + side)) continue;
        if (!c->was->turned[hand]) { posed_end(&p); return refuse(why, "the dance does not move that hand."); }
        struct vec *pull = pulls(c, side);
        const double hard = fmax(as_a_rule_at_most(pull, c->count), LEAST_HARD);
        for (int f = 0; f < c->count; f++) {
            posed_of(&p, c->was, f);
            const struct vec points = unit_vec(minus(p.at[fingers], p.at[hand])), off = without(pull[f], points);
            const double bends = by * tanh(long_is(off) / hard);
            if (long_is(off) == 0) continue;
            const struct quat round = both(turn_of(times(unit_vec(across(points, times(off, -1))), bends / DEGREES)), p.round[hand]);    /* what is pulled one way hangs over to the other */
            other_rows(c->to, hand)[f].turn = unit_quat(both(back(p.round[s->parent[hand]]), round));
        }
        free(pull);
    }
    posed_end(&p);
    return true;
}
const struct kind KIND_DRAG = { "drag", "left-hand, right-hand or hands, and by how many degrees at most, up to 40, as in: hands drag 10", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_drag };
