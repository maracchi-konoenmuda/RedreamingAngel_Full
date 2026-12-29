/* soft_points.c: which drawn points of a dancer go along with the cage round her chest, and where in it each lies.
 * In:     her file, with one outfit; the nodes of the cage, as she was built
 * Out:    of each such point its cell, where in that, and by how much it goes along
 * Test:   tests/shared/test_soft_cage.c */
#include "soft_points.h"
#include "both_ways.h"
#include "memory.h"
#include <stdlib.h>

static const float BEFORE_HER = 0.03f, NOT_ON_HER = 0.06f;   /* m over the cage: bows and pendants that hang there go along as what is under them does; and from the first to the second ever less, down to not at all */
static const float ARM_FROM = 0.5f;                          /* of 1: from there on what goes with an arm goes along with the cage ever less, and with the arm alone not at all. Up to there it goes wholly, or an arm would stay in the fold of her armpit */
static const float OUTSIDE = 1e-4f;                            /* of a cell; so little outside may be from rounding */

void corner_shares(const float on[3], float shares[8])
{
    for (int k = 0; k < 8; k++) shares[k] = (k & 1 ? on[0] : 1 - on[0]) * (k & 2 ? on[1] : 1 - on[1]) * (k & 4 ? on[2] : 1 - on[2]);
}
int corner_node(struct cage_size s, uint32_t cell, int corner) { return (int)cell + (corner & 1) + (corner >> 1 & 1) * s.wide + (corner >> 2) * s.wide * s.high; }

static struct vec corner_at(struct cage_size s, const struct vector *nodes, uint32_t cell, int corner)
{
    const struct vector v = nodes[corner_node(s, cell, corner)];
    return vec_is(v.x, v.y, v.z);
}

/* Where in a cell a place is: by Newton, as a cell is no box. It may turn out to lie beyond it. */
static void is_in_cell(struct cage_size s, const struct vector *nodes, uint32_t cell, struct vec place, double on[3])
{
    enum { TRIES = 12 };                                     /* each doubles how many digits are right; the first few find the way in a slanting cell */
    static const double NO_FURTHER = 3;                      /* cells beyond: that far off it only matters which way */
    struct vec corners[8];
    for (int k = 0; k < 8; k++) corners[k] = corner_at(s, nodes, cell, k);
    for (int t = 0; t < TRIES; t++) {
        struct vec off = times(place, -1), by[3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
        for (int k = 0; k < 8; k++) {
            const double x = k & 1 ? on[0] : 1 - on[0], y = k & 2 ? on[1] : 1 - on[1], z = k & 4 ? on[2] : 1 - on[2];
            off = plus_times(off, corners[k], x * y * z);
            by[0] = plus_times(by[0], corners[k], (k & 1 ? 1 : -1) * y * z), by[1] = plus_times(by[1], corners[k], (k & 2 ? 1 : -1) * x * z), by[2] = plus_times(by[2], corners[k], (k & 4 ? 1 : -1) * x * y);
        }
        const double size = inner(by[0], across(by[1], by[2]));
        if (size == 0) return;
        on[0] -= inner(off, across(by[1], by[2])) / size, on[1] -= inner(by[0], across(off, by[2])) / size, on[2] -= inner(by[0], across(by[1], off)) / size;
        for (int i = 0; i < 3; i++) on[i] = fmin(fmax(on[i], -NO_FURTHER), 1 + NO_FURTHER);
    }
}

/* Goes from cell to cell until it is the right one; what lies over the cage is put on its outermost layer. False if it lies beside it or under it. */
static bool find_cell(const struct wrap *w, struct cage_size s, const struct vector *nodes, struct vector at, struct pressed_point *p)
{
    enum { WALKS = 12 };                                     /* cells; the first guess is hardly ever off by more than one or two */
    const struct vector seen = wrap_seen(w, at);
    int c[3] = { (int)floorf(seen.x), (int)floorf(seen.y), 0 };
    const int most[3] = { s.wide - 2, s.high - 2, s.deep - 2 };
    if (c[0] < 0 || c[1] < 0 || c[0] > most[0] || c[1] > most[1]) return false;
    const int column = c[1] * w->wide + c[0];
    const float deep = (seen.z - w->ribs[column]) / (w->out[column] - w->ribs[column]) * (float)(s.deep - 1);
    c[2] = (int)fminf(fmaxf(deep, 0), (float)most[2]);
    double on[3] = { 0.5, 0.5, 0.5 };
    for (int walks = 0; ; walks++) {
        bool there = true;
        p->cell = (uint32_t)cage_node(s, c[0], c[1], c[2]);
        is_in_cell(s, nodes, p->cell, vec_is(at.x, at.y, at.z), on);
        for (int i = 0; i < 3 && walks < WALKS; i++) {
            const int goes = on[i] < -OUTSIDE && c[i] > 0 ? -1 : on[i] > 1 + OUTSIDE && c[i] < most[i] ? 1 : 0;
            c[i] += goes, on[i] = fmin(fmax(on[i] - goes, 0), 1);
            there = there && !goes;
        }
        if (there) break;
        if (walks == WALKS) return false;
    }
    is_in_cell(s, nodes, p->cell, vec_is(at.x, at.y, at.z), on);
    if (on[0] < -OUTSIDE || on[1] < -OUTSIDE || on[0] > 1 + OUTSIDE || on[1] > 1 + OUTSIDE || on[2] < -OUTSIDE) return false;
    for (int i = 0; i < 3; i++) p->on[i] = (float)fmin(fmax(on[i], 0), 1);
    if (on[2] <= 1 + OUTSIDE) return true;
    const struct spanned ends = spanned_of(w, fminf(fmaxf(seen.x, 0), (float)(w->wide - 1)), fminf(fmaxf(seen.y, 0), (float)(w->high - 1)));
    const float over = seen.z - spanned_at(&ends, w->out);
    p->share *= fminf(fmaxf((NOT_ON_HER - over) / (NOT_ON_HER - BEFORE_HER), 0), 1);
    return p->share > 0;
}

struct pressed_point *points_take(const struct sorted *s, const struct wrap *w, struct cage_size size, const struct vector *nodes, const struct matrix *built, int *count)
{
    struct pressed_point *points = NULL;
    *count = 0;
    for (uint32_t i = 0; i < s->her->part_count; i++) {
        const struct part *part = &s->her->parts[i];
        for (uint32_t v = 0; part->shown && v < part->head->vertices; v++) {
            const float hers = share_whose(s, part, v, OF_TRUNK) + share_whose(s, part, v, HANGS_ON_TRUNK), arm = share_whose(s, part, v, OF_ARM);
            struct pressed_point p = { .part = i, .vertex = v, .share = fminf(fminf(hers + arm, 1), (1 - arm) / (1 - ARM_FROM)) };
            struct pull pulls[4];
            const int pulled = pulls_of(part, v, pulls);
            if (!(hers > 0) || !(p.share > 0) || !find_cell(w, size, nodes, place_pulled(built, pulls, pulled), &p)) continue;
            if (p.on[2] >= 1 && arm > ARM_FROM) continue;    /* an arm that only passes over the cage, and presses */
            points = more_room(points, *count, sizeof *points);
            points[(*count)++] = p;
        }
    }
    return points;
}
