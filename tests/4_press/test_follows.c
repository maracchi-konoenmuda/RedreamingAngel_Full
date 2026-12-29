/* test_follows.c: has an arm come up into made-up flesh from behind, as one does that swings through a corner of her within a frame, and looks whether the flesh is freed from it; and whether it is left alone as long as nothing is stuck.
 * In:     src/4_press/follows.c and what it needs, build/card.dll
 * Out:    what was wrong; ends with 1 if anything was */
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
#include "../../src/4_press/follows.c"
#include "made_up_flesh.h"

static const double RADIUS = 0.025, BEHIND = 0.13, IN_HER = 0.02, COMES_BY = 0.004;    /* m; of the arm, a round bar; so deep all of it lies behind her ribs; so deep she can hold it; and so much deeper it comes in a frame */
enum { STAYS_BEHIND = 3, FREED_WITHIN = SELDOM, WATCHED = 10 };    /* frames */

static int passed, failures;
static void check(bool right, const char *what) { if (right) passed++; else { failures++; printf("FAILED: %s\n", what); } }

static struct flesh_told told;
static struct flesh_of of = { { WIDE, HIGH, DEEP }, soft, 0, 0, arm_corners };

static bool frame(struct follows *f, struct flesh *alone, double deep)    /* alone: instead of f, flesh that nothing looks after. Returns whether the arm is stuck */
{
    const struct flesh_asked asked = { rest, arm };
    put_arm(0, 0.004, top_of(0) - deep + RADIUS);
    if (!(f ? follows_next(f, &asked, goes, &told) : flesh_next(alone, &asked, goes, &told))) { check(false, "a frame was not worked out"); exit(1); }
    return told.left_in > STUCK;
}
static void comes_from_behind(void)
{
    bool stuck = true;
    struct flesh *alone = flesh_begin(&of);
    for (int k = 0; k < STAYS_BEHIND; k++) frame(NULL, alone, BEHIND);
    for (int k = 0; k < FREED_WITHIN; k++) stuck = frame(NULL, alone, IN_HER) && stuck;
    check(stuck, "flesh that nothing looks after stays before an arm that has come from behind it, for a fifth of a second and more");    /* if not, the rest of this shows nothing */
    flesh_end(alone);

    struct follows *f = follows_begin(&of);
    int freed = 0;
    for (int k = 0; k < STAYS_BEHIND; k++) frame(f, NULL, BEHIND);
    while (freed < FREED_WITHIN && frame(f, NULL, IN_HER)) freed++;
    const int times = follows_afresh(f);
    check(freed < FREED_WITHIN && times > 0, "with a fresh beginning it is freed from it");
    check(told.volume > 0.8f && told.smallest > 0 && told.touching > 3 && gone_through() == 0, "and is pressed in by it, not crumpled, and nothing goes through anything");
    for (int k = 0; k < WATCHED; k++) stuck = frame(f, NULL, IN_HER);
    check(!stuck && follows_afresh(f) == times, "from there it goes on without another");
    follows_end(f);
}
static void nothing_is_stuck(void)
{
    static float of_that[NODES][3];
    struct flesh *alone = flesh_begin(&of);
    struct follows *f = follows_begin(&of);
    bool same = true, stuck = false;
    for (double deep = -COMES_BY; deep < IN_HER; deep += COMES_BY) {
        stuck = frame(NULL, alone, deep) || stuck;
        memcpy(of_that, goes, sizeof goes);
        stuck = frame(f, NULL, deep) || stuck;
        same = same && !memcmp(of_that, goes, sizeof goes);
    }
    check(!stuck && told.touching > 3, "an arm that comes slowly from outside is held off her all the way");
    check(same && !follows_afresh(f), "and then all is as if nothing looked after it, to the last bit");
    flesh_end(alone), follows_end(f), follows_end(NULL);
}

int main(void)
{
    make_tube(RADIUS, 0.12, false);
    of.arm_points = arm_points, of.arm_triangles = arm_triangles;
    lay_flesh(0, 0);
    comes_from_behind();
    nothing_is_stuck();
    printf("%d passed, %d failed\n", passed, failures);
    return failures > 0;
}
