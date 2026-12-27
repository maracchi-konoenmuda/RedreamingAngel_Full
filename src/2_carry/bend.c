/* bend.c: how somebody is posed in one frame, and how a leg or an arm of theirs is bent so that its end comes somewhere.
 * In:     a skeleton, and how its bones are turned as their parents see them
 * Out:    the same with the limb bent; and where all bones are in the room
 * Test:   tests/2_carry/test_carry.c */
#include "bend.h"
#include "memory.h"
#include <stdlib.h>

void posed_begin(struct posed *p, const struct skeleton *s)
{
    size_t n = (size_t)s->count;
    *p = (struct posed){ s, room_for(n, sizeof *p->place), room_for(n, sizeof *p->at), room_for(n, sizeof *p->turn), room_for(n, sizeof *p->round) };
}

void posed_end(struct posed *p)
{
    free(p->place);
    free(p->at);
    free(p->turn);
    free(p->round);
}

void posed_take(struct posed *p, const struct moves *m, int frame)
{
    for (int i = 0; i < p->s->count; i++) { p->place[i] = place_of(p->s, m, i, frame); p->turn[i] = turn_in(p->s, m, i, frame); }
    posed_follow(p);
}

void posed_follow(struct posed *p) { skeleton_follow(p->s, p->place, p->turn, p->at, p->round); }

struct limb limb_of(const struct skeleton *s, enum part_of_body first, int side)
{
    return (struct limb){ s->is[on_side(first, side)], s->is[on_side(first + 1, side)], s->is[on_side(first + 2, side)] };
}

void limb_bend(struct posed *p, struct limb limb, struct vec to)
{
    static const double SURE = 0.001;    /* m; a limb that is all but straight bends about its hinge */
    struct vec from = p->at[limb.upper], upper = minus(p->at[limb.lower], from), lower = minus(p->at[limb.end], p->at[limb.lower]), whole = minus(p->at[limb.end], from), goal = minus(to, from);
    double a = long_is(upper), b = long_is(lower), had = long_is(whole), far = long_is(goal), left = fmax(a + b - had, 1e-6);
    if (far > had) far = a + b - left * left / (left + far - had);    /* the further it is stretched the less it gives, so that it never snaps straight */
    struct vec was = unit_vec(whole), way = unit_vec(goal), hinge = across(turn_vec(p->round[limb.lower], (struct vec){ 0, 0, 1 }), was), side = without(upper, was);
    side = plus_times(side, hinge, inner(hinge, side) < 0 ? -SURE : SURE);
    side = turn_vec(shortest(was, way), unit_vec(without(side, was)));
    double along = (a * a + far * far - b * b) / (2 * far), aside = sqrt(fmax(a * a - along * along, 0));
    struct vec joint = plus(times(way, along), times(side, aside));    /* from where the limb begins */
    struct quat kept = p->round[limb.end], first = unit_quat(both(shortest(upper, joint), p->round[limb.upper]));
    struct quat second = unit_quat(both(shortest(lower, minus(times(way, far), joint)), p->round[limb.lower]));
    p->turn[limb.upper] = unit_quat(both(back(p->round[p->s->parent[limb.upper]]), first));
    p->turn[limb.lower] = unit_quat(both(back(first), second));
    p->turn[limb.end] = unit_quat(both(back(second), kept));
    posed_follow(p);
}
