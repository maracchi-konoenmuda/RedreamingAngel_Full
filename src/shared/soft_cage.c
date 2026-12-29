/* soft_cage.c: the cage round a dancer's chest, clothes and all, by which it gives way to her arms; which points of her go with it, and what of her arms presses.
 * In:     her file, with one outfit
 * Out:    the cage as she was built, and which bones carry it; each drawn point that goes with it, and where in it; the triangles of her arms
 * Test:   tests/shared/test_soft_cage.c
 *
 * It is laid once, as she was built, and then carried by her bones: so it goes as smoothly as they do, and nothing is looked for anew in a frame. soft_wrap.c says how far out it goes and how soft she is, by the help of soft_lift.c,
 * soft_points.c which drawn points are in it, soft_bones.c which bones carry it, and soft_arms.c what presses. */
#include "soft_cage.h"
#include "memory.h"
#include "soft_bones.h"
#include "soft_points.h"
#include "soft_wrap.h"
#include <stdlib.h>

enum { LAYERS = 6 };                                         /* 6 to 20 mm from one to the next, by how thick her flesh is */

/* Seen from the side of the skin, x to the left and y up, the third way goes out: as places are left-handed here, the numbers of such a cell multiply to less than 0. Who works with it goes by its size at rest. */
static struct vector *lay_nodes(const struct wrap *w, struct cage_size s, float *soft)
{
    struct vector *nodes = room_for(cage_nodes(s), sizeof *nodes);
    for (int z = 0; z < s.deep; z++) for (int y = 0; y < s.high; y++) for (int x = 0; x < s.wide; x++) {
        const int n = cage_node(s, x, y, z), column = y * s.wide + x;
        const float out = (float)z / (float)(s.deep - 1);
        nodes[n] = wrap_built(w, (struct vector){ (float)x, (float)y, mix(w->ribs[column], w->out[column], out) });
        soft[n] = w->soft[column] * out;                     /* evenly: so much of the way that the outermost layer may go */
    }
    return nodes;
}

bool soft_cage_lay(struct soft_cage *c, const struct character *her)
{
    struct sorted s;
    struct wrap w;
    struct pose built;
    *c = (struct soft_cage){ .her = her, .trunk = -1 };
    if (!pose_create(her, &built)) stop_for_memory();
    pose_take(her, &NOTHING_MOVES, 0, &built);
    pose_place(her, (struct spot){ 0 }, &built);
    sorted_begin(&s, her);
    if (wrap_lay(&w, &s, built.places)) {
        const struct cage_size size = c->size = (struct cage_size){ w.wide, w.high, LAYERS };
        c->trunk = s.trunk;
        c->soft = room_for(cage_nodes(size), sizeof *c->soft);
        c->built = room_for(cage_nodes(size), sizeof *c->built);
        struct vector *nodes = lay_nodes(&w, size, c->soft);
        c->points = points_take(&s, &w, size, nodes, built.places, &c->point_count);
        nodes_go_with(&c->nodes, &s, size, nodes, built.places, c->points, c->point_count);
        arms_take(&c->arms, &s, built.places);
        struct matrix *seen = seen_from(her, built.places, c->trunk);
        carried_place(&c->nodes, seen, c->built);
        free(seen), free(nodes);
    }
    wrap_free(&w);
    sorted_free(&s);
    pose_free(&built);
    return c->trunk >= 0;
}

void soft_cage_free(struct soft_cage *c)
{
    free(c->soft), free(c->built), free(c->points);
    carried_free(&c->nodes);
    arms_free(&c->arms);
    *c = (struct soft_cage){ .trunk = -1 };
}
