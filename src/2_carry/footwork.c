/* footwork.c: how far feet and hips are to be moved so that a foot that stands neither slides nor floats: the best fit over all frames at once, so nothing snaps.
 * In:     where the soles of both feet and the hips are, frame by frame
 * Out:    how far each is to be moved
 * Test:   tests/2_carry/test_carry.c
 *
 * All that is asked is linear in how far left foot, right foot and hips are moved, so for each axis it is one long row of numbers that fits best:
 *     a foot that stands     what of its sole is on the floor does not move from one frame to the next, and is on the floor     very much
 *     a foot in the air      does not go into the floor, and where it goes fast it clears it by a little                        much
 *     wherever they are      feet and hips stay where they are, and feet are moved alike, or a stride gets longer than her legs a little
 *     every way              is as smooth as it was: what is added has no sudden changes of speed                               by how sudden they are
 *     the hips               go with the feet that carry them                                                                   in between */
#include "footwork.h"
#include "even.h"
#include "legs.h"
#include "memory.h"
#include "bone_name.h"
#include "dance_text.h"
#include <stdlib.h>
#include <string.h>

/* Which feet stand is not known: one does if its sole is low and slow. Where both are a little over the floor and she does not fall as whoever leaps does, the lower one is meant to. */
static const double LOW = 0.022, SLOW = 0.35;                /* m, and m/s */
static const double RISES = 0.35;                            /* m/s: a sole that goes up or down faster is on its way, however near the floor. Held to it, it would pull the whole lift that follows down by 5 cm */
static const double HOVERS = 0.06, FALLS = -4.5;             /* m: so high both may be without a leap; m/s2: hips that come down faster are in one */
static const double AS_LOW = 0.004, CARRIES_LOW = 0.012, CARRIES_SLOW = 0.6;    /* m, m, m/s: of the lower one of these */
static const double TURNS = 0.10;                            /* m/s: where the heel goes round the ball faster, the foot turns on that */
enum { SHORTEST = 5, GAP = 4 };                              /* frames: no shorter does a foot stand, and no shorter is it lifted */
static const double CLEARS = 0.022, FAST = 0.8;              /* m that a foot in the air clears the floor by where it is faster than so many m/s */
enum { FALL_EVENED = 6, FALL_AROUND = 4, LEAN_EVENED = 15 }; /* frames before and after */

/* How much each is asked for. A number is in m, or m/s where a speed is asked for, or m/s2. They are those of the earlier project, which gives no reason for their size, and only count against each
 * other: with more for what stands, or less for what is smooth, a foot is held better and the leg jerks; the other way round it slides. What comes first stands far above the rest, as it has to win. */
static const double STAND = 60, STAY = 0.6, FOOT_SMOOTH = 0.012, ALIKE = 1.2, HIPS_WITH = 2, HIPS_WITH_UP = 0.5, HIPS_STAY = 0.3, HIPS_SMOOTH = 0.03, NOT_IN_FLOOR = 40;
enum { PUSHES = 6 };                                         /* times; whatever is in the floor is pushed out, and then it is looked at again */
static const double STILL_IN = 0.0015;                       /* m; so little in the floor is none */

static void speeds(const struct vec *way, int n, double *speed)
{
    for (int f = 1; f + 1 < n; f++) speed[f] = hypot(way[f + 1].x - way[f - 1].x, way[f + 1].z - way[f - 1].z) * FRAMES_A_SECOND / 2;
    if (n > 2) { speed[0] = speed[1]; speed[n - 1] = speed[n - 2]; }
}

static double rises(const struct vec *way, int n, int f) { return f > 0 && f + 1 < n ? fabs(way[f + 1].y - way[f - 1].y) * FRAMES_A_SECOND / 2 : 0; }

static void tidy(bool *there, int n)
{
    for (int f = 0; f < n; f++) {
        if (there[f]) continue;
        int after = f;
        while (after < n && !there[after]) after++;
        if (f > 0 && after < n && after - f < GAP) memset(there + f, true, (after - f) * sizeof *there);
        f = after;
    }
    for (struct run r = { 0 }; next_run(there, n, &r);) if (r.after - r.first < SHORTEST) memset(there + r.first, false, (r.after - r.first) * sizeof *there);
}

static bool *falling(const struct vec *hips, int n)
{
    double weights[2 * FALL_EVENED + 1], *high = room_for(n, sizeof *high), *even = room_for(n, sizeof *even);
    bool *falls = room_for(n, sizeof *falls);
    bell(weights, 2 * FALL_EVENED + 1);
    for (int f = 0; f < n; f++) high[f] = hips[f].y;
    even_by(high, n, 1, weights, FALL_EVENED, true, even);
    for (int f = 1; f + 1 < n; f++) if ((even[f + 1] - 2 * even[f] + even[f - 1]) * FRAMES_A_SECOND * FRAMES_A_SECOND < FALLS)
        for (int k = max(f - FALL_AROUND, 0); k <= min(f + FALL_AROUND, n - 1); k++) falls[k] = true;
    free(high);
    free(even);
    return falls;
}

static void find_standing(struct vec *const soles[SIDES][SPOTS], const struct vec *hips, int n, bool *const in_air[SIDES], bool *const on[SIDES][SPOTS])
{
    bool *falls = falling(hips, n);
    double *high[SIDES], *speed = room_for(n, sizeof *speed), *turns = room_for(n, sizeof *turns);
    struct vec *about = room_for(n, sizeof *about);
    for (int side = 0; side < SIDES; side++) {
        high[side] = room_for(n, sizeof *high[side]);
        for (int f = 0; f < n; f++) high[side][f] = fmin(soles[side][SPOT_BALL][f].y, soles[side][SPOT_HEEL][f].y);
    }
    for (int side = 0; side < SIDES; side++) {
        for (int spot = 0; spot < SPOTS; spot++) {
            const struct vec *way = soles[side][spot];
            speeds(way, n, speed);
            for (int f = 0; f < n; f++) {
                double lower = fmin(high[LEFT][f], high[RIGHT][f]);
                bool carries = lower > LOW && lower < HOVERS && !falls[f] && high[side][f] <= high[1 - side][f] + AS_LOW;
                on[side][spot][f] = way[f].y < (carries ? high[side][f] + CARRIES_LOW : LOW) && speed[f] < (carries ? CARRIES_SLOW : SLOW) && rises(way, n, f) < RISES;
            }
            tidy(on[side][spot], n);
        }
        for (int f = 0; f < n; f++) about[f] = minus(soles[side][SPOT_HEEL][f], soles[side][SPOT_BALL][f]);
        speeds(about, n, turns);
        for (int f = 0; f < n; f++) if (turns[f] > TURNS && on[side][SPOT_BALL][f]) on[side][SPOT_HEEL][f] = false;
        tidy(on[side][SPOT_HEEL], n);
        for (int spot = 0; spot < SPOTS; spot++) for (int f = 0; f < n; f++) if (in_air[side][f]) on[side][spot][f] = false;
    }
    for (int side = 0; side < SIDES; side++) free(high[side]);
    free(falls);
    free(speed);
    free(turns);
    free(about);
}

/* ---- The best fit. Of each frame there are three unknown numbers, and none is tied to one more than two frames away: so the matrix has few numbers beside its diagonal ---- */

enum { BESIDE = 2 * MOVED + MOVED - 1, WIDTH = BESIDE + 1 };
struct fit { int size; double (*matrix)[WIDTH], *right; };    /* matrix: of each row what stands from BESIDE before the diagonal up to it */
struct term { int unknown; double by; };

static void ask(struct fit *fit, const struct term *terms, int count, double value, double weight)    /* that these come to the value */
{
    for (int i = 0; i < count; i++) {
        fit->right[terms[i].unknown] += weight * weight * terms[i].by * value;
        for (int k = 0; k < count; k++) if (terms[k].unknown <= terms[i].unknown)
            fit->matrix[terms[i].unknown][terms[k].unknown - terms[i].unknown + BESIDE] += weight * weight * terms[i].by * terms[k].by;
    }
}

static void solve(struct fit *fit, double *x)    /* Cholesky's way. Changes the fit */
{
    for (int i = 0; i < fit->size; i++) {
        double *row = fit->matrix[i];
        for (int j = max(i - BESIDE, 0); j <= i; j++) {
            double sum = row[j - i + BESIDE];
            for (int k = max(i - BESIDE, 0); k < j; k++) if (j - k <= BESIDE) sum -= row[k - i + BESIDE] * fit->matrix[j][k - j + BESIDE];
            row[j - i + BESIDE] = j < i ? sum / fit->matrix[j][BESIDE] : sqrt(sum);
        }
    }
    for (int i = 0; i < fit->size; i++) {
        double sum = fit->right[i];
        for (int k = max(i - BESIDE, 0); k < i; k++) sum -= fit->matrix[i][k - i + BESIDE] * x[k];
        x[i] = sum / fit->matrix[i][BESIDE];
    }
    for (int i = fit->size - 1; i >= 0; i--) {
        double sum = x[i];
        for (int k = i + 1; k <= min(i + BESIDE, fit->size - 1); k++) sum -= fit->matrix[k][i - k + BESIDE] * x[k];
        x[i] = sum / fit->matrix[i][BESIDE];
    }
}

static void ask_smooth(struct fit *fit, int which, int f, double weight)
{
    double by = FRAMES_A_SECOND * FRAMES_A_SECOND;
    ask(fit, (struct term[]){ { MOVED * (f - 1) + which, by }, { MOVED * f + which, -2 * by }, { MOVED * (f + 1) + which, by } }, 3, 0, weight);
}

static double along(struct vec v, int axis) { return axis == 0 ? v.x : axis == 1 ? v.y : v.z; }
static void set_along(struct vec *v, int axis, double to) { if (axis == 0) v->x = to; else if (axis == 1) v->y = to; else v->z = to; }

static void ask_of_frame(struct fit *fit, struct vec *const soles[SIDES][SPOTS], bool *const on[SIDES][SPOTS], const double (*lean)[SIDES], int n, int axis, int f)
{
    int left = MOVED * f + MOVED_LEFT, right = MOVED * f + MOVED_RIGHT, hips = MOVED * f + MOVED_HIPS;
    bool inside = f > 0 && f + 1 < n, up = axis == 1;
    for (int side = 0; side < SIDES; side++) {
        int foot = MOVED * f + side;
        ask(fit, (struct term[]){ { foot, 1 } }, 1, 0, STAY);
        if (inside) ask_smooth(fit, side, f, FOOT_SMOOTH);
        for (int spot = 0; spot < SPOTS; spot++) {
            const struct vec *way = soles[side][spot];
            const bool *down = on[side][spot];
            if (up && down[f]) ask(fit, (struct term[]){ { foot, 1 } }, 1, -way[f].y, STAND);
            if (!up && f + 1 < n && down[f] && down[f + 1])
                ask(fit, (struct term[]){ { foot, -FRAMES_A_SECOND }, { foot + MOVED, FRAMES_A_SECOND } }, 2, -(along(way[f + 1], axis) - along(way[f], axis)) * FRAMES_A_SECOND, STAND);
        }
    }
    if (!up) ask(fit, (struct term[]){ { left, 1 }, { right, -1 } }, 2, 0, ALIKE);
    ask(fit, (struct term[]){ { left, -lean[f][LEFT] }, { right, -lean[f][RIGHT] }, { hips, 1 } }, 3, 0, up ? HIPS_WITH_UP : HIPS_WITH);
    ask(fit, (struct term[]){ { hips, 1 } }, 1, 0, HIPS_STAY);
    if (inside) ask_smooth(fit, MOVED_HIPS, f, HIPS_SMOOTH);
}

static bool stands(bool *const on[SIDES][SPOTS], int side, int f) { return on[side][SPOT_BALL][f] || on[side][SPOT_HEEL][f]; }

/* How much of her weight each foot has. */
static double (*leaning(bool *const on[SIDES][SPOTS], int n))[SIDES]
{
    double weights[2 * LEAN_EVENED + 1], (*lean)[SIDES] = room_for(n, sizeof *lean), (*even)[SIDES] = room_for(n, sizeof *even);
    bell(weights, 2 * LEAN_EVENED + 1);
    for (int f = 0; f < n; f++) {
        lean[f][LEFT] = 0.5 + 0.5 * (stands(on, LEFT, f) - stands(on, RIGHT, f));
        lean[f][RIGHT] = 1 - lean[f][LEFT];
    }
    even_by(lean[0], n, SIDES, weights, LEAN_EVENED, true, even[0]);
    free(lean);
    return even;
}

void footwork_solve(struct vec *const soles[SIDES][SPOTS], const struct vec *hips, int n, bool *const in_air[SIDES], struct vec *const moved[MOVED])
{
    bool *on[SIDES][SPOTS], *pushed[SIDES][SPOTS];
    double *least[SIDES], *speed[SPOTS];
    size_t size = (size_t)MOVED * n;
    for (int spot = 0; spot < SPOTS; spot++) speed[spot] = room_for(n, sizeof *speed[spot]);
    for (int side = 0; side < SIDES; side++) for (int spot = 0; spot < SPOTS; spot++) { on[side][spot] = room_for(n, sizeof(bool)); pushed[side][spot] = room_for(n, sizeof(bool)); }
    find_standing(soles, hips, n, in_air, on);
    for (int side = 0; side < SIDES; side++) {
        least[side] = room_for(n, sizeof *least[side]);
        for (int spot = 0; spot < SPOTS; spot++) speeds(soles[side][spot], n, speed[spot]);
        for (int f = 0; f < n; f++) least[side][f] = !stands(on, side, f) && fmax(speed[SPOT_BALL][f], speed[SPOT_HEEL][f]) > FAST ? CLEARS : 0;
    }
    double (*lean)[SIDES] = leaning(on, n), *x = room_for(size, sizeof *x);
    struct fit once = { (int)size, room_for(size, sizeof *once.matrix), room_for(size, sizeof *once.right) }, fit = { (int)size, room_for(size, sizeof *fit.matrix), room_for(size, sizeof *fit.right) };
    for (int axis = 0; axis < 3; axis++) {
        memset(once.matrix, 0, size * sizeof *once.matrix);
        memset(once.right, 0, size * sizeof *once.right);
        for (int f = 0; f < n; f++) ask_of_frame(&once, soles, on, lean, n, axis, f);
        for (int time = 0; time < (axis == 1 ? PUSHES : 1); time++) {
            memcpy(fit.matrix, once.matrix, size * sizeof *fit.matrix);
            memcpy(fit.right, once.right, size * sizeof *fit.right);
            for (int side = 0; axis == 1 && side < SIDES; side++) for (int spot = 0; spot < SPOTS; spot++) for (int f = 0; f < n; f++)
                if (pushed[side][spot][f]) ask(&fit, (struct term[]){ { MOVED * f + side, 1 } }, 1, least[side][f] - soles[side][spot][f].y, NOT_IN_FLOOR);
            solve(&fit, x);
            for (int side = 0; axis == 1 && side < SIDES; side++) for (int spot = 0; spot < SPOTS; spot++) for (int f = 0; f < n; f++)
                pushed[side][spot][f] |= soles[side][spot][f].y + x[MOVED * f + side] < least[side][f] - STILL_IN;
        }
        for (int which = 0; which < MOVED; which++) for (int f = 0; f < n; f++) set_along(&moved[which][f], axis, x[MOVED * f + which]);
    }
    for (int side = 0; side < SIDES; side++) {
        free(least[side]);
        for (int spot = 0; spot < SPOTS; spot++) { free(on[side][spot]); free(pushed[side][spot]); }
    }
    for (int spot = 0; spot < SPOTS; spot++) free(speed[spot]);
    free(lean);
    free(x);
    free(once.matrix);
    free(once.right);
    free(fit.matrix);
    free(fit.right);
}
