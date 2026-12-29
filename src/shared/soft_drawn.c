/* soft_drawn.c: the drawn triangles of a dancer that her soft chest carries, through which an arm must not show.
 * In:     the cage round her chest
 * Out:    these triangles, their corners, where in the cage each corner lies, and what carries it
 * Test:   tests/shared/test_soft_cage.c */
#include "soft_drawn.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const float MOSTLY_HERS = 0.5f;                       /* of 1: a triangle is one of her trunk, or of cloth that hangs there, if each of its corners goes with that by more */

static int point_at(const struct soft_cage *c, uint32_t part, uint32_t vertex)    /* -1 if it does not go with the cage */
{
    int low = 0, high = c->point_count;
    while (low < high) {
        const int middle = (low + high) / 2;
        const struct pressed_point *p = &c->points[middle];
        if (p->part < part || (p->part == part && p->vertex < vertex)) low = middle + 1; else high = middle;
    }
    return low < c->point_count && c->points[low].part == part && c->points[low].vertex == vertex ? low : -1;
}
static int beside(struct soft_drawn *d, uint32_t part, uint32_t vertex)    /* a corner beside the cage, once each time it is asked for */
{
    d->all = more_room(d->all, d->count, sizeof *d->all);
    d->all[d->count] = (struct pressed_point){ .part = part, .vertex = vertex };
    return d->count++;
}
static void take_triangles(struct soft_drawn *d, const struct soft_cage *c, const struct sorted *s)
{
    const struct character *who = c->her;
    for (uint32_t i = 0; i < who->part_count; i++) {
        const struct part *part = &who->parts[i];
        for (uint32_t k = 0; part->shown && k < part->head->patches; k++) {
            if (!is_seen(s, &part->patches[k])) continue;
            for (uint32_t t = part->patches[k].first; t + 2 < part->patches[k].first + part->patches[k].count; t += 3) {
                int one[3] = { -1, -1, -1 };
                bool hers = true, goes = false;
                for (int m = 0; m < 3 && hers; m++) {
                    hers = share_whose(s, part, part->indices[t + m], OF_TRUNK) + share_whose(s, part, part->indices[t + m], HANGS_ON_TRUNK) > MOSTLY_HERS;
                    one[m] = point_at(c, i, part->indices[t + m]);
                    goes = goes || one[m] >= 0;
                }
                if (!hers || !goes) continue;
                for (int m = 0; m < 3; m++) if (one[m] < 0) one[m] = beside(d, i, part->indices[t + m]);
                d->triangles = more_room(d->triangles, d->triangle_count, sizeof *d->triangles);
                memcpy(d->triangles[d->triangle_count++], one, sizeof one);
            }
        }
    }
}

void soft_drawn_take(struct soft_drawn *d, const struct soft_cage *c)
{
    struct sorted s;
    *d = (struct soft_drawn){ 0 };
    for (int i = 0; i < c->point_count; i++) { d->all = more_room(d->all, i, sizeof *d->all); d->all[i] = c->points[i]; }    /* one by one, as more_room has to know how much room there is */
    d->count = c->point_count;
    sorted_begin(&s, c->her);
    take_triangles(d, c, &s);
    sorted_free(&s);
    for (int i = 0; i < d->count; i++) {
        struct pull pulls[4];
        const int count = pulls_of(&c->her->parts[d->all[i].part], d->all[i].vertex, pulls);
        carried_add(&d->carried, pulls, count);
    }
}
void soft_drawn_free(struct soft_drawn *d)
{
    free(d->all), free(d->triangles);
    carried_free(&d->carried);
}
