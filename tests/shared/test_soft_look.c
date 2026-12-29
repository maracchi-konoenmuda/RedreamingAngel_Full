/* test_soft_look.c: holds the numbers by which a soft chest looks as the owner accepted it on 29 December 2026: how the skin spreads a dent, how steep and how quick it may be, and what a made-up dancer's dent comes to.
 * In:     src/shared/soft_chest.c and what it needs; build/card.dll if it was built, and a card if there is one
 * Out:    ends with 1 if anything is wrong. With --measures it also says what was measured
 *
 * If one of these fails, she is drawn otherwise than she was. That may be right, but only the owner can say so: then the numbers here go along.
 * The owner saw the look with these numbers in the whole dance and accepted it on the same day. Before, a column could count several times for a spot: dents in large triangles were 0.4 and 2 mm deeper. */
#include <windows.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
#include "../../src/shared/soft_chest.c"
#include "../../src/shared/soft_solve.c"
#include "made_up_dancer.h"

static bool measures;
static bool near_to(double is, double by_right, double by, const char *what)    /* mm */
{
    const bool right = fabs(is - by_right) <= by;
    if (measures || !right) printf("%s: %.3f mm, by right %.3f\n", what, is, by_right);
    return right;
}

/* ---- A flat board of columns, a centimetre from one to the next, 10 cm deep, instead of her: the stages are looked at one by one ---- */

enum { WIDE = 41, HIGH = 41, COLUMNS = WIDE * HIGH, MIDDLE = 20, LONGEST = 80, MOST_ARM = 3 };
static const float DEEP = 0.1f, MAY = 0.09f;                 /* m */
static float need[COLUMNS], thick[COLUMNS], soft_all[COLUMNS], goes_all[LONGEST * COLUMNS], most_all[LONGEST * COLUMNS], spare[LONGEST * COLUMNS];
static struct vecf at[2 * COLUMNS + 3 * MOST_ARM + 3], up[COLUMNS];
static struct soft_corners arm[MOST_ARM], one_of_hers = { { 0, 1, 2 } };
static struct soft_point lies[3];
static int near_count[1], near_which[1];
static struct soft_box near_box[1];
static uint64_t left[LONGEST];

static int column_at(int x, int y) { return y * WIDE + x; }
static struct soft_at board(int frames)
{
    struct soft_at s = { .size = { WIDE, HIGH, 6 }, .columns = COLUMNS, .points = 2 * COLUMNS, .arm_first = 2 * COLUMNS, .drawn_first = 2 * COLUMNS + 3 * MOST_ARM, .frames = frames, .count = 1, .hers = 1,
                         .arms = arm, .drawn = &one_of_hers, .lies = lies, .soft = soft_all, .at = at, .up = up, .thick = thick, .need = need, .near_count = near_count, .near_which = near_which, .near_box = near_box,
                         .goes = goes_all, .most = most_all, .spare = spare, .left = left };
    for (int n = 0; n < COLUMNS; n++) {
        at[n] = vecf_is(0.01f * (float)(n % WIDE), 0.01f * (float)(n / WIDE), 0), at[n + COLUMNS] = vecf_is(at[n].x, at[n].y, DEEP);
        up[n] = vecf_is(0, 0, 1), thick[n] = DEEP, soft_all[n] = 1, need[n] = 0;
    }
    for (int i = 0; i < frames * COLUMNS; i++) most_all[i] = MAY, goes_all[i] = 0;
    return s;
}
/* A triangle of an arm, so large that it lies over the columns round the middle, so far under the outermost nodes. */
static void arm_under(struct soft_at *s, float under)
{
    const int k = s->arm_triangles++;
    for (int m = 0; m < 3; m++) arm[k].of[m] = 3 * k + m, at[s->arm_first + 3 * k + m] = vecf_is(m == 1 ? 0.32f : 0.15f, m == 2 ? 0.32f : 0.15f, DEEP - under);
}

static void spreads_as_far(void)
{
    static const float PRESSED = 0.03f;                      /* m */
    struct soft_at s = board(1);
    for (int y = 0; y < HIGH; y++) need[column_at(MIDDLE, y)] = PRESSED;
    do_frame(&s, SOFT_SPREAD_OUT, 0);
    const float under = goes_all[column_at(MIDDLE, MIDDLE)], beside = goes_all[column_at(MIDDLE + 5, MIDDLE)], further = goes_all[column_at(MIDDLE + 10, MIDDLE)];
    check(near_to(1000 * under, 30, 0.001, "under the arm") && near_to(1000 * beside, 30 * exp(-1), 0.3, "5 cm beside it") && near_to(1000 * further, 30 * exp(-2), 0.3, "10 cm beside it"),
          "5 cm beside the arm a dent is down to a third of its depth, and 10 cm beside it to a third of that");
    double more = 0;
    memcpy(spare, goes_all, COLUMNS * sizeof *spare);
    for (int again = 0; again < 5; again++) do_frame(&s, SOFT_SPREAD_OUT, 0);
    for (int n = 0; n < COLUMNS; n++) more = fmax(more, 1000 * fabs(goes_all[n] - spare[n]));
    check(near_to(more, 0, 0.01, "and it goes on by"), "the skin has come to rest: spread on five times as long, nothing goes any further");
}
static void slopes_as_steep(void)
{
    struct soft_at s = board(1);
    double off = 0;
    need[column_at(MIDDLE, MIDDLE)] = 0.075f;                /* as deep as anything of her may go */
    do_frame(&s, SOFT_SLOPES, 0);
    for (int n = 0; n < COLUMNS; n++) off = fmax(off, fabs(1000 * need[n] - fmax(75 - 10 * (abs(n % WIDE - MIDDLE) + abs(n / WIDE - MIDDLE)), 0)));
    check(near_to(off, 0, 0.01, "a slope is off by"), "from the deepest column on each stands a centimetre further out than the one before it, all the way up");
}
static void goes_by_the_deepest(void)
{
    static const float UNDER[MOST_ARM] = { 0.012f, 0.031f, 0.02f };    /* m; the deepest is neither the first nor the last */
    struct soft_at s = board(1);
    for (int k = 0; k < MOST_ARM; k++) arm_under(&s, UNDER[k]);
    do_frame(&s, SOFT_NEAR, 0), do_frame(&s, SOFT_NEEDS, 0);
    check(near_to(1000 * need[column_at(MIDDLE, MIDDLE)], 32.5, 0.001, "a column under an arm"), "a column goes down to the deepest spot of the arm in it, and 1.5 mm further");
    check(!need[column_at(2, 2)], "and one beside it does not");
}
/* What of an arm is that far under what is drawn, beside or between the columns, is let out by these; what is deeper is somewhere else. */
static void is_seen_through(float under, double by_right, const char *what)
{
    struct soft_at s = board(1);
    for (int m = 0; m < 3; m++) {
        const int x = MIDDLE - 1 + (m == 1 ? 3 : 0), y = MIDDLE - 1 + (m == 2 ? 3 : 0);
        lies[m] = (struct soft_point){ .cell = (uint32_t)(column_at(x, y) + 4 * COLUMNS), .on = { 0, 0, 1 }, .share = 1 };
        at[s.drawn_first + m] = at[column_at(x, y) + COLUMNS];
    }
    arm_under(&s, under);
    do_frame(&s, SOFT_NEAR, 0), do_frame(&s, SOFT_BEHIND, 0);
    double most = 0;
    for (int n = 0; n < COLUMNS; n++) most = fmax(most, 1000 * need[n]);
    check(near_to(most, by_right, 0.02, "a drawn triangle is let down by"), what);
}
/* The tip of an arm, a centimetre under the middle of a small drawn triangle whose corners all lie among the same four columns: so far go the two on the one side and the two on the other.
 * Were a column counted anew for each corner, it would go further than the tip needs, and swing by more than the arm as this breathes. */
static void tip_under(float across, double nearer, double further, const char *what)    /* of a cell, from the first two to the others; mm */
{
    static const float CORNERS[3][2] = { { -0.04f, -0.4f }, { 0.08f, 0 }, { -0.04f, 0.4f } };    /* of a cell, from the middle of the triangle */
    static const float UNDER = 0.01f, OUT_OF_HER = 0.05f;       /* m; the other two corners of the arm's triangle are that far outside */
    struct soft_at s = board(1);
    const int first = column_at(MIDDLE, MIDDLE);
    for (int m = 0; m < 3; m++) {
        const float x = across + CORNERS[m][0], y = 0.5f + CORNERS[m][1];
        lies[m] = (struct soft_point){ .cell = (uint32_t)(first + 4 * COLUMNS), .on = { x, y, 1 }, .share = 1 };
        at[s.drawn_first + m] = vecf_is(at[first].x + 0.01f * x, at[first].y + 0.01f * y, DEEP);
    }
    arm_under(&s, -OUT_OF_HER);
    at[s.arm_first] = vecf_is(at[first].x + 0.01f * across, at[first].y + 0.005f, DEEP - UNDER);
    do_frame(&s, SOFT_NEAR, 0), do_frame(&s, SOFT_BEHIND, 0);
    bool right = true;
    for (int n = 0; n < COLUMNS; n++) {
        const int x = n % WIDE - MIDDLE, y = n / WIDE - MIDDLE;
        const double by_right = (y == 0 || y == 1) ? x == 0 ? nearer : x == 1 ? further : 0 : 0;
        if (by_right || need[n]) right = near_to(1000 * need[n], by_right, 0.02, "a column round a tip goes") && right;
    }
    check(right, what);
}
static void in_time(struct soft_at *s) { for (int what = 0; what < SOFT_TIMES; what++) do_stage(s, SOFT_IN_TIME, what); }
static void goes_as_quick(void)
{
    enum { IS_THERE = 40 };
    const int n = column_at(MIDDLE, MIDDLE);
    struct soft_at s = board(LONGEST);
    double quickest = 0;
    s.goes[IS_THERE * COLUMNS + n] = 0.075f;
    in_time(&s);
    for (int f = 1; f < LONGEST; f++) quickest = fmax(quickest, 1000 * fabs(s.goes[f * COLUMNS + n] - s.goes[(f - 1) * COLUMNS + n]));
    check(near_to(quickest, 7, 0.001, "from one frame to the next"), "what has to be deep from one frame to the next gets there by 7 mm a frame, no quicker and no slower");
    check(near_to(1000 * s.goes[IS_THERE * COLUMNS + n], 75, 0.001, "in that frame"), "and is there in time");

    s = board(LONGEST);
    s.goes[IS_THERE * COLUMNS + n] = 0.075f, s.most[(IS_THERE + 1) * COLUMNS + n] = 0.03f;
    in_time(&s);
    check(near_to(1000 * s.goes[(IS_THERE + 1) * COLUMNS + n], 30, 0.001, "where it may go no further"), "but in no frame does it go further than it may there, even if it is quicker then");
}

/* ---- What a dent of the made-up dancer comes to ---- */

/* Her left arm lies so deep in her, m; and how far her columns go then: of all together the mean, the deepest one, and how many go by more than a millimetre. */
struct dent { float deep; double mean, deepest; int count; };
static void dents_are(const struct soft_chest *c, const struct dent *by_right, int count, const char *what)
{
    static const struct vector LAID = { 0.19f, 0.04f, 0.18f };    /* m; the middle of the arm just touches her left breast */
    const int columns = c->at.columns;
    bool right = true;
    for (int i = 0; i < count; i++) {
        const struct vector from = bones[UPPER].built.position, there = { from.x + LAID.x, from.y + LAID.y, from.z + LAID.z - by_right[i].deep };
        const struct track track = { { TRACK_POSITION, UPPER, 1 }, (const float *)&there };
        const struct clip still = { .rate = 60, .frames = 1, .length = 1, .track_count = 1, .tracks = (struct track *)&track };
        struct soft_goes *g = soft_chest_solve(c, &still, (struct frames){ 0, 0 });
        double sum = 0, most = 0;
        int over = 0;
        for (int n = 0; n < columns; n++) { const double mm = 1000 * SOFT_FINEST * g->steps[n]; sum += mm, most = fmax(most, mm), over += mm > 1; }
        if (measures) printf("{ %.3ff, %.3f, %.3f, %d },\n", by_right[i].deep, sum / columns, most, over);
        right = near_to(sum / columns, by_right[i].mean, 0.005, what) && right, right = near_to(most, by_right[i].deepest, 0.03, what) && right, right = abs(over - by_right[i].count) <= 3 && right;
        soft_goes_end(g);
    }
    check(right, what);
}
/* Triangles of some 3 cm, which go straight across a dent, as in the files of the game. */
static void draw_her_coarsely(void)
{
    enum { EACH = 4 };
    uint32_t *to = her_corners;
    for (int l = 0; l < SKINS; l++) for (int y = EACH; y < UP; y += EACH) for (int x = EACH; x < ROUND; x += EACH) {
        const uint32_t i = (uint32_t)((l * UP + y) * ROUND + x);
        corners(&to, i - EACH * (ROUND + 1), i - EACH, i - EACH * ROUND, i);
    }
    her_part.indices = her_patch.count = (uint32_t)(to - her_corners);
}

int main(int count, char **word)
{
    static const struct dent FINE[] = { { 0.01f, 0.742, 14.940, 299 }, { 0.03f, 2.426, 34.905, 591 }, { 0.06f, 6.018, 64.900, 823 } }, COARSE[] = { { 0.01f, 0.718, 14.905, 289 }, { 0.03f, 2.480, 35.840, 592 }, { 0.06f, 6.325, 70.810, 835 } };
    measures = count > 1 && !strcmp(word[1], "--measures");
    spreads_as_far();
    slopes_as_steep();
    goes_by_the_deepest();
    is_seen_through(0.01f, 10.5, "an arm that shows through a drawn triangle between two columns is let out");
    is_seen_through(0.014f, 14.5, "also if it is up to 1.5 cm under it");
    is_seen_through(0.02f, 0, "what is further under it does not show through it");
    tip_under(0.4f, 10.5, 10.5, "the columns round the tip of an arm go down by what it needs, all alike, however many corners hang on them");
    tip_under(0.05f, 10.5 / 0.9625, 10.5 / 0.9625 / 4, "but one that moves the skin there by a fortieth only, by a quarter of that");
    goes_as_quick();

    make_her();
    struct soft_chest *c = soft_chest_begin(&her);
    dents_are(c, FINE, sizeof FINE / sizeof *FINE, "a dent of the made-up dancer comes to what it was when its look was accepted");
    soft_chest_end(c);
    draw_her_coarsely();
    c = soft_chest_begin(&her);
    dents_are(c, COARSE, sizeof COARSE / sizeof *COARSE, "and so it does where she is drawn in large triangles");
    soft_chest_end(c);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
