/* small_bones.c: the small bones that round her joints: how they go on when a limb is bent otherwise. How they go with it is learned from her own dance.
 * In:     a dancer, and her dance before any change
 * Out:    where the small bones are, in a frame in which a limb was bent otherwise
 * Test:   tests/2_change/test_change.c */
#include "small_bones.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

static const double FOLLOWS = 0.8;                   /* so much of how a bone goes the limb has to explain, or it goes by something else */
static const double HARDLY = 1e-9;                   /* m2 or radians2, the mean of its squares; what goes less stands still */

struct small_bone { int bone; double weights[LIMB_NUMBERS][PLACE_AND_TURN]; };
struct of_limb { int joints[LIMB_JOINTS], count; struct small_bone *bones; };
struct small_bones { const struct skeleton *s; struct of_limb limbs[LIMB_KINDS][SIDES]; };

static void bent(const struct skeleton *s, const struct of_limb *l, const struct quat joints[LIMB_JOINTS], double *to)
{
    struct vec lines[LIMB_JOINTS];
    for (int j = 0; j < LIMB_JOINTS; j++) lines[j] = line_of(both(back(s->turn[l->joints[j]]), joints[j]));
    joint_numbers(lines, LIMB_JOINTS, &LIMB_PAIR, 1, to);
}
static void goes(const struct skeleton *s, int bone, struct vec place, struct quat turn, double to[PLACE_AND_TURN])
{
    small_bone_is(minus(place, s->place[bone]), s->turn[bone], turn, to);
}

/* On the limb itself, or on her pelvis at that side; none on which the body hangs. */
static bool may_follow(const struct body *b, enum limb_kind limb, int side, int bone, const struct danced *d)
{
    static const char *const MARKS[SIDES] = { "_L_", "_R_" };
    if (b->s.nth[bone] >= 0 || (!d->placed[bone] && !d->turned[bone])) return false;
    if (b->part[bone] == (limb == ARMS ? CHANGES_LEFT_ARM : CHANGES_LEFT_LEG) + side || b->part[bone] == (limb == ARMS ? CHANGES_LEFT_HAND : CHANGES_LEFT_FOOT) + side) return true;
    return limb == LEGS && b->s.parent[bone] == b->s.is[PELVIS] && strstr(b->s.names[bone], MARKS[side]);
}

static void learn(const struct body *b, struct of_limb *l, const struct danced *d)
{
    const struct skeleton *s = &b->s;
    double (*sums)[PLACE_AND_TURN][LIMB_NUMBERS] = room_for(l->count, sizeof *sums), *rows = room_for((size_t)d->frames * LIMB_NUMBERS, sizeof *rows);
    struct quat turns[LIMB_JOINTS];
    struct learning learned;
    learn_begin(&learned, LIMB_NUMBERS);
    for (int f = 0; f < d->frames; f++) {
        const struct on_parent *hung = danced_at(d, f);
        double *row = rows + (size_t)f * LIMB_NUMBERS, to[PLACE_AND_TURN];
        for (int j = 0; j < LIMB_JOINTS; j++) turns[j] = hung[l->joints[j]].turn;
        bent(s, l, turns, row);
        learn_frame(&learned, row);
        for (int k = 0; k < l->count; k++) {
            goes(s, l->bones[k].bone, hung[l->bones[k].bone].place, hung[l->bones[k].bone].turn, to);
            for (int g = 0; g < PLACE_AND_TURN; g++) for (int i = 0; i < LIMB_NUMBERS; i++) sums[k][g][i] += row[i] * to[g];
        }
    }
    bool solved = learn_ready(&learned);
    int kept = 0;
    for (int k = 0; solved && k < l->count; k++) {
        struct small_bone *bone = &l->bones[k];
        double mean[PLACE_AND_TURN] = { 0 }, all = 0, left = 0;
        for (int g = 0; g < PLACE_AND_TURN; g++) {
            mean[g] = sums[k][g][0] / d->frames;
            learn_weights(&learned, sums[k][g]);
            for (int i = 0; i < LIMB_NUMBERS; i++) bone->weights[i][g] = sums[k][g][i];
        }
        for (int f = 0; f < d->frames; f++) {
            const struct on_parent *hung = &danced_at(d, f)[bone->bone];
            double to[PLACE_AND_TURN];
            goes(s, bone->bone, hung->place, hung->turn, to);
            for (int g = 0; g < PLACE_AND_TURN; g++) {
                double by = to[g];
                for (int i = 0; i < LIMB_NUMBERS; i++) by -= rows[(size_t)f * LIMB_NUMBERS + i] * bone->weights[i][g];
                left += by * by;
                all += (to[g] - mean[g]) * (to[g] - mean[g]);
            }
        }
        if (all > HARDLY * d->frames && left < (1 - FOLLOWS) * all) l->bones[kept++] = *bone;
    }
    l->count = kept;
    learn_end(&learned);
    free(sums);
    free(rows);
}

struct small_bones *small_learn(const struct body *b)
{
    static const int FIRST_JOINT[LIMB_KINDS] = { UPPER_ARM, THIGH };
    struct small_bones *all = room_for(1, sizeof *all);
    struct danced d;
    all->s = &b->s;
    body_take_each(b, 0, LEARNED_EACH, ((int)b->clip->frames + LEARNED_EACH - 1) / LEARNED_EACH, &d);
    for (int limb = 0; limb < LIMB_KINDS; limb++) for (int side = 0; side < SIDES; side++) {
        struct of_limb *l = &all->limbs[limb][side];
        for (int j = 0; j < LIMB_JOINTS; j++) l->joints[j] = b->s.is[on_side(FIRST_JOINT[limb] + j, side)];
        for (int i = 0; i < b->s.count; i++) {
            if (!may_follow(b, limb, side, i, &d)) continue;
            l->bones = more_room(l->bones, l->count, sizeof *l->bones);
            l->bones[l->count++].bone = i;
        }
        learn(b, l, &d);
    }
    danced_free(&d);
    return all;
}

int small_joint(const struct small_bones *all, enum limb_kind limb, int side, int nth) { return all->limbs[limb][side].joints[nth]; }
void small_joints(const struct small_bones *all, enum limb_kind limb, int side, const struct posed *p, struct quat joints[LIMB_JOINTS])
{
    for (int j = 0; j < LIMB_JOINTS; j++) joints[j] = p->turn[small_joint(all, limb, side, j)];
}
void small_follow(const struct small_bones *all, enum limb_kind limb, int side, const struct quat from[LIMB_JOINTS], struct posed *to)
{
    const struct of_limb *l = &all->limbs[limb][side];
    const struct skeleton *s = all->s;
    double was[LIMB_NUMBERS], is[LIMB_NUMBERS], now[PLACE_AND_TURN];
    struct quat joints[LIMB_JOINTS];
    small_joints(all, limb, side, to, joints);
    bent(s, l, from, was);
    bent(s, l, joints, is);
    for (int k = 0; k < l->count; k++) {
        const struct small_bone *b = &l->bones[k];
        goes(s, b->bone, to->place[b->bone], to->turn[b->bone], now);
        for (int g = 0; g < PLACE_AND_TURN; g++) for (int i = 0; i < LIMB_NUMBERS; i++) now[g] += (is[i] - was[i]) * b->weights[i][g];
        to->place[b->bone] = plus(s->place[b->bone], vec_of(now));
        to->turn[b->bone] = near_to(unit_quat(both(s->turn[b->bone], turn_of(vec_of(now + 3)))), to->turn[b->bone]);
    }
}

bool small_is_on(const struct small_bones *s, enum limb_kind limb, int side, int nth, int *bone)
{
    const struct of_limb *l = &s->limbs[limb][side];
    if (nth < l->count) *bone = l->bones[nth].bone;
    return nth < l->count;
}
