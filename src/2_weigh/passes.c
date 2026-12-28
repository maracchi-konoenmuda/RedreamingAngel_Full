/* passes.c: on which side of the other a limb is where two of them cross.
 * In:     where her limbs are, frame by frame, before anything is changed
 * Out:    for frames in which one is so deep in another that the nearest way out may be the wrong one: which way out is
 * Test:   tests/2_weigh/test_weigh.c
 *
 * Two forearms that touch have a side; two whose bones cross have none, or the wrong one. So the side is taken from the frames before and after, in which it is sure. If these do not agree,
 * the one goes past the other, and nothing is said: to lead it round by a given way moved a foot by 38 cm that needs 9. */
#include "passes.h"
#include "even.h"
#include "memory.h"
#include "weighed_pulls.h"
#include <windows.h>
#include <stdlib.h>

static const double SURE = 0.6;              /* of how thick both are: the bones so far apart have a side */
static const double AGREE = 0.5;             /* the two ways out go about the same way: the cosine between them */
enum { SHORTEST = 6, LONGEST = 240 };        /* frames; how a limb slips past in less nobody sees, but a foot would leave its way for it by 23 cm, over 40 frames; and limbs that are in each other for longer are a pose */

/* Folded hands have no side: they are where they are, and wrists lie on each other at their very ends. */
static bool are_together(const struct w_given *g, int her)
{
    for (int t = 0; t < g->tie_count; t++) if (g->ties[t].other_her == her && w_is_of_arm(g->ties[t].other_bone)) return true;
    return false;
}

void passes_take(struct known *k, int her)
{
    const struct w_figure *f = &k->figures[her];
    const int n = k->w.frames;
    struct w_given *g = &k->given[her * n];
    const struct w_pose *p = &k->w.poses[her * n];
    struct vec *off = room_for(n, sizeof *off);
    bool *is_deep = room_for(n, sizeof *is_deep);
    for (int pair = 0; pair < f->pair_count; pair++) {
        const struct w_round *r = &f->rounds[f->pairs[pair].one], *o = &f->rounds[f->pairs[pair].other];
        if (r->bone < W_CLAVICLE || o->bone < W_CLAVICLE) continue;    /* out of her trunk it goes the nearest way */
        const double thick = r->thick + o->thick - f->pairs[pair].may;
        for (int i = 0; i < n; i++) {
            struct vec at, there;
            w_nearest(w_on(&p[i], r->bone, r->from), w_on(&p[i], r->bone, r->to), w_on(&p[i], o->bone, o->from), w_on(&p[i], o->bone, o->to), &at, &there);
            off[i] = minus(at, there);
            is_deep[i] = !are_together(&g[i], her) && long_is(off[i]) < SURE * thick;
        }
        for (struct run run = { 0 }; next_run(is_deep, n, &run);) {
            const bool has_before = run.first > 0, has_after = run.after < n;
            if ((!has_before && !has_after) || run.after - run.first < SHORTEST || run.after - run.first > LONGEST) continue;
            const struct vec before = unit_vec(off[has_before ? run.first - 1 : run.after]), after = unit_vec(off[has_after ? run.after : run.first - 1]);
            if (inner(before, after) <= AGREE) continue;     /* from one side to the other: the nearest way out is the shortest way round too */
            for (int i = run.first; i < run.after; i++) {
                const double x = (i - run.first + 1.0) / (run.after - run.first + 1.0);
                const struct vec way = mix_vecs(before, after, x);
                if (g[i].kept_count < W_KEPT) g[i].kept[g[i].kept_count++] = (struct w_kept){ pair, unit_vec(way) };
            }
        }
    }
    free(off);
    free(is_deep);
}
