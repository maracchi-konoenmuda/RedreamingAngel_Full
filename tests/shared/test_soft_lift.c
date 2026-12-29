/* test_soft_lift.c: lets made-up columns down again and again, and sees whether they are lifted off made-up spots as if each spot had been looked at each time, one after another.
 * In:     src/shared/soft_lift.c and what it needs
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_dancer.h"

enum { WIDE = 13, HIGH = 9, COLUMNS = WIDE * HIGH, SPOTS = 4001, ROUNDS = 300 };    /* spots: no multiple of what is looked at at once */
static struct over spots[SPOTS];

static uint32_t drawn_so_far = 1;
static float by_chance(void) { drawn_so_far = drawn_so_far * 1664525u + 1013904223u; return (float)(drawn_so_far >> 8) / (float)(1 << 24); }    /* 0 to 1, the same in each run */

/* The least height between four columns, and the lifting, as they are said in soft_wrap.h and soft_lift.h: in the plainest words. */
static float height(const float *low, const float *high, float a, float b)
{
    const float one = a > b ? low[0] + a * (low[1] - low[0]) + b * (high[1] - low[1]) : low[0] + b * (high[0] - low[0]) + a * (high[1] - high[0]);
    const float other = a + b < 1 ? low[0] + a * (low[1] - low[0]) + b * (high[0] - low[0]) : high[1] + (1 - a) * (high[0] - high[1]) + (1 - b) * (low[1] - high[1]);
    return fminf(one, other);
}
static float lift_plainly(float *of, int *lifted)
{
    float most = 0;
    for (int i = 0; i < SPOTS; i++) {
        const int x = min((int)spots[i].x, WIDE - 2), y = min((int)spots[i].y, HIGH - 2);
        const float a = spots[i].x - (float)x, b = spots[i].y - (float)y, by[4] = { (1 - a) * (1 - b), a * (1 - b), (1 - a) * b, a * b };
        float *low = &of[y * WIDE + x], *high = low + WIDE;
        const float left = spots[i].out + OVER_HER - height(low, high, a, b);
        if (left <= 0) continue;
        const float lifts = left / (by[0] * by[0] + by[1] * by[1] + by[2] * by[2] + by[3] * by[3]);
        low[0] += lifts * by[0], low[1] += lifts * by[1], high[0] += lifts * by[2], high[1] += lifts * by[3];
        most = fmaxf(most, left), ++*lifted;
    }
    return most;
}

int main(void)
{
    static const float MIDDLE = 0.2f, ROUGH = 0.004f, UNDER = 0.006f;    /* m from the pillar; so much her surface goes up and down, and so far clothes lie over skin */
    for (int i = 0; i < SPOTS; i++) {
        float x = by_chance() * (WIDE - 1), y = by_chance() * (HIGH - 1);
        if (x > 3 && x < 5) x -= 3;                          /* there nothing of her is */
        if (i % 50 == 0) x = WIDE - 1;                       /* on the last columns, and right on one */
        if (i % 70 == 0) y = HIGH - 1;
        if (i % 90 == 0) x = floorf(x), y = floorf(y);
        spots[i] = (struct over){ x, y, MIDDLE + 0.03f * sinf(x * 0.7f) * cosf(y * 0.5f) + ROUGH * by_chance() - (i % 3 ? UNDER : 0), 0 };
    }
    const struct wrap w = { .wide = WIDE, .high = HIGH };
    const struct overs all = { spots, SPOTS };
    float quick[COLUMNS], plain[COLUMNS];
    for (int n = 0; n < COLUMNS; n++) quick[n] = plain[n] = MIDDLE + 0.03f;
    struct lifts *l = lifts_begin(&w, &all);
    int lifted = 0, differs = 0, most_differs = 0;
    for (int t = 0; t < ROUNDS; t++) {
        for (int n = 0; n < COLUMNS; n++) {                  /* a little each time; now and then one a good deal, and one up */
            const float chance = by_chance(), down = chance > 0.995f ? 0.01f : chance < 0.005f ? -0.005f : 0.0003f * chance;
            quick[n] -= down, plain[n] -= down;
        }
        most_differs += lift_plainly(plain, &lifted) != lift(l, quick);
        differs += memcmp(quick, plain, sizeof quick) != 0;
        if (differs) break;                                  /* from there on all is another */
    }
    lifts_end(l);
    printf("lifted for %d of %d spots\n", lifted, ROUNDS * SPOTS);
    check(!differs, "the columns end where they would if each spot had been looked at each time, to the last digit");
    check(!most_differs, "it says how far a spot was over them at most");
    check(lifted > 10 * ROUNDS && lifted < ROUNDS * SPOTS / 10, "some are lifted for, and most are not");
    int over = 0;
    l = lifts_begin(&w, &all);
    for (int t = 0; t < 400 && lift(l, quick) > 0; t++);
    lifts_end(l);
    for (int i = 0; i < SPOTS; i++) { const struct spanned is = spanned_of(&w, spots[i].x, spots[i].y); over += spanned_at(&is, quick) < spots[i].out + OVER_HER - 1e-5f; }
    check(!over, "in the end nothing of her is over the columns");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
