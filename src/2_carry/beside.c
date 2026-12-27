/* beside.c: the small bones that round a figure's joints: where they go as the joints bend, learned from the clips of that figure.
 * In:     the figure on whose skeleton the movement is stored; a movement
 * Out:    how these bones go in it
 * Test:   tests/2_carry/test_carry.c
 *
 * What is learned: a small bone's place and turn are a sum, with weights of its own, of the numbers that say how the joints of its side are bent, and of their squares.
 * The weights are those that meet the clips best. */
#include "beside.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The joints of a side, and what is made of how each is turned: a line of three numbers. */
static const enum part_of_body JOINTS_BENT[] = { CLAVICLE, UPPER_ARM, FOREARM, HAND, THIGH, CALF, FOOT };
enum { BENT = _countof(JOINTS_BENT), ELBOW = 2, KNEE = 5, NUMBERS = 1 + 6 * BENT + 6, PLACE_AND_TURN = 6 };    /* 1, the lines, their squares, forearm by hand, thigh by calf; and what comes out: three each */
/* For each frame: so much a large weight costs, or two joints that always bend together would get any. Both are numbers of the earlier project, without a reason: how much it holds back a weight, and of
 * how many of 1 of the frames. The larger, the less the small bones go along. */
static const double HELD_BACK = 0.02, OF_FRAMES = 0.05;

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
    double lines[3 * BENT];
    for (int j = 0; j < BENT; j++) {
        int bone = s->is[on_side(JOINTS_BENT[j], side)];
        struct vec line = line_of(both(back(s->turn[bone]), turn_in(s, m, bone, f)));
        memcpy(lines + 3 * j, &line, sizeof line);
    }
    *to++ = 1;
    for (int i = 0; i < 3 * BENT; i++) *to++ = lines[i];
    for (int i = 0; i < 3 * BENT; i++) *to++ = lines[i] * lines[i];
    for (int k = 0; k < 3; k++) *to++ = lines[3 * ELBOW + k] * lines[3 * ELBOW + 3 + k];
    for (int k = 0; k < 3; k++) *to++ = lines[3 * (KNEE - 1) + k] * lines[3 * KNEE + k];
}

/* Solves a system of equations whose matrix is that of a best fit, for one right side; the matrix is taken apart once, by take_apart. */
static void take_apart(double (*a)[NUMBERS])
{
    for (int i = 0; i < NUMBERS; i++) for (int j = 0; j <= i; j++) {
        double sum = a[i][j];
        for (int k = 0; k < j; k++) sum -= a[i][k] * a[j][k];
        a[i][j] = j < i ? sum / a[j][j] : sqrt(sum);
    }
}
static void solve_for(const double (*a)[NUMBERS], double *x)
{
    for (int i = 0; i < NUMBERS; i++) { for (int k = 0; k < i; k++) x[i] -= a[i][k] * x[k]; x[i] /= a[i][i]; }
    for (int i = NUMBERS - 1; i >= 0; i--) { for (int k = i + 1; k < NUMBERS; k++) x[i] -= a[k][i] * x[k]; x[i] /= a[i][i]; }
}

static void learn_bone(const struct stored *stored, const double (*rows)[NUMBERS], const double (*apart)[NUMBERS], struct small_bone *b)
{
    const struct skeleton *s = &stored->skeleton;
    double sums[PLACE_AND_TURN][NUMBERS] = { 0 };
    for (int g = 0; g < PLACE_AND_TURN; g++) { b->least[g] = INFINITY; b->most[g] = -INFINITY; }
    for (int c = 0; c < stored->clip_count; c++) for (int f = 0; f < stored->clips[c].frames; f++, rows++) {
        struct vec place = place_of(s, &stored->clips[c], b->bone, f), line = line_of(both(back(s->turn[b->bone]), turn_in(s, &stored->clips[c], b->bone, f)));
        const double goes[PLACE_AND_TURN] = { place.x, place.y, place.z, line.x, line.y, line.z };
        for (int g = 0; g < PLACE_AND_TURN; g++) {
            b->least[g] = fmin(b->least[g], goes[g]);
            b->most[g] = fmax(b->most[g], goes[g]);
            for (int i = 0; i < NUMBERS; i++) sums[g][i] += (*rows)[i] * goes[g];
        }
    }
    for (int g = 0; g < PLACE_AND_TURN; g++) {
        solve_for(apart, sums[g]);
        for (int i = 0; i < NUMBERS; i++) b->weights[i][g] = sums[g][i];
    }
}

struct beside *beside_learn(const struct stored *stored)
{
    const struct skeleton *s = &stored->skeleton;
    struct beside *all = room_for(1, sizeof *all);
    int frames = 0;
    for (int c = 0; c < stored->clip_count; c++) frames += stored->clips[c].frames;
    double (*rows)[NUMBERS] = room_for(frames, sizeof *rows), (*apart)[NUMBERS] = room_for(NUMBERS, sizeof *apart);
    for (int side = 0; side < SIDES; side++) {
        int row = 0;
        for (int c = 0; c < stored->clip_count; c++) for (int f = 0; f < stored->clips[c].frames; f++) bent(s, &stored->clips[c], side, f, rows[row++]);
        memset(apart, 0, NUMBERS * sizeof *apart);
        for (row = 0; row < frames; row++) for (int i = 0; i < NUMBERS; i++) for (int k = 0; k <= i; k++) apart[i][k] += rows[row][i] * rows[row][k];
        for (int i = 0; i < NUMBERS; i++) apart[i][i] += HELD_BACK * OF_FRAMES * frames;
        take_apart(apart);
        for (int i = 0; i < s->count; i++) {
            if (!is_small(s->names[i], side)) continue;
            all->bones = more_room(all->bones, all->count, sizeof *all->bones);
            all->bones[all->count] = (struct small_bone){ .bone = i, .side = side };
            learn_bone(stored, rows, apart, &all->bones[all->count++]);
        }
    }
    free(rows);
    free(apart);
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
