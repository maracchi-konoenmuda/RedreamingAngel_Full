/* rounding.c: the small bones that round an elbow and a shoulder: how they go on when the arm is bent otherwise. How they go with the arm is learned from the dance itself.
 * In:     the keys of an arm and of the small bones on it, over a whole dance
 * Out:    the keys of the small bones in some frames, after the arm was changed there
 * Test:   tests/3_clear/test_clear.c
 *
 * As in carrying over, src/2_carry/beside.c, a small bone's place and turn are a sum, with weights of its own, of the numbers that say how the joints are bent, and of their
 * squares. Only by how much that sum changes counts here: so a small bone that goes otherwise goes on doing so. */
#include "rounding.h"
#include "memory.h"
#include "solve.h"
#include <stdlib.h>
#include <string.h>

enum { JOINTS_BENT = 3, NUMBERS = 1 + 6 * JOINTS_BENT + 3, PLACE_AND_TURN = 6 };    /* upper arm, forearm and hand: 1, a line of three numbers each, their squares, and forearm by hand; and what comes out */
enum { EACH_FRAME = 4 };                             /* of the dance each so-manieth is learned from; those between are all but the same */
static const double HELD_BACK = 0.001;               /* so much a large weight costs in each frame, as in carrying over */

struct small_bone {
    struct quat built_turn;
    float *places, *turns;                           /* keys; NULL for what does not move */
    double weights[NUMBERS][PLACE_AND_TURN];
};
struct rounding {
    int count, frames;
    struct small_bone *bones;
    struct quat built[JOINTS_BENT];
    const float *joints[JOINTS_BENT];                /* keys; NULL for one that does not move */
    double (*was)[PLACE_AND_TURN], (*were)[NUMBERS];    /* of the frames that were noted: of each small bone, and of the arm */
};

static struct quat quat_of(const float *k) { return (struct quat){ k[0], k[1], k[2], k[3] }; }
static struct quat built_turn(const struct character *c, int bone) { struct turn t = c->bones[bone].built.turn; return unit_quat((struct quat){ t.x, t.y, t.z, t.w }); }

static bool is_small(const struct worn *w, int side, int bone)
{
    static const char *const THOSE[] = { "Twist", "Elbow", "Clavicle", "Finesse" };    /* as the game calls them */
    const char *name = w->her->bones[bone].name;
    const struct arm_bones *a = &w->arms[side];
    int on = bone;
    if (strncmp(name, "Skn_", 4) || bone == a->wrist[0] || bone == a->wrist[1]) return false;    /* those two go with the wrist */
    while (on >= 0 && on != a->upper) on = w->her->bones[on].parent;
    for (int i = 0; on >= 0 && i < _countof(THOSE); i++) if (strstr(name, THOSE[i])) return true;
    return false;
}

static void bent(const struct rounding *r, int f, double *to)
{
    double lines[3 * JOINTS_BENT];
    for (int j = 0; j < JOINTS_BENT; j++) {
        struct vec line = r->joints[j] ? line_of(both(back(r->built[j]), quat_of(r->joints[j] + (size_t)f * 4))) : (struct vec){ 0 };
        memcpy(lines + 3 * j, &line, sizeof line);
    }
    *to++ = 1;
    for (int i = 0; i < 3 * JOINTS_BENT; i++) *to++ = lines[i];
    for (int i = 0; i < 3 * JOINTS_BENT; i++) *to++ = lines[i] * lines[i];
    for (int k = 0; k < 3; k++) *to++ = lines[3 + k] * lines[6 + k];
}
static void goes(const struct small_bone *b, int f, double to[PLACE_AND_TURN])
{
    struct vec place = { 0 }, line = { 0 };
    if (b->places) { const float *k = b->places + (size_t)f * 3; place = (struct vec){ k[0], k[1], k[2] }; }
    if (b->turns) line = line_of(both(back(b->built_turn), quat_of(b->turns + (size_t)f * 4)));
    memcpy(to, &place, sizeof place);
    memcpy(to + 3, &line, sizeof line);
}

static void learn(struct rounding *r, int frames)
{
    double *apart = room_for((size_t)NUMBERS * NUMBERS, sizeof *apart), (*sums)[PLACE_AND_TURN][NUMBERS] = room_for(r->count, sizeof *sums);
    int learned = 0;
    for (int f = 0; f < frames; f += EACH_FRAME, learned++) {
        double row[NUMBERS], to[PLACE_AND_TURN];
        bent(r, f, row);
        for (int i = 0; i < NUMBERS; i++) for (int k = 0; k <= i; k++) apart[(size_t)i * NUMBERS + k - i + NUMBERS - 1] += row[i] * row[k];
        for (int b = 0; b < r->count; b++) {
            goes(&r->bones[b], f, to);
            for (int g = 0; g < PLACE_AND_TURN; g++) for (int i = 0; i < NUMBERS; i++) sums[b][g][i] += row[i] * to[g];
        }
    }
    for (int i = 0; i < NUMBERS; i++) apart[(size_t)i * NUMBERS + NUMBERS - 1] += HELD_BACK * learned;
    if (solve_take_apart(apart, NUMBERS, NUMBERS - 1)) for (int b = 0; b < r->count; b++) for (int g = 0; g < PLACE_AND_TURN; g++) {
        solve_for(apart, NUMBERS, NUMBERS - 1, sums[b][g]);
        for (int i = 0; i < NUMBERS; i++) r->bones[b].weights[i][g] = sums[b][g][i];
    }
    free(apart);
    free(sums);
}

struct rounding *rounding_learn(struct worn *w, int side)
{
    struct rounding *r = room_for(1, sizeof *r);
    const struct arm_bones *a = &w->arms[side];
    const int joints[JOINTS_BENT] = { a->upper, a->fore, a->hand };
    for (int j = 0; j < JOINTS_BENT; j++) { r->built[j] = built_turn(w->her, joints[j]); r->joints[j] = tracks_keys(&w->tracks, joints[j], TRACK_TURN); }
    for (int i = 0; i < (int)w->her->bone_count; i++) {
        if (!is_small(w, side, i)) continue;
        struct small_bone b = { built_turn(w->her, i), tracks_keys(&w->tracks, i, TRACK_POSITION), tracks_keys(&w->tracks, i, TRACK_TURN) };
        if (!b.places && !b.turns) continue;
        r->bones = more_room(r->bones, r->count, sizeof *r->bones);
        r->bones[r->count++] = b;
    }
    learn(r, (int)w->tracks.dance->clip.frames);
    return r;
}

void rounding_note(struct rounding *r, int first, int count)
{
    free(r->was);
    free(r->were);
    r->was = room_for((size_t)count * r->count, sizeof *r->was);
    r->were = room_for(count, sizeof *r->were);
    for (int f = 0; f < count; f++) {
        bent(r, first + f, r->were[f]);
        for (int b = 0; b < r->count; b++) goes(&r->bones[b], first + f, r->was[(size_t)f * r->count + b]);
    }
}

void rounding_follow(struct rounding *r, int first, int count)
{
    for (int f = 0; f < count; f++) {
        double now[NUMBERS];
        bent(r, first + f, now);
        for (int b = 0; b < r->count; b++) {
            const struct small_bone *bone = &r->bones[b];
            double to[PLACE_AND_TURN];
            memcpy(to, r->was[(size_t)f * r->count + b], sizeof to);
            for (int g = 0; g < PLACE_AND_TURN; g++) for (int i = 0; i < NUMBERS; i++) to[g] += (now[i] - r->were[f][i]) * bone->weights[i][g];
            if (bone->places) for (int k = 0; k < 3; k++) bone->places[(size_t)(first + f) * 3 + k] = (float)to[k];
            if (bone->turns) {
                float *key = bone->turns + (size_t)(first + f) * 4;
                struct quat q = near_to(unit_quat(both(bone->built_turn, turn_of(vec_of(to + 3)))), quat_of(key));
                key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
            }
        }
    }
}

void rounding_free(struct rounding *r)
{
    if (!r) return;
    free(r->bones);
    free(r->was);
    free(r->were);
    free(r);
}
