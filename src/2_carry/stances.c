/* stances.c: where on the floor each foot stands, for all stands of a section at once, so that the feet stand to each other as the dancer's do.
 * In:     where the balls of the dancer's feet are, frame by frame; from when until when each foot stands; and the spots that are settled already, at the ends
 * Out:    a spot for each stand
 * Test:   tests/2_carry/test_stances.c
 *
 * How far away somebody is was read badly, but that is wrong by the same for both feet: so how they stand to each other is surer than where. Where the dance around the section has them elsewhere,
 * the way there must not go into the one foot sooner than into the other, or the wrong leg comes to be in front. All that is asked is linear in the spots, so for each axis it is what fits best:
 *     while both feet stand     they stand to each other as the dancer's do       very much
 *     from stand to stand       a step goes as far as the dancer's                in between
 *     wherever they stand       that is where the dancer's foot is                a little
 * At the ends the spots are settled. So the feet go over to where the dance beyond has them in the steps that the dancer takes, both alike, and the place on the floor is what gives way. */
#include "stances.h"
#include "memory.h"
#include <stdlib.h>

/* How much each is asked for, in each frame; they only count against each other. */
static const double STANCE = 1;
static const double STEP = 6;                        /* for a whole step: as much as six frames on both feet, which is a quick change of feet */
/* PLACE: so somebody whose way is 5 cm off is where the dancer is after two steps. From a metre away the feet would then come to stand 40 cm otherwise to each other on the way.
 * So wherever feet stand further off than MOST_OFF, the stands around give way: so little is asked for there that a section is over before it is of any use. Only as many do as it takes, GIVES_WAY
 * frames further around each time, a second. If all stands gave way at once, one step too long would take her off her places through the whole section.
 * But where feet stand nearly as far off with all stands giving way, HELPS less, the reading has a step and a stance that do not go together, and none gives way for it. */
static const double PLACE = 0.03, PLACE_LEAST = 0.0002, HELPS = 0.01;    /* the last in m */
enum { GIVES_WAY = 60 };
const double MOST_OFF = 0.10;                        /* m; less than a foot is wide: no leg comes to be in front by that which was not */
enum { SETTLES = 4, OF_STAND = 5 };                  /* frames at each end of a stand in which the foot comes and goes, and no more of a short one than one part of so many */

struct fit { int count; double *matrix, *right[2]; };    /* right: x and z */

/* A run without the frames in which the foot comes and goes. */
static struct run at_rest(struct run r)
{
    int off = min(SETTLES, (r.after - r.first) / OF_STAND);
    return (struct run){ r.first + off, r.after - off };
}

static struct vec middle(const struct vec *ball, int first, int after)
{
    struct vec sum = { 0 };
    for (int f = first; f < after; f++) sum = plus(sum, ball[f]);
    return times(sum, 1.0 / (after - first));
}

/* That spot a less spot b, or spot a alone if b is -1, comes to this. */
static void ask(struct fit *fit, int a, int b, struct vec comes_to, double weight)
{
    int n = fit->count;
    fit->matrix[a * n + a] += weight;
    fit->right[0][a] += weight * comes_to.x;
    fit->right[1][a] += weight * comes_to.z;
    if (b < 0) return;
    fit->matrix[b * n + b] += weight;
    fit->matrix[a * n + b] -= weight;
    fit->matrix[b * n + a] -= weight;
    fit->right[0][b] -= weight * comes_to.x;
    fit->right[1][b] -= weight * comes_to.z;
}

/* What is settled is no longer asked for: it goes over to the right side, and its own row says only what it is. */
static void settle(struct fit *fit, int which, struct vec at)
{
    int n = fit->count;
    for (int i = 0; i < n; i++) {
        fit->right[0][i] -= fit->matrix[i * n + which] * at.x;
        fit->right[1][i] -= fit->matrix[i * n + which] * at.z;
        fit->matrix[i * n + which] = fit->matrix[which * n + i] = 0;
    }
    fit->matrix[which * n + which] = 1;
    fit->right[0][which] = at.x;
    fit->right[1][which] = at.z;
}

/* Gauss's way. No pivot is looked for: each spot is asked for by itself too, so what stands on the diagonal is the largest. Changes the fit; what comes out stands in right. */
static void solve(struct fit *fit)
{
    int n = fit->count;
    double *m = fit->matrix;
    for (int k = 0; k < n; k++) for (int i = k + 1; i < n; i++) {
        double by = m[i * n + k] / m[k * n + k];
        if (!by) continue;
        for (int j = k; j < n; j++) m[i * n + j] -= by * m[k * n + j];
        for (int axis = 0; axis < 2; axis++) fit->right[axis][i] -= by * fit->right[axis][k];
    }
    for (int k = n - 1; k >= 0; k--) for (int axis = 0; axis < 2; axis++) {
        for (int j = k + 1; j < n; j++) fit->right[axis][k] -= m[k * n + j] * fit->right[axis][j];
        fit->right[axis][k] /= m[k * n + k];
    }
}

static struct fit fit_begin(int count) { return (struct fit){ count, room_for((size_t)count * count, sizeof(double)), { room_for(count, sizeof(double)), room_for(count, sizeof(double)) } }; }
static void fit_end(struct fit *fit) { free(fit->matrix); free(fit->right[0]); free(fit->right[1]); }

/* The frames in which both feet stand in these two stands, at rest if there are any such ones, or else the one in their middle; none if first is not before after. */
static struct run on_both(struct run left, struct run right)
{
    struct run a = at_rest(left), b = at_rest(right), both = { max(a.first, b.first), min(a.after, b.after) };
    if (both.first < both.after) return both;
    both = (struct run){ max(left.first, right.first), min(left.after, right.after) };
    int middle = (both.first + both.after) / 2;
    return both.first < both.after ? (struct run){ middle, middle + 1 } : both;
}
static struct vec apart(struct vec *const balls[SIDES], struct run both) { return minus(middle(balls[LEFT], both.first, both.after), middle(balls[RIGHT], both.first, both.after)); }

/* gives_way: of each stand, whether it hardly counts where the dancer's foot is. */
static void find_with(struct vec *const balls[SIDES], struct stood feet[SIDES], bool *const gives_way[SIDES])
{
    int lefts = feet[LEFT].stands.count, rights = feet[RIGHT].stands.count;    /* the spots of the right foot come after those of the left */
    struct fit fit = fit_begin(lefts + rights);
    for (int side = 0; side < SIDES; side++) {
        const struct run *runs = feet[side].stands.runs;
        const struct vec *ball = balls[side];
        int from = side * lefts;
        for (int i = 0; i < feet[side].stands.count; i++) {
            struct run r = at_rest(runs[i]);
            ask(&fit, from + i, -1, middle(ball, r.first, r.after), (gives_way[side][i] ? PLACE_LEAST : PLACE) * (r.after - r.first));
            if (!i) continue;
            struct run was = at_rest(runs[i - 1]);
            ask(&fit, from + i, from + i - 1, minus(middle(ball, r.first, min(r.first + SETTLES, r.after)), middle(ball, max(was.after - SETTLES, was.first), was.after)), STEP);
        }
    }
    for (int i = 0; i < lefts; i++) for (int k = 0; k < rights; k++) {
        struct run both = on_both(feet[LEFT].stands.runs[i], feet[RIGHT].stands.runs[k]);
        if (both.first < both.after) ask(&fit, i, lefts + k, apart(balls, both), STANCE * (both.after - both.first));
    }
    for (int side = 0; side < SIDES; side++) for (int i = 0; i < feet[side].stands.count; i++) if (feet[side].settled[i]) settle(&fit, side * lefts + i, feet[side].spots[i]);
    solve(&fit);
    for (int side = 0; side < SIDES; side++) for (int i = 0; i < feet[side].stands.count; i++) {
        feet[side].spots[i].x = fit.right[0][side * lefts + i];
        feet[side].spots[i].z = fit.right[1][side * lefts + i];
    }
    fit_end(&fit);
}

/* How far off the feet stand in the frames in which both do. */
static double stands_off(struct vec *const balls[SIDES], const struct stood feet[SIDES], int left, int right, struct run both)
{
    struct vec off = minus(minus(feet[LEFT].spots[left], feet[RIGHT].spots[right]), apart(balls, both));
    return hypot(off.x, off.z);
}

/* Where both feet stand at an end, the dance beyond has them there, and nothing here can help it. at_best: how far off they stand if all stands give way, for each left one with each right one.
 * around: so many frames before and after feet that stand too far off, all stands give way from now on; too_far: whether there are any such feet. */
static struct stance_off furthest_off(struct vec *const balls[SIDES], const struct stood feet[SIDES], const double *at_best, int around, bool *const gives_way[SIDES], bool *too_far)
{
    struct stance_off most = { 0 };
    *too_far = false;
    for (int i = 0; i < feet[LEFT].stands.count; i++) for (int k = 0; k < feet[RIGHT].stands.count; k++) {
        struct run both = on_both(feet[LEFT].stands.runs[i], feet[RIGHT].stands.runs[k]);
        if (both.first >= both.after || (feet[LEFT].settled[i] && feet[RIGHT].settled[k])) continue;
        double by = stands_off(balls, feet, i, k, both);
        if (by > most.by) most = (struct stance_off){ by, both.first };
        if (by <= fmax(MOST_OFF, at_best[i * feet[RIGHT].stands.count + k] + HELPS)) continue;
        *too_far = true;
        for (int side = 0; side < SIDES; side++) for (int j = 0; j < feet[side].stands.count; j++) {
            struct run r = feet[side].stands.runs[j];
            if (r.after > both.first - around && r.first < both.after + around) gives_way[side][j] = true;
        }
    }
    return most;
}

struct stance_off stances_find(struct vec *const balls[SIDES], struct stood feet[SIDES])
{
    struct stance_off off;
    bool *gives_way[SIDES], too_far;
    int over = 0, lefts = feet[LEFT].stands.count, rights = feet[RIGHT].stands.count;    /* over: frames, from before the first stand until after the last */
    double *at_best = room_for((size_t)lefts * rights, sizeof *at_best);
    for (int side = 0; side < SIDES; side++) {
        const struct stands *s = &feet[side].stands;
        gives_way[side] = room_for(s->count, sizeof *gives_way[side]);
        for (int i = 0; i < s->count; i++) gives_way[side][i] = true;
        if (s->count) over = max(over, s->runs[s->count - 1].after);
    }
    find_with(balls, feet, gives_way);
    for (int i = 0; i < lefts; i++) for (int k = 0; k < rights; k++) {
        struct run both = on_both(feet[LEFT].stands.runs[i], feet[RIGHT].stands.runs[k]);
        if (both.first < both.after) at_best[i * rights + k] = stands_off(balls, feet, i, k, both);
    }
    for (int side = 0; side < SIDES; side++) for (int i = 0; i < feet[side].stands.count; i++) gives_way[side][i] = false;
    for (int around = GIVES_WAY;; around += GIVES_WAY) {
        find_with(balls, feet, gives_way);
        off = furthest_off(balls, feet, at_best, around, gives_way, &too_far);
        if (!too_far || around > over + GIVES_WAY) break;    /* the last time all of them give way */
    }
    for (int side = 0; side < SIDES; side++) free(gives_way[side]);
    free(at_best);
    return off;
}
