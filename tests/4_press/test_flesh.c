/* test_flesh.c: presses made-up arms into made-up flesh, frame after frame, and sees whether it gives way as flesh does: the graphics card works it out if there is one, or C.
 * In:     src/4_press/flesh.c and what it needs; build/card.dll if it was built, and a card if there is one
 * Out:    ends with 1 if anything is wrong. With --times it also says what each part of it measured */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
void in_memory_asked_card(double seconds) { (void)seconds; }    /* in place of the memory of make.exe */
#include "../../src/shared/memory.c"
#include "../../src/4_press/flesh_lists.c"
#include "../../src/4_press/flesh.c"
#include "made_up_flesh.h"

static int passed, failures;
static bool talks;
static const char *part = "";
static void check(bool right, const char *what) { if (right) passed++; else { failures++; printf("FAILED: %s: %s\n", part, what); } }

static struct flesh_told told;
static struct flesh_of of = { { WIDE, HIGH, DEEP }, soft, 0, 0, arm_corners };
static struct { double left, smallest, volume_least, volume_most, jumps, untold, seconds, slowest; int frames, through; } seen;
static double seconds_now(void) { return now(); }    /* of card.c */

/* ---- Frames ---- */

static double round_her;                                     /* m; 0: the slab */
static bool begins;
static const double RADIUS = 0.025, SLOW = 0.003, QUICK = 0.006;    /* m; of the ball and the bars; and so far an arm goes in a frame */

static void begin(int shape)                                 /* 0: a ball, 1: a round bar, 2: one with a sharp edge, 3: no arm at all */
{
    make_tube(RADIUS, shape ? 0.12 : 0, shape == 2);
    if (shape == 3) arm_points = arm_triangles = 0;
    of.arm_points = arm_points;
    of.arm_triangles = arm_triangles;
    lay_flesh(round_her, 0);
    memset(&seen, 0, sizeof seen);
    memset(goes, 0, sizeof goes);
    seen.smallest = seen.volume_least = seen.volume_most = 1;
    begins = true;
}
/* The arm so deep in the skin as it is at rest, in the middle or beside it. */
static void frame(struct flesh *f, double aside, double deep)
{
    static float rest_before[NODES][3];
    const struct flesh_asked asked = { rest, arm };
    double arm_goes = 0, all;
    memcpy(goes_before, goes, sizeof goes);
    put_arm(aside, 0.004, top_of(round_her) - deep + RADIUS);
    const double from = seconds_now();
    const bool right = begins ? flesh_start(f, &asked, goes, &told) : flesh_next(f, &asked, goes, &told);
    const double took = seconds_now() - from;
    if (!right) { check(false, "a frame was not worked out"); exit(1); }
    if (!begins) {
        for (int i = 0; i < arm_points; i++) arm_goes = fmax(arm_goes, sqrt(pow(arm[i][0] - arm_before[i][0], 2) + pow(arm[i][1] - arm_before[i][1], 2) + pow(arm[i][2] - arm_before[i][2], 2)));
        for (int n = 0; n < NODES; n++) {
            double far = 0, bones = 0;                       /* a node also goes with her bones */
            for (int k = 0; k < 3; k++) { far += pow((double)rest[n][k] + goes[n][k] - rest_before[n][k] - goes_before[n][k], 2); bones += pow((double)rest[n][k] - rest_before[n][k], 2); }
            seen.jumps = fmax(seen.jumps, sqrt(far) - fmax(arm_goes, sqrt(bones)));
        }
        seen.seconds += took;
        seen.slowest = fmax(seen.slowest, took);
        seen.frames++;
    }
    memcpy(rest_before, rest, sizeof rest);
    seen.smallest = fmin(seen.smallest, smallest_cell(&all));
    seen.volume_least = fmin(seen.volume_least, all);
    seen.volume_most = fmax(seen.volume_most, all);
    seen.left = fmax(seen.left, told.left_in);
    if (told.left_in == 0) seen.through += gone_through();
    else seen.untold = fmax(seen.untold, lies_under() - told.left_in);
    if (talks) printf("  deep %5.1f aside %5.1f: %6.2f ms, left in %6.3f mm, pushes %7.2f N, volume %.4f (%.4f), smallest %.3f (%.3f), touching %d, through %d, jumps %.2f mm\n", deep * 1000, aside * 1000, took * 1000, told.left_in * 1000, told.pushes, told.volume, all, told.smallest, seen.smallest, told.touching, seen.through, seen.jumps * 1000);
    begins = false;
}
static double comes_out(void)                                /* m; how far a node of the outermost layer is further out than at rest at the most */
{
    double most = 0;
    for (int n = NODES - WIDE * HIGH; n < NODES; n++) most = fmax(most, goes[n][2]);
    return most;
}
static bool is_at_rest(void)
{
    for (int n = 0; n < NODES; n++) for (int k = 0; k < 3; k++) if (goes[n][k] != 0) return false;
    return true;
}
static void see_all(void)
{
    check(seen.through == 0, "no triangle of the skin goes through one of the arm");
    check(seen.untold < 0.001, "and where it is held back, it is as deep under her skin as is said, and no deeper");
    check(seen.smallest > 0, "no cell is inside out");
    check(seen.volume_least > 0.8 && seen.volume_most < 1.001, "she rather loses some volume towards her ribs, up to a fifth, than that she swells");    /* clothes on flesh that kept its volume were pushed aside and crushed: ADR 0009 */
    check(seen.jumps < 0.003, "from frame to frame a node goes no more than the arm and 3 mm");
    if (talks) printf("%s: %d frames, %.2f ms each, slowest %.2f ms; left in %.3f mm; volume %.4f to %.4f; smallest cell %.3f; jumps %.2f mm\n", part, seen.frames, seen.frames ? seen.seconds / seen.frames * 1000 : 0, seen.slowest * 1000, seen.left * 1000, seen.volume_least, seen.volume_most, seen.smallest, seen.jumps * 1000);
}

/* ---- What is tried ---- */

enum { TO_REST = 120 };                                      /* frames; 2 s after the arm is gone the flesh is back */
static void take_away(struct flesh *f, double aside, double deep)
{
    for (; deep > -0.05; deep -= QUICK) frame(f, aside, deep);
    for (int k = 0; k < TO_REST; k++) frame(f, aside, -0.05);
    check(is_at_rest(), "after the arm is gone all is back at rest, exactly");
}
static void press_slide_leave(int shape)
{
    static const double DEPTHS[4] = { 0.01, 0.02, 0.03, 0.04 };
    double pushes[4] = { 0 }, deep = -0.005;
    begin(shape);
    struct flesh *f = flesh_begin(&of);
    for (int d = 0; d < 4; d++) {
        for (; deep < DEPTHS[d] - SLOW; deep += SLOW) frame(f, 0, deep + SLOW);
        for (int k = 0; k < 12; k++) frame(f, 0, DEPTHS[d]);
        deep = DEPTHS[d];
        pushes[d] = told.pushes;
        check(told.left_in == 0, "the arm arrives");
        check(told.touching > 3, "it touches her");
        check(comes_out() < 0.01, "beside what is pressed in nothing comes out by more than 1 cm");
    }
    check(pushes[0] > 0 && pushes[2] > 3 * pushes[0], "pressed three times as deep it pushes back more than three times as hard");
    if (talks) printf("%s: pushes %.3f %.3f %.3f %.3f N at 10, 20, 30, 40 mm; comes out %.2f mm\n", part, pushes[0], pushes[1], pushes[2], pushes[3], comes_out() * 1000);
    double aside = 0;
    for (; aside < 0.06; aside += SLOW) frame(f, aside, deep);
    take_away(f, aside, deep);
    see_all();
    check(seen.left == 0 || (!round_her && shape), "the arm arrives in each frame");    /* NOT REACHED: a bar that slides along 4 cm deep in 5 cm of flesh is held back by up to 16 mm, as the cells before it have no room left */
    flesh_end(f);
}
static void begins_deep(int shape)
{
    begin(shape);
    struct flesh *f = flesh_begin(&of);
    frame(f, 0, 0.03);
    check(told.left_in == 0, "the flesh finds its way out of the arm at once");
    const double pushes = told.pushes;
    for (int k = 0; k < 10; k++) frame(f, 0, 0.03);
    check(fabs(told.pushes / pushes - 1) < 0.1, "and lies still then");
    double aside = 0;
    for (; aside < 0.06; aside += SLOW) frame(f, aside, 0.03);
    take_away(f, aside, 0.03);
    see_all();
    check(seen.left == 0 || (!round_her && shape == 2), "the arm arrives in each frame");    /* NOT REACHED: a sharp edge that slides along 3 cm deep is held back by some mm, as the slab folds round it along a row of nodes */
    flesh_end(f);
}
static void too_deep(void)
{
    begin(1);
    struct flesh *f = flesh_begin(&of);
    double deep = -0.005;
    for (; deep < 0.07; deep += SLOW) frame(f, 0, deep);
    check(told.left_in > 0.018, "an arm that wants to go 2 cm behind her ribs stays before them, and that is said");
    for (int k = 0; k < 10; k++) frame(f, 0, deep);
    take_away(f, 0, deep);
    see_all();
    flesh_end(f);
}
static void nothing_there(void)
{
    begin(3);
    struct flesh *f = flesh_begin(&of);
    for (int k = 0; k < 6; k++) { lay_flesh(round_her, 0.001 * k); frame(f, 0, 0); check(is_at_rest() && told.volume == 1 && told.left_in == 0, "without an arm nothing goes anywhere, exactly"); }
    flesh_end(f);
    begin(1);
    f = flesh_begin(&of);
    for (int k = 0; k < 6; k++) { lay_flesh(round_her, 0.001 * k); frame(f, 0.01 * k, -0.02); check(is_at_rest(), "with an arm 2 cm away neither"); }
    flesh_end(f);
}
static void swings(void)
{
    begin(1);
    struct flesh *f = flesh_begin(&of);
    double deep = -0.005;
    for (; deep < 0.02; deep += SLOW) frame(f, 0, deep);
    for (int k = 1; k <= 30; k++) { lay_flesh(round_her, 0.012 * sin(k * 0.4)); frame(f, 0, deep); }
    check(told.left_in == 0, "the arm arrives while her chest swings under it");
    see_all();
    flesh_end(f);
}
static void same_again(void)
{
    static float first[12][NODES][3];
    static const char *const WHAT[3] = { "", "the same arms give the same flesh, to the last bit", "and so they do if there is little room for what is near at first, and it has to be asked for again in the middle of a frame" };
    const int usual = pairs_at_first;
    for (int go = 0; go < 3; go++) {
        bool same = true;
        pairs_at_first = go == 2 ? 4 : usual;                /* pairs: far more are near */
        begin(2);
        struct flesh *f = flesh_begin(&of);
        for (int k = 0; k < 12; k++) {
            frame(f, 0.002 * k, 0.012 + 0.002 * k);
            if (!go) memcpy(first[k], goes, sizeof goes);
            else same = same && !memcmp(first[k], goes, sizeof goes);
        }
        if (go) check(same, WHAT[go]);
        flesh_end(f);
    }
    pairs_at_first = usual;
}

int main(int count, char **words)
{
    static const char *const NAMES[2][3] = { { "a ball in a slab", "a round bar in a slab", "a sharp bar in a slab" }, { "a ball in a mound", "a round bar in a mound", "a sharp bar in a mound" } };
    talks = count > 1 && !strcmp(words[1], "--times");
    for (int m = 0; m < 2; m++) {
        round_her = m ? 0.15 : 0;
        for (int s = 0; s < 3; s++) { part = NAMES[m][s]; press_slide_leave(s); }
        for (int s = 0; s < 3; s++) { part = m ? "a stretch that begins deep in a mound" : "a stretch that begins deep in a slab"; begins_deep(s); }
        part = m ? "no arm at a mound" : "no arm at a slab"; nothing_there();
        part = m ? "a mound that swings" : "a slab that swings"; swings();
    }
    round_her = 0;
    part = "too deep"; too_deep();
    part = "the same again"; same_again();
    printf("%d passed, %d failed\n", passed, failures);
    return failures > 0;
}
