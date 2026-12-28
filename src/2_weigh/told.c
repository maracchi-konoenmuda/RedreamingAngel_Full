/* told.c: says what is wrong with how the dancers go: which fault, of whom, in which frames, and by how much at the most.
 * In:     what is beyond its limit in each frame
 * Out:    lines to read, and which frames are at fault
 * Test:   tests/2_weigh/test_weigh.c */
#include "told.h"
#include <stdio.h>

enum { TOGETHER = 6 };                                       /* frames; faults with no more between them are one */
static const struct { const char *name, *unit; double by; } FAULTS[W_FAULTS] = {
    [W_SLIDES] = { "a standing foot is off its spot", "cm", 100 }, [W_IN_FLOOR] = { "a sole is in the floor", "cm", 100 },
    [W_LEAPS] = { "a limb changes its way too suddenly", "cm a frame", 100 }, [W_TOO_FAST] = { "a limb goes too fast", "cm a frame", 100 },
    [W_FALLS] = { "she would fall", "cm beyond what carries her", 100 }, [W_FLIES] = { "her weight goes as nothing pushes it", "m/s2", FRAMES_A_SECOND * FRAMES_A_SECOND },
    [W_FLOATS] = { "she floats over the floor", "cm", 100 }, [W_THROUGH] = { "one thing is in another", "cm", 100 }, [W_BENT] = { "a joint is bent too far", "degrees", 57.3 },
};

static const char *const BONES[W_CLAVICLE + W_OF_A_SIDE] = { "hips", "lower back", "back", "chest", "neck", "head", "shoulder", "upper arm", "forearm", "hand", "thigh", "calf", "foot", "toes" };
static void say_bone(int bone)
{
    if (bone >= W_CLAVICLE) printf(" %s", bone >= W_ON_SIDE(W_CLAVICLE, 1) ? "right" : "left");
    printf(" %s", BONES[bone < W_CLAVICLE ? bone : W_CLAVICLE + (bone - W_CLAVICLE) % W_OF_A_SIDE]);
}
/* Which bone it is of her that is bent, or is in another; and in whose. */
static void say_which(const struct known *k, const struct dance_text *text, const struct w_pulls *u, int fault)
{
    double most = 0;
    if (fault == W_BENT) {
        int worst = 0;
        for (int b = 1; b < WEIGHED_BONES; b++) { const double by = long_is(vec_is(u->bends[b][0], u->bends[b][1], u->bends[b][2])); if (by > most) { most = by; worst = b; } }
        printf(", her");
        say_bone(worst);
    } else if (fault == W_THROUGH) {
        const struct w_push *worst = NULL;
        for (int p = 0; p < u->push_count; p++) if (u->pushes[p].firm == k->w.firm.through && -u->pushes[p].off > most) { most = -u->pushes[p].off; worst = &u->pushes[p]; }
        if (!worst) return;
        printf(", her");
        say_bone(worst->bone);
        printf(" in %s's", text->dancers[worst->other_her].name);
        say_bone(worst->other_bone);
    }
}

void tell_faults(const struct known *k, const struct w_pulls *pulls, const bool *counts, const struct dance_text *text, int first, bool says, struct told *all)
{
    const int n = k->w.frames;
    *all = (struct told){ 0 };
    for (int fault = 0; fault < W_FAULTS; fault++) for (int her = 0; her < k->w.dancers; her++) {
        int from = -1, last = -1, at = 0;
        double worst = 0;
        for (int f = 0; f <= n; f++) {
            const double by = f < n && counts[her * n + f] ? pulls[her * n + f].wrong[fault] * FAULTS[fault].by : 0;
            if (from >= 0 && (f == n || f - last > TOGETHER)) {
                if (says) {
                    printf("  %s, %s: %d to %d, at the most %.1f %s at %d", text->dancers[her].name, FAULTS[fault].name, from + first, last + first, worst, FAULTS[fault].unit, at + first);
                    say_which(k, text, &pulls[her * n + at], fault);
                    printf("\n");
                }
                from = -1;
                worst = 0;
            }
            if (by <= 0) continue;
            if (from < 0) from = f;
            last = f;
            all->frames[fault]++;
            if (by > worst) { worst = by; at = f; }
            if (by > all->worst[fault]) all->worst[fault] = by;
        }
    }
}

void tell_before_and_after(const struct told *before, const struct told *after)
{
    for (int f = 0; f < W_FAULTS; f++) if (before->frames[f] || after->frames[f])
        printf("  %s: in %d frames, at the most %.1f %s; now in %d, at the most %.1f\n", FAULTS[f].name, before->frames[f], before->worst[f], FAULTS[f].unit, after->frames[f], after->worst[f]);
}
