/* beside.c: the small bones that round a figure's joints: where they go as the joints bend, learned from the clips of that figure.
 * In:     the figure on whose skeleton the movement is stored; a movement
 * Out:    how these bones go in it
 * Test:   tests/2_carry/test_carry.c
 */
#include "beside.h"
#include "memory.h"
#include "small_bone.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The joints of a side; and forearm by hand, thigh by calf. */
static const enum part_of_body JOINTS_BENT[] = { CLAVICLE, UPPER_ARM, FOREARM, HAND, THIGH, CALF, FOOT };
static const struct joint_pair TOGETHER[] = { { 2, 3 }, { 4, 5 } };
enum { BENT = _countof(JOINTS_BENT), NUMBERS = JOINT_NUMBERS(BENT, _countof(TOGETHER)) };
struct small_bone { int bone, side; double weights[NUMBERS][PLACE_AND_TURN], least[PLACE_AND_TURN], most[PLACE_AND_TURN]; };    /* it goes no further than in the clips */
struct beside { int count; struct small_bone *bones; };

static bool is_small(const char *name, int side)
{
    static const char *const THOSE[] = { "Fix", "Adv", "Twist", "Shake", "Elbow", "Clavicle", "RouTui", "Pelvis", "Finesse" };    /* as the game calls them */
    char begins[8];
    sprintf_s(begins, sizeof begins, "Skn_%c_", side == LEFT ? 'L' : 'R');
    if (strncmp(name, begins, strlen(begins))) return false;
    for (int i = 0; i < _countof(THOSE); i++) if (strstr(name, THOSE[i])) return true;
    return false;
}

static void bent(const struct skeleton *s, const struct moves *m, int side, int f, double *to)
{
    struct vec lines[BENT];
    for (int j = 0; j < BENT; j++) {
        int bone = s->is[on_side(JOINTS_BENT[j], side)];
        lines[j] = line_of(both(back(s->turn[bone]), turn_in(s, m, bone, f)));
    }
    joint_numbers(lines, BENT, TOGETHER, _countof(TOGETHER), to);
}

static void learn_bone(const struct stored *stored, const double (*rows)[NUMBERS], const struct learning *learned, struct small_bone *b)
{
    const struct skeleton *s = &stored->skeleton;
    double sums[PLACE_AND_TURN][NUMBERS] = { 0 };
    for (int g = 0; g < PLACE_AND_TURN; g++) { b->least[g] = INFINITY; b->most[g] = -INFINITY; }
    for (int c = 0; c < stored->clip_count; c++) for (int f = 0; f < stored->clips[c].frames; f++, rows++) {
        double goes[PLACE_AND_TURN];
        small_bone_is(place_of(s, &stored->clips[c], b->bone, f), s->turn[b->bone], turn_in(s, &stored->clips[c], b->bone, f), goes);
        for (int g = 0; g < PLACE_AND_TURN; g++) {
            b->least[g] = fmin(b->least[g], goes[g]);
            b->most[g] = fmax(b->most[g], goes[g]);
            for (int i = 0; i < NUMBERS; i++) sums[g][i] += (*rows)[i] * goes[g];
        }
    }
    for (int g = 0; g < PLACE_AND_TURN; g++) {
        learn_weights(learned, sums[g]);
        for (int i = 0; i < NUMBERS; i++) b->weights[i][g] = sums[g][i];
    }
}

struct beside *beside_learn(const struct stored *stored)
{
    const struct skeleton *s = &stored->skeleton;
    struct beside *all = room_for(1, sizeof *all);
    int frames = 0;
    for (int c = 0; c < stored->clip_count; c++) frames += stored->clips[c].frames;
    double (*rows)[NUMBERS] = room_for(frames, sizeof *rows);
    for (int side = 0; side < SIDES; side++) {
        int row = 0;
        for (int c = 0; c < stored->clip_count; c++) for (int f = 0; f < stored->clips[c].frames; f++) bent(s, &stored->clips[c], side, f, rows[row++]);
        struct learning learned;
        learn_begin(&learned, NUMBERS);
        for (row = 0; row < frames; row++) learn_frame(&learned, rows[row]);
        if (!learn_ready(&learned)) stop_for_memory();    /* what each weight costs makes sure that there are some */
        for (int i = 0; i < s->count; i++) {
            if (!is_small(s->names[i], side)) continue;
            all->bones = more_room(all->bones, all->count, sizeof *all->bones);
            all->bones[all->count] = (struct small_bone){ .bone = i, .side = side };
            learn_bone(stored, rows, &learned, &all->bones[all->count++]);
        }
        learn_end(&learned);
    }
    free(rows);
    return all;
}

bool beside_has(const struct beside *b, int bone)
{
    for (int i = 0; i < b->count; i++) if (b->bones[i].bone == bone) return true;
    return false;
}

void beside_follow(const struct beside *all, const struct skeleton *s, struct moves *m)
{
    double numbers[SIDES][NUMBERS];
    for (int i = 0; i < all->count; i++) { moves_place(m, s, all->bones[i].bone); moves_turn(m, s, all->bones[i].bone); }
    for (int f = 0; f < m->frames; f++) {
        for (int side = 0; side < SIDES; side++) bent(s, m, side, f, numbers[side]);
        for (int i = 0; i < all->count; i++) {
            const struct small_bone *b = &all->bones[i];
            double goes[PLACE_AND_TURN] = { 0 };
            for (int k = 0; k < NUMBERS; k++) for (int g = 0; g < PLACE_AND_TURN; g++) goes[g] += numbers[b->side][k] * b->weights[k][g];
            for (int g = 0; g < PLACE_AND_TURN; g++) goes[g] = limit(goes[g], b->least[g], b->most[g]);
            m->places[b->bone][f] = vec_of(goes);
            m->turns[b->bone][f] = unit_quat(both(s->turn[b->bone], turn_of(vec_of(goes + 3))));
        }
    }
}

void beside_free(struct beside *b)
{
    if (b) free(b->bones);
    free(b);
}
