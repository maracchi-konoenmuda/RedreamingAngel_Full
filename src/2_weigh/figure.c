/* figure.c: how a dancer is built, as whoever gives her weight has to know it: which part of her weighs how much, what is under her shoes, how thick she is, and which parts of her
 *           may not go through each other.
 * In:     her character
 * Out:    her figure (src/shared/weighed.h); what she does with it is learned by learned.c
 * Test:   tests/2_weigh/test_weigh.c */
#include "figure.h"
#include "even.h"
#include "learned.h"
#include "body_limits.h"
#include "memory.h"
#include "skin.h"
#include <stdlib.h>
#include <string.h>

const int WEIGHED_PART[WEIGHED_BONES] = {
    HIPS, SPINE, SPINE1, SPINE2, NECK, HEAD, CLAVICLE, UPPER_ARM, FOREARM, HAND, THIGH, CALF, FOOT, TOE,
#define R(part) ((part) + OF_ONE_SIDE - THIGH)
    R(CLAVICLE), R(UPPER_ARM), R(FOREARM), R(HAND), R(THIGH), R(CALF), R(FOOT), R(TOE),
#undef R
};

static int bone_of(const struct body *b, int weighed) { return b->s.is[WEIGHED_PART[weighed]]; }

static void find_parents(const struct body *b, struct w_figure *f)
{
    for (int k = 0; k < WEIGHED_BONES; k++) {
        f->parent[k] = -1;
        for (int i = b->s.parent[bone_of(b, k)]; k && i >= 0 && f->parent[k] < 0; i = b->s.parent[i]) for (int n = 0; n < k; n++) if (bone_of(b, n) == i) f->parent[k] = n;
        if (k && f->parent[k] < 0) f->parent[k] = W_HIPS;
    }
}

/* A place of her as she was built, as a bone sees it. */
static struct w_place on_bone(const struct body *b, int bone, struct vec at)
{
    int is = bone_of(b, bone);
    return (struct w_place){ bone, turn_vec(back(b->s.round[is]), minus(at, b->s.at[is])) };
}
static struct vec built_at(const struct body *b, int part, int side) { return b->s.at[b->s.is[part < THIGH ? part : on_side(part, side)]]; }

/* ---- Weight ---- */

/* So much of a woman's weight is in each part, and there along it lies its middle: P. de Leva, "Adjustments to Zatsiorsky-Seluyanov's segment inertia parameters", J. Biomechanics 29 (1996), table 4.
 * The trunk is there one piece with three parts, which the four bones of ours carry. */
static const struct { int bone, until; double weight, along; } PARTS[] = {
    { W_HIPS, SPINE, 0.1247, 0.1 }, { W_SPINE1, SPINE2, 0.1465, 0.5 }, { W_SPINE2, NECK, 0.1545, 0.5 }, { W_UPPER_ARM, FOREARM, 0.0255, 0.5754 }, { W_FOREARM, HAND, 0.0138, 0.4559 }, { W_HAND, FINGER, 0.0056, 0.7474 },
    { W_THIGH, CALF, 0.1478, 0.3612 }, { W_CALF, FOOT, 0.0481, 0.4416 }, { W_FOOT, TOE, 0.0129, 0.4014 },
};
static const double HEAD_WEIGHS = 0.0668, HEAD_MIDDLE = 0.09;   /* and m over where her head begins */

static void find_weights(const struct body *b, struct w_figure *f)
{
    double all = 0;
    for (int k = 0; k < _countof(PARTS); k++) for (int side = 0; side < (PARTS[k].bone < W_CLAVICLE ? 1 : SIDES); side++) {
        int bone = W_ON_SIDE(PARTS[k].bone, side);
        f->weight[bone] = PARTS[k].weight;
        f->middle[bone] = on_bone(b, bone, mix_vecs(b->s.at[bone_of(b, bone)], built_at(b, PARTS[k].until, side), PARTS[k].along)).at;
    }
    f->weight[W_HEAD] = HEAD_WEIGHS;
    f->middle[W_HEAD] = on_bone(b, W_HEAD, plus(built_at(b, HEAD, 0), (struct vec){ 0, HEAD_MIDDLE, 0 })).at;
    for (int k = 0; k < WEIGHED_BONES; k++) all += f->weight[k];
    for (int k = 0; k < WEIGHED_BONES; k++) f->weight[k] /= all;
    for (int k = WEIGHED_BONES - 1; k >= 0; k--) { f->below[k] += f->weight[k]; if (k) f->below[f->parent[k]] += f->below[k]; }
}

/* ---- Shoes ---- */

/* Under each half of a shoe, before the ball and behind it, the four corners of what touches the floor. A figure without shoes stands on ankles and balls. */
static void find_soles(const struct body *b, struct w_figure *f)
{
    static const double FLAT = 0.012;                        /* m; what is no higher over the lowest of its half touches the floor */
    struct skin shoes;
    skin_choose_soles(b->her, &shoes);
    struct vector *at = room_for(shoes.count, sizeof *at);
    skin_as_built(b->her, &shoes, at);
    for (int side = 0; side < SIDES; side++) for (int half = 0; half < 2; half++) {
        const int bone = W_ON_SIDE(half ? W_TOE : W_FOOT, side);
        const struct vec ball = built_at(b, TOE, side);
        struct w_place *to = &f->soles[(side * 2 + half) * W_SOLES / 4];
        double low = INFINITY, best[4] = { -INFINITY, -INFINITY, -INFINITY, -INFINITY };
        for (int i = 0; i < shoes.count; i++) if (point_is_of(&shoes.points[i], side) && (at[i].z > ball.z) == half) low = fmin(low, at[i].y);
        for (int k = 0; k < 4; k++) to[k] = on_bone(b, bone, (struct vec){ b->s.at[bone_of(b, bone)].x, half ? ball.y : fmin(ball.y, built_at(b, FOOT, side).y), b->s.at[bone_of(b, bone)].z });
        for (int i = 0; i < shoes.count; i++) {
            if (!point_is_of(&shoes.points[i], side) || (at[i].z > ball.z) != half || at[i].y > low + FLAT) continue;
            const struct vec p = exactly(at[i]);
            for (int k = 0; k < 4; k++) {                    /* the furthest towards each corner */
                double far = (k & 1 ? p.x : -p.x) + (k & 2 ? p.z : -p.z);
                if (far > best[k]) { best[k] = far; to[k] = on_bone(b, bone, p); }
            }
        }
    }
    free(at);
    skin_free(&shoes);
}

static bool is_of_toes(const char *bone) { return strstr(bone, "Toe") != NULL; }

/* However she tilts a foot, one of these places on her shoes is the lowest, or nearly: the tip if the heel is up, the end of the heel if the toes are up, the ball if she stands on it, a side if it rolls. */
static void find_edges(const struct body *b, const struct body *other, struct w_figure *f)
{
    static const double TILTS[] = { -30, 0, 20, 45, 70 }, ROLLS[] = { -30, 0, 30 };    /* degrees; away from the ball, and to the side */
    enum { OF_A_HALF = W_EDGES / 4 };
    double best[W_EDGES];
    for (int k = 0; k < W_EDGES; k++) {                      /* as they are if she has no shoes */
        const struct w_place *sole = &f->soles[k * W_SOLES / W_EDGES];
        const struct vec at = plus(b->s.at[bone_of(b, sole->bone)], turn_vec(b->s.round[bone_of(b, sole->bone)], sole->at));
        const int side = 2 * k / W_EDGES;
        best[k] = -INFINITY;
        f->edges[k] = (struct w_edge){ on_bone(b, W_ON_SIDE(W_FOOT, side), at).at, on_bone(b, W_ON_SIDE(W_TOE, side), at).at, sole->bone == W_ON_SIDE(W_TOE, side) };
    }
    for (int outfit = 0; outfit < 2; outfit++) {
        const struct body *is = outfit ? other : b;
        if (!is) continue;
        struct skin shoes;
        skin_choose_soles(is->her, &shoes);
        struct vector *at = room_for(shoes.count, sizeof *at);
        skin_as_built(is->her, &shoes, at);
        for (int i = 0; i < shoes.count; i++) {
            const struct vec p = exactly(at[i]);
            const int side = point_is_of(&shoes.points[i], LEFT) ? LEFT : RIGHT, half = p.z > built_at(is, TOE, side).z;
            for (int k = 0; k < OF_A_HALF; k++) {
                const double tilt = TILTS[k / _countof(ROLLS)] / DEGREES, roll = ROLLS[k % _countof(ROLLS)] / DEGREES;
                const double far = cos(roll) * (sin(tilt) * (half ? p.z : -p.z) - cos(tilt) * p.y) + sin(roll) * p.x;
                const int to = (side * 2 + half) * OF_A_HALF + k;
                if (far <= best[to]) continue;
                best[to] = far;
                f->edges[to] = (struct w_edge){ on_bone(is, W_ON_SIDE(W_FOOT, side), p).at, on_bone(is, W_ON_SIDE(W_TOE, side), p).at, point_carried(is->her, &shoes, i, is_of_toes) };
            }
        }
        free(at);
        skin_free(&shoes);
    }
}

/* ---- How thick she is ---- */

enum { R_HIPS, R_BELLY, R_CHEST, R_HEAD, R_UPPER_ARM, R_FOREARM, R_PALM, R_THIGH, R_CALF, R_SHOE, R_TOES, R_OF_A_SIDE = R_TOES + 1 - R_UPPER_ARM, ROUNDS = R_UPPER_ARM + 2 * R_OF_A_SIDE };
static int round_on(int is, int side) { return is + side * R_OF_A_SIDE; }

struct vec figure_palm(const struct w_figure *f, int side) { return f->rounds[round_on(R_PALM, side)].to; }

static double from_line(struct vec p, struct vec a, struct vec b)
{
    struct vec ab = minus(b, a);
    double share = limit(inner(minus(p, a), ab) / fmax(inner(ab, ab), 1e-12), 0, 1);
    return long_is(minus(p, plus_times(a, ab, share)));
}

static bool is_flesh(const char *bone)                       /* the body itself, and the small bones that round it; no skirt, hair, sleeve or ribbon */
{
    static const char *const THOSE[] = { "Twist", "Elbow", "Knee", "UpArm", "ForeArm", "Forearm", "Shoe", "Heel", "Chest", "Hip", "Thigh", "Calf" };
    for (int i = 0; i < _countof(THOSE); i++) if (strstr(bone, THOSE[i])) return true;
    return name_on_body(bone) != NULL;
}

/* As thick as her skin around that piece is far from its line. */
static double thick_of(const struct vector *at, const struct skin *skin, struct vec a, struct vec b, double usual, bool is_limb)
{
    static const double AROUND = 2.2;                        /* of what is usual; further away it is something else */
    const double MOST = is_limb ? 0.6 : 0.3;                 /* so much of the skin is no further out: a trunk is less deep than wide, and wears more */
    double *far = room_for(skin->count, sizeof *far), is = usual;
    int count = 0;
    for (int i = 0; i < skin->count; i++) { double d = from_line(exactly(at[i]), a, b); if (d < AROUND * usual) far[count++] = d; }
    if (count > 20) is = limit(share_of(far, count, MOST), usual * 0.6, usual * 1.5);
    free(far);
    return is;
}

static void find_rounds(const struct body *b, struct w_figure *f)
{
    const double leg = b->s.leg;
    struct skin skin;
    skin_choose(b->her, is_flesh, 0.004, 1, &skin);
    struct vector *at = room_for(skin.count, sizeof *at);
    skin_as_built(b->her, &skin, at);
    struct { int is, bone; struct vec a, b; double usual; } all[ROUNDS];
    int count = 0;
    struct vec left = built_at(b, THIGH, LEFT), right = built_at(b, THIGH, RIGHT), chest = mix_vecs(built_at(b, SPINE2, 0), built_at(b, NECK, 0), 0.45), arm[2] = { built_at(b, UPPER_ARM, LEFT), built_at(b, UPPER_ARM, RIGHT) };
    const struct vec across_chest = times(minus(arm[1], arm[0]), 0.22), head = plus(built_at(b, HEAD, 0), (struct vec){ 0, 0.1 * leg / 0.73, 0.01 });
    all[count].is = R_HIPS; all[count].bone = W_HIPS; all[count].a = left; all[count].b = right; all[count++].usual = 0.13 * leg;
    all[count].is = R_BELLY; all[count].bone = W_SPINE1; all[count].a = built_at(b, SPINE, 0); all[count].b = built_at(b, SPINE2, 0); all[count++].usual = 0.12 * leg;
    all[count].is = R_CHEST; all[count].bone = W_SPINE2; all[count].a = minus(chest, across_chest); all[count].b = plus(chest, across_chest); all[count++].usual = 0.13 * leg;
    all[count].is = R_HEAD; all[count].bone = W_HEAD; all[count].a = head; all[count].b = head; all[count++].usual = 0.13 * leg;
    for (int side = 0; side < SIDES; side++) {
        const struct vec toe = built_at(b, TOE, side), ankle = built_at(b, FOOT, side);
        const struct { int is, bone; struct vec a, b; double usual; } of_side[] = {
            { R_UPPER_ARM, W_UPPER_ARM, built_at(b, UPPER_ARM, side), built_at(b, FOREARM, side), 0.045 * leg }, { R_FOREARM, W_FOREARM, built_at(b, FOREARM, side), built_at(b, HAND, side), 0.038 * leg },
            { R_PALM, W_HAND, built_at(b, HAND, side), built_at(b, KNUCKLE, side), 0.028 * leg }, { R_THIGH, W_THIGH, built_at(b, THIGH, side), built_at(b, CALF, side), 0.09 * leg },
            { R_CALF, W_CALF, built_at(b, CALF, side), ankle, 0.06 * leg }, { R_SHOE, W_FOOT, ankle, plus(toe, (struct vec){ 0, 0.03, 0 }), 0.05 * leg },
            { R_TOES, W_TOE, plus(toe, (struct vec){ 0, 0.03, 0 }), plus(toe, (struct vec){ 0, 0.03, 0.05 }), 0.045 * leg },
        };
        for (int k = 0; k < _countof(of_side); k++) { all[count].is = round_on(of_side[k].is, side); all[count].bone = W_ON_SIDE(of_side[k].bone, side); all[count].a = of_side[k].a; all[count].b = of_side[k].b; all[count++].usual = of_side[k].usual; }
    }
    for (int k = 0; k < count; k++) f->rounds[all[k].is] = (struct w_round){ all[k].bone, on_bone(b, all[k].bone, all[k].a).at, on_bone(b, all[k].bone, all[k].b).at, thick_of(at, &skin, all[k].a, all[k].b, all[k].usual, all[k].bone >= W_CLAVICLE) };
    f->round_count = ROUNDS;
    free(at);
    skin_free(&skin);
}

static void add_pair(struct w_figure *f, int one, int other, double may) { if (f->pair_count < W_PAIRS) f->pairs[f->pair_count++] = (struct w_pair){ one, other, may }; }
static void find_pairs(struct w_figure *f)                   /* what can come into each other; how deep it may is learned */
{
    static const int BODY[] = { R_HIPS, R_BELLY, R_CHEST, R_HEAD }, LEG[] = { R_CALF, R_SHOE, R_TOES }, ARM[] = { R_UPPER_ARM, R_FOREARM, R_PALM };
    for (int side = 0; side < SIDES; side++) for (int k = R_FOREARM; k <= R_PALM; k++) {
        for (int n = 0; n < _countof(BODY); n++) add_pair(f, round_on(k, side), BODY[n], ARM_MAY_BE_IN_BODY);
        for (int other = 0; other < SIDES; other++) add_pair(f, round_on(k, side), round_on(R_THIGH, other), ARM_MAY_BE_IN_BODY);
    }
    for (int k = 0; k < _countof(ARM); k++) for (int n = 0; n < _countof(ARM); n++) if (k || n) add_pair(f, round_on(ARM[k], LEFT), round_on(ARM[n], RIGHT), ARM[k] == R_PALM && ARM[n] == R_PALM ? HANDS_MAY_BE_IN : LIMB_MAY_BE_IN);
    for (int k = 0; k < _countof(LEG); k++) for (int n = 0; n < _countof(LEG); n++) add_pair(f, round_on(LEG[k], LEFT), round_on(LEG[n], RIGHT), LIMB_MAY_BE_IN);
}

/* ---- Places that are looked at, and how firmly she stays ---- */

static void find_points(const struct body *b, struct w_figure *f)
{
    const struct { int bone; double changed, fast; } MIDDLE[] = { { W_HIPS, HIPS_CHANGE, HIPS_FAST }, { W_SPINE2, HIPS_CHANGE, HIPS_FAST }, { W_HEAD, HIPS_CHANGE, HIPS_FAST } },
        LIMBS[] = { { W_FOREARM, ELBOW_CHANGES, ELBOW_FAST }, { W_HAND, HAND_CHANGES, HAND_FAST }, { W_CALF, KNEE_CHANGES, KNEE_FAST }, { W_FOOT, FOOT_CHANGES, FOOT_FAST }, { W_TOE, FOOT_CHANGES, FOOT_FAST } };
    int count = 0;
    for (int k = 0; k < _countof(MIDDLE); k++) { f->points[count] = (struct w_place){ MIDDLE[k].bone, { 0 } }; f->most_changed[count] = MIDDLE[k].changed * b->s.leg; f->most_fast[count++] = MIDDLE[k].fast * b->s.leg; }
    f->nose = on_bone(b, W_HEAD, plus(built_at(b, HEAD, 0), (struct vec){ 0, 0.08, 0.1 }));
    f->points[count] = f->nose; f->most_changed[count] = NOSE_CHANGES * b->s.leg; f->most_fast[count++] = NOSE_FAST * b->s.leg;
    for (int side = 0; side < SIDES; side++) for (int k = 0; k < _countof(LIMBS); k++) {
        f->points[count] = (struct w_place){ W_ON_SIDE(LIMBS[k].bone, side), { 0 } };
        f->most_changed[count] = LIMBS[k].changed * b->s.leg;
        f->most_fast[count++] = LIMBS[k].fast * b->s.leg;
    }
    /* The last two are the tips of her hands, which tell how the wrists turn. */
    for (int side = 0; side < SIDES; side++) { f->points[count] = on_bone(b, W_ON_SIDE(W_HAND, side), built_at(b, KNUCKLE, side)); f->most_changed[count] = TIP_CHANGES * b->s.leg; f->most_fast[count++] = TIP_FAST * b->s.leg; }
}

static void find_firmness(struct w_figure *f)
{
    f->stays[0] = 1 / HIPS_STAY_ACROSS; f->stays[1] = 1 / HIPS_STAY_UP; f->stays[2] = 1 / HIPS_STAY_AWAY;
    for (int k = 0; k < 3; k++) f->evens[k] = 1 / HIPS_EVEN;
    for (int b = 0; b < WEIGHED_BONES; b++) {
        const struct stays *s = &STAYS[b < W_CLAVICLE ? b : W_CLAVICLE + (b - W_CLAVICLE) % W_OF_A_SIDE];
        const double about[3] = { s->x, s->y, s->z };
        for (int k = 0; k < 3; k++) { f->stays[3 + 3 * b + k] = 1 / about[k]; f->evens[3 + 3 * b + k] = 1 / (about[k] * EVEN_OF_STAY); }
    }
}

void figure_seen(const struct body *b, const struct w_figure *f, const struct posed *p, struct vec mark, struct vec place[WEIGHED_BONES], struct quat turn[WEIGHED_BONES])
{
    for (int k = 0; k < WEIGHED_BONES; k++) {
        const int is = bone_of(b, k), on = k ? bone_of(b, f->parent[k]) : -1;
        const struct quat of = k ? back(p->round[on]) : NO_TURN;
        place[k] = k ? turn_vec(of, minus(p->at[is], p->at[on])) : plus(p->at[is], mark);
        turn[k] = unit_quat(both(of, p->round[is]));
    }
}

void figure_take(const struct body *b, const struct body *other, const bool *accepted, struct w_figure *f)
{
    *f = (struct w_figure){ 0 };
    find_parents(b, f);
    find_weights(b, f);
    find_soles(b, f);
    find_edges(b, other, f);
    find_rounds(b, f);
    find_pairs(f);
    find_points(b, f);
    find_firmness(f);
    learned_take(b, accepted, f);
}
