/* in_the_room.c: a chest that faces the room as in a clip, on hips that go their own way.
 * In:     how she goes in some frames in the clip, and how she is to go: her hips by the dance, her back as in the clip
 * Out:    her back, bent so that her chest is turned in the room as in the clip
 * Test:   tests/2_bring/test_bring.c
 *
 * Were each bone only turned as its parent sees it, all that hips do otherwise would go on into the chest, and an arm's length further out it would be most: a hand held out at the
 * audience would point past it. So the back takes up the difference, and head and arms, which hang on the chest, are turned in the room as in the clip. */
#include "in_the_room.h"

enum { JOINTS = 3 };
static const int BACK[JOINTS] = { SPINE, SPINE1, SPINE2 };       /* each takes up as much of it, so that the back bends as one curve */

static struct quat turned_in_room(const struct danced *d, int bone, int f)
{
    const struct on_parent *hung = danced_at(d, f);
    struct quat t = NO_TURN;
    for (; bone >= 0; bone = d->s->parent[bone]) t = both(hung[bone].turn, t);
    return unit_quat(t);
}

void chest_in_the_room(const struct danced *clip, struct danced *to, bool *is_set)
{
    const struct skeleton *s = to->s;
    const int hips = s->parent[s->is[SPINE]];
    for (int j = 0; j < JOINTS; j++) to->turned[s->is[BACK[j]]] = is_set[s->is[BACK[j]]] = true;
    for (int f = 0; f < clip->frames; f++) {
        struct quat there = turned_in_room(clip, hips, f), below = turned_in_room(to, hips, f);
        const struct quat apart = near_to(both(below, back(there)), NO_TURN);      /* how much further her hips are turned than in the clip */
        for (int j = 0; j < JOINTS; j++) {
            const int bone = s->is[BACK[j]];
            there = both(there, danced_at(clip, f)[bone].turn);
            const struct quat now = both(turn_by_share(NO_TURN, apart, (double)(JOINTS - 1 - j) / JOINTS), there);
            danced_at(to, f)[bone].turn = unit_quat(both(back(below), now));
            below = now;
        }
    }
}
