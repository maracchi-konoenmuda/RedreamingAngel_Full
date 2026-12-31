/* made_up_skeleton.h: a made-up skeleton and how it goes in some frames, for tests of what works on all bones of all frames at once.
 * In:     nothing
 * Out:    a skeleton whose body hangs on some of its bones, with others beside them as fingers are; and turns and places by chance, the same each time */
#pragma once
#include "../../src/shared/bone_name.c"
#include "../../src/shared/reason.c"
#include "../../src/shared/skeleton.c"
#include "../../src/shared/bend.c"
#include "../../src/shared/danced.c"
#include "../../src/shared/memory.c"

enum { BONES = 60, FRAMES = 200, STILL = 17, SMALL = 1 };           /* STILL: a bone that the dance neither turns nor moves; each one of which SMALL is left over by 3 carries nothing of the body */
static double by_chance(void) { static unsigned long long is = 20261231; is = is * 6364136223846793005ull + 1442695040888963407ull; return (double)(is >> 40) / (1 << 23) - 1; }    /* from -1 to 1 */
static struct vec any_vec(double far_off) { const struct vec v = { by_chance() * far_off, by_chance() * far_off, by_chance() * far_off }; return v; }
static struct quat any_quat(void) { return unit_quat((struct quat){ by_chance(), by_chance(), by_chance(), by_chance() }); }

static struct skeleton made_up_skeleton(void)
{
    struct skeleton s = { .count = BONES, .parent = room_for(BONES, sizeof(int)), .place = room_for(BONES, sizeof(struct vec)), .turn = room_for(BONES, sizeof(struct quat)) };
    s.needed = room_for(BONES, sizeof(int));
    s.nth = room_for(BONES, sizeof(int));
    s.on = room_for(BONES, sizeof(int));
    for (int i = 0; i < BONES; i++) {
        const bool is_small = i % 3 == SMALL && i != SMALL;
        s.parent[i] = i ? i - 1 : -1;
        if (i > 1 && (i - 1) % 3 == SMALL && i - 1 != SMALL) s.parent[i] = i - 2;    /* the body goes round a small bone */
        s.place[i] = any_vec(0.2);
        s.turn[i] = any_quat();
        s.nth[i] = is_small ? -1 : s.needed_count;
        if (is_small) continue;
        s.on[s.needed_count] = s.parent[i] < 0 ? -1 : s.nth[s.parent[i]];
        s.needed[s.needed_count++] = i;
    }
    return s;
}
static void made_up_dance(struct danced *d, const struct skeleton *s)
{
    danced_begin(d, s, FRAMES);
    for (int i = 0; i < BONES; i++) d->placed[i] = i % 5 == 0 && i != STILL, d->turned[i] = i != STILL;
    for (int f = 0; f < FRAMES; f++) for (int i = 0; i < BONES; i++) {
        if (d->placed[i]) danced_at(d, f)[i].place = any_vec(0.3);
        if (d->turned[i]) danced_at(d, f)[i].turn = any_quat();
    }
}
static bool same_pose(const struct posed *a, const struct posed *b)    /* to the last bit, but for where bones are of which nobody asks that */
{
    bool same = !memcmp(a->place, b->place, BONES * sizeof *a->place) && !memcmp(a->turn, b->turn, BONES * sizeof *a->turn);
    for (int k = 0; k < a->s->needed_count; k++) { const int i = a->s->needed[k]; same &= !memcmp(&a->at[i], &b->at[i], sizeof *a->at) && !memcmp(&a->round[i], &b->round[i], sizeof *a->round); }
    return same;
}
