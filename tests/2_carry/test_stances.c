/* test_stances.c: has a made-up dancer walk for half a minute, onto a place at the end that lies elsewhere than hers, and looks where the feet are set down.
 * In:     src/2_carry/stances.c and what it needs
 * Out:    ends with 1 if anything is wrong */
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/2_carry/stances.c"
#include "../../src/shared/memory.c"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

/* She sets down one foot every half second, the left one first, and lifts the other a little later: so both stand for a moment at each step. */
enum { STEPS = 60, MISREAD = 30, OF_STEP = 30, BOTH = 10, FRAMES = STEPS * OF_STEP + BOTH };
static const double WIDE = 0.1, FAR = 0.4;                   /* m: to each side of her way, and from step to step */
static struct vec balls_at[SIDES][FRAMES];
static struct run stands_from[SIDES][STEPS];
static struct vec spots_at[SIDES][STEPS];
static bool settled_at[SIDES][STEPS];

static struct vec steps_to(int step) { return (struct vec){ step % 2 ? -WIDE : WIDE, 0, step * FAR }; }

/* elsewhere: m that the dance beyond the end has both feet to the side of where hers are; there it settles the last stand of each. slips: m that the left foot is read to go to the side in the middle of her way, while it stands. */
static struct stance_off walk(double elsewhere, double slips, struct stood feet[SIDES])
{
    memset(settled_at, 0, sizeof settled_at);
    for (int side = 0; side < SIDES; side++) feet[side] = (struct stood){ { stands_from[side], 0 }, spots_at[side], settled_at[side] };
    for (int step = 0; step < STEPS; step++) {
        struct stands *s = &feet[step % 2 ? RIGHT : LEFT].stands;
        s->runs[s->count++] = (struct run){ step * OF_STEP, min((step + 1) * OF_STEP + BOTH, FRAMES) };
    }
    for (int side = 0; side < SIDES; side++) {
        const struct stands *s = &feet[side].stands;
        for (int i = 0, f = 0; f < FRAMES; f++) {
            while (i + 1 < s->count && f >= s->runs[i + 1].first) i++;
            struct vec here = steps_to(2 * i + side), next = i + 1 < s->count ? steps_to(2 * i + 2 + side) : here;
            double gone = f < s->runs[i].after || i + 1 == s->count ? 0 : (double)(f - s->runs[i].after) / (s->runs[i + 1].first - s->runs[i].after);
            balls_at[side][f] = mix_vecs(here, next, gone);
            if (2 * i + side == MISREAD && f < s->runs[i].after) balls_at[side][f].x += slips * (f - s->runs[i].first) / (s->runs[i].after - s->runs[i].first);
        }
        settled_at[side][s->count - 1] = true;
        spots_at[side][s->count - 1] = plus(steps_to(2 * (s->count - 1) + side), (struct vec){ elsewhere, 0, 0 });
    }
    return stances_find((struct vec *[SIDES]){ balls_at[LEFT], balls_at[RIGHT] }, feet);
}

/* How far a foot is set down from where hers is, at most, in the steps from the first to before the other. */
static double off_most(const struct stood feet[SIDES], int first, int after)
{
    double most = 0;
    for (int step = first; step < after; step++) { struct vec o = minus(feet[step % 2 ? RIGHT : LEFT].spots[step / 2], steps_to(step)); most = fmax(most, hypot(o.x, o.z)); }
    return most;
}

int main(void)
{
    struct stood feet[SIDES];
    enum { LAST_WAY = 20 };                                  /* steps: 10 s, in which she may go over to where the dance beyond has her */
    walk(0, 0, feet);
    check(off_most(feet, 0, STEPS) < 0.001, "who ends where the dance goes on stands where the dancer does");
    for (int k = 1; k <= 3; k++) {
        double elsewhere = 0.3 * k;
        struct stance_off off = walk(elsewhere, 0, feet);
        double before = off_most(feet, 0, STEPS - LAST_WAY);
        printf("  an end %.1f m elsewhere: the feet stand up to %.1f cm otherwise to each other, and until 10 s before it up to %.1f cm from the dancer's places\n", elsewhere, off.by * 100, before * 100);
        check(off.by <= MOST_OFF, "the feet stand to each other as the dancer's do, on the way to an end that lies elsewhere too");
        check(before < 0.06, "and long before it each foot still stands where the dancer's does");
    }
    struct stance_off off = walk(0, 0.9, feet);
    double before = off_most(feet, 0, MISREAD - 8), after = off_most(feet, MISREAD + 8, STEPS);
    printf("  a foot that is read to slip by 90 cm: the feet stand up to %.1f cm otherwise to each other, and 4 s away from it %.1f and %.1f cm from the dancer's places\n", off.by * 100, before * 100, after * 100);
    check(before < 0.1 && after < 0.1, "one step that is read wrong takes nobody off the dancer's places in all the others");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
