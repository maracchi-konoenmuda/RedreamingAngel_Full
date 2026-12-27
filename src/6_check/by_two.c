/* by_two.c: the checks of every two of them: the room between them, and arms that go into another.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "limits.h"
#include "memory.h"
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum { AT_ONCE = 64 };    /* frames that a core takes at a time */
enum { NAME_AT_MOST = WHO_ROOM / 2 - sizeof "'s right arm and " };    /* letters of a name that is told together with another */

/* The two in the same outfit; false if one of them cannot be looked at. frames: as long as both dance. */
static bool look_at_both(const struct scene *s, int one, int other, int outfit, struct found *found, const struct measured *both[2], int *frames)
{
    both[0] = scene_look(s, one, outfit, found);
    both[1] = scene_look(s, other, outfit, found);
    if (!both[0] || !both[1]) return false;
    *frames = min(both[0]->frames, both[1]->frames);
    return true;
}

void look_for_room(const struct scene *s, struct found *found)
{
    const struct measured *both[2];
    int frames;
    for (int i = 0; i < s->text->dancer_count; i++) for (int k = i + 1; k < s->text->dancer_count; k++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        if (!look_at_both(s, i, k, outfit, found, both, &frames)) continue;
        char who[WHO_ROOM];
        sprintf_s(who, WHO_ROOM, "%.*s and %.*s", (int)NAME_AT_MOST, s->text->dancers[i].name, (int)NAME_AT_MOST, s->text->dancers[k].name);
        float *apart = room_for(frames, sizeof *apart);
        for (int f = 0; f < frames; f++) apart[f] = hypotf(both[0]->joints[PELVIS][f].x - both[1]->joints[PELVIS][f].x, both[0]->joints[PELVIS][f].z - both[1]->joints[PELVIS][f].z);
        found_along(found, apart, frames, 1, outfit, who);
        free(apart);
    }
}

/* ---- Arms in another ---- */

/* The straight lines from joint to joint that a limb is taken for. */
struct piece { int from, to; };
static const struct piece TRUNK[] = { { PELVIS, SPINE2 }, { SPINE2, NECK }, { NECK, HEAD } }, LEG[] = { { THIGH, CALF }, { CALF, FOOT } },
                          ARM[] = { { UPPER_ARM, FOREARM }, { FOREARM, HAND }, { HAND, FINGER } };
struct limb { const char *name; const struct piece *pieces; int count, side; double thick; };
static struct limb arm_of(int side) { return (struct limb){ side == LEFT ? "left arm" : "right arm", ARM, _countof(ARM), side, ARM_THICK }; }
static struct limb lower_arm_of(int side) { return (struct limb){ side == LEFT ? "left arm" : "right arm", ARM + 1, _countof(ARM) - 1, side, ARM_THICK }; }

static double times(struct vector a, struct vector b) { return (double)a.x * b.x + (double)a.y * b.y + (double)a.z * b.z; }
static double within(double share) { return fmin(fmax(share, 0), 1); }

/* How near two straight pieces come to each other, from a to b and from c to d. */
static double pieces_apart(struct vector a, struct vector b, struct vector c, struct vector d)
{
    struct vector one = way_between(a, b), other = way_between(c, d), start = way_between(c, a);
    double oo = times(one, one), tt = times(other, other), ot = times(one, other), os = times(one, start), ts = times(other, start), room = oo * tt - ot * ot;
    double on_one = room > 1e-12 ? within((ot * ts - os * tt) / room) : 0;    /* if they go the same way, any place will do */
    double on_other = tt > 0 ? within((ot * on_one + ts) / tt) : 0;
    on_one = oo > 0 ? within((ot * on_other - os) / oo) : 0;
    double x = start.x + one.x * on_one - other.x * on_other, y = start.y + one.y * on_one - other.y * on_other, z = start.z + one.z * on_one - other.z * on_other;
    return sqrt(x * x + y * y + z * z);
}

/* Of a joint of her trunk there is only one; of the others one on each side. */
static struct vector end_of(const struct measured *m, int joint, int side, int f) { return m->joints[joint < THIGH ? joint : joint_of(joint, side)][f]; }

static double limbs_apart(const struct measured *mine, struct limb limb, const struct measured *theirs, struct limb other, int f)
{
    double nearest = DBL_MAX;
    for (int i = 0; i < limb.count; i++) for (int k = 0; k < other.count; k++)
        nearest = fmin(nearest, pieces_apart(end_of(mine, limb.pieces[i].from, limb.side, f), end_of(mine, limb.pieces[i].to, limb.side, f),
                                             end_of(theirs, other.pieces[k].from, other.side, f), end_of(theirs, other.pieces[k].to, other.side, f)));
    return nearest;
}

/* one, other: which dancers they are; both: what was measured of them. held: NULL, or in which frames these two limbs may touch. */
static void look_at_limbs(const struct scene *s, const int who[2], const struct measured *const both[2], struct limb limb, struct limb other, const bool *held, int frames, int outfit,
                          struct found *found)
{
    char names[WHO_ROOM];
    float *deep = room_for(frames, sizeof *deep);
    int f;    /* OpenMP gives each core one of its own */
#pragma omp parallel for schedule(dynamic, AT_ONCE)
    for (f = 0; f < frames; f++) if (!held || !held[f]) deep[f] = (float)fmax(other.thick - limbs_apart(both[0], limb, both[1], other, f), 0);
    sprintf_s(names, WHO_ROOM, "%.*s's %s and %.*s's %s", (int)NAME_AT_MOST, s->text->dancers[who[0]].name, limb.name, (int)NAME_AT_MOST, s->text->dancers[who[1]].name, other.name);
    found_along(found, deep, frames, SHORTEST_IN, outfit, names);
    free(deep);
}

/* The arms of one in trunk and legs of the other. */
static void look_at_arms_in_body(const struct scene *s, const int who[2], const struct measured *const both[2], int frames, int outfit, struct found *found)
{
    for (int side = 0; side < SIDES; side++) {
        look_at_limbs(s, who, both, lower_arm_of(side), (struct limb){ "trunk", TRUNK, _countof(TRUNK), LEFT, TRUNK_THICK }, NULL, frames, outfit, found);
        for (int leg = 0; leg < SIDES; leg++)
            look_at_limbs(s, who, both, lower_arm_of(side), (struct limb){ leg == LEFT ? "left leg" : "right leg", LEG, _countof(LEG), leg, LEG_THICK }, NULL, frames, outfit, found);
    }
}

/* Each arm of one with each of the other; but where all hold hands, theirs touch because they are to. */
static void look_at_arms_in_arms(const struct scene *s, const int who[2], const struct measured *const both[2], int frames, int outfit, struct found *found)
{
    bool *held = room_for(frames, sizeof *held);
    char names[WHO_ROOM];
    sprintf_s(names, WHO_ROOM, "the arms of %.*s and %.*s", (int)NAME_AT_MOST, s->text->dancers[who[0]].name, (int)NAME_AT_MOST, s->text->dancers[who[1]].name);
    for (int i = 0; i < s->text->hold_count; i++) {
        struct frames f = scene_frames(s, s->text->holds[i]);
        for (int k = max(f.first, 0); k <= min(f.last, frames - 1); k++) held[k] = true;
        found_not(found, f.first, f.last, outfit, names, "as they hold hands");
    }
    for (int one = 0; one < SIDES; one++) for (int other = 0; other < SIDES; other++) look_at_limbs(s, who, both, arm_of(one), arm_of(other), held, frames, outfit, found);
    free(held);
}

void look_for_arms_in_another(const struct scene *s, struct found *found)
{
    const struct measured *both[2];
    int frames;
    for (int i = 0; i < s->text->dancer_count; i++) for (int k = i + 1; k < s->text->dancer_count; k++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        if (!look_at_both(s, i, k, outfit, found, both, &frames)) continue;
        const struct measured *turned_round[2] = { both[1], both[0] };
        look_at_arms_in_body(s, (int[]){ i, k }, both, frames, outfit, found);
        look_at_arms_in_body(s, (int[]){ k, i }, turned_round, frames, outfit, found);
        look_at_arms_in_arms(s, (int[]){ i, k }, both, frames, outfit, found);
    }
}
