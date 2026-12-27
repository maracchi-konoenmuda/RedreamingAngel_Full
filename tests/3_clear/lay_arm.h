/* lay_arm.h: made-up dancers with a skirt that swings and sleeves on their arms, one arm of one of them laid somewhere for a while.
 * In:     whose arm, which way its two halves go, and from when until when; MORE_WORN: what else they wear
 * Out:    their files, and what was in them before anything is cleared */
#pragma once
#ifndef MORE_WORN
#define MORE_WORN
#endif
#define MORE_PARTS { "Long skirt", SKIRT, 0 }, { "Left sleeve", FOREARM, 0 }, { "Left glove", HAND, 0 }, { "Right sleeve", FOREARM + RIGHT, 0 }, { "Right glove", HAND + RIGHT, 0 }, MORE_WORN
#include "../2_carry/run_carry.h"

/* ---- What they wear ---- */

enum { LONG_SKIRT = FACE + 1, SLEEVES };                     /* of PARTS; a sleeve and a glove for each side */
static const double SKIRT_WIDE = 0.22, SKIRT_FROM = 0.6, SKIRT_TO = 1.2;    /* m, as the stored figure is built: a tube round the upright line through her hips */

static void hang_clothes(void)
{
    struct hung *skirt = &PARTS[LONG_SKIRT];
    for (double y = SKIRT_FROM; y < SKIRT_TO + 0.001; y += 0.02) for (int way = 0; way < 36; way++) {
        double round = way * 3.14159265358979 / 18;
        skirt->at[skirt->count++] = (struct place){ SKIRT_WIDE * sin(round), y, SKIRT_WIDE * cos(round) };
    }
    for (int i = 0; i < 4; i++) {                            /* tubes round forearm and hand */
        struct hung *part = &PARTS[SLEEVES + i];
        struct place along = { i < 2 ? -0.8 : 0.8, -0.6, 0 }, across = { along.y, -along.x, 0 }, from = BODY[i % 2 ? HAND : FOREARM].at;
        if (i > 1) from.x = -from.x;
        for (int k = 0; k < 15; k++) for (int way = 0; way < 7; way++) {
            double round = way * 2 * 3.14159265358979 / 7, wide = i % 2 ? 0.02 : 0.03;
            struct place on = sum(from, by(along, k * (i % 2 ? 0.1 : 0.24) / 14));
            part->at[part->count++] = sum(on, sum(by(across, wide * cos(round)), (struct place){ 0, 0, wide * sin(round) }));
        }
    }
}

/* ---- How they dance: one arm of one of them is laid somewhere for a while ---- */

struct lies { struct place upper, fore; };                   /* which way the two halves of a left arm go; the right one is its mirror picture */
static const struct lies AWAY = { { -0.8, -0.6, 0 }, { -0.75, -0.5, 0.43 } }, HANGING = { { 0.15, -0.98, 0.1 }, { 0.1, -0.97, 0.2 } }, AT_HER_HIP = { { -0.25, -0.95, 0.05 }, { 0.05, -0.97, 0.2 } }, BEFORE_HER = { { -0.12, -0.94, 0.3 }, { 0.25, -0.05, 0.95 } };
static struct { int who, right; struct lies lies; int from, until; } laid;    /* until: 0 if it is there all the time and never moves */
static double further_in_moonlit = 1;                        /* degrees; in Moonlit her left arm goes further in, as with some of the real ones */
enum { TAKES = 40 };                                         /* frames, to come and to go */

static struct lies arm_at(int f)
{
    double there = laid.until ? from_to(f, laid.from, laid.from + TAKES) - from_to(f, laid.until - TAKES, laid.until) : 1;
    struct lies l = { between(one_long(AWAY.upper), one_long(laid.lies.upper), there), between(one_long(AWAY.fore), one_long(laid.lies.fore), there) };
    /* While it is away the elbow bends and stretches by itself, so that a small bone at it can be seen to go with it and not with the shoulder. */
    if (laid.until) l.fore = turned_by(round_about(square_to(l.upper, l.fore), 12 * sin(0.11 * f)), l.fore);
    if (laid.right) { l.upper.x = -l.upper.x; l.fore.x = -l.fore.x; }
    return l;
}
static int lay_arm(int who, int moonlit, int b, int f, struct turn *own)
{
    int right = b >= OF_LEFT;
    if (who != laid.who || right != laid.right || (b != UPPER_ARM + right * RIGHT && b != FOREARM + right * RIGHT)) return 0;
    struct lies l = arm_at(f);
    struct place hinge = one_long(square_to(l.upper, l.fore)), x = by(l.upper, -1), fore_x = by(l.fore, -1);
    struct turn upper = to_axes(x, square_to(hinge, x), hinge), fore = to_axes(fore_x, square_to(hinge, fore_x), hinge);
    *own = b >= FOREARM + right * RIGHT ? then(undone(upper), fore) : moonlit ? then(round_about((struct place){ 0, 0, 1 }, further_in_moonlit), upper) : upper;
    return laid.until ? MOVES : STANDS_OTHERWISE;
}
static const double ELBOW_GOES = 0.02;                       /* m for each radian by which the elbow is bent */
static double bends_by(struct lies l) { return ELBOW_GOES * degrees_between(l.upper, l.fore) * 3.14159265358979 / 180; }
static double small_bone(int who, int moonlit, int f, int right) { return who == laid.who && right == laid.right && !moonlit ? bends_by(arm_at(f)) : 0; }

static struct result as_it_was;
static void write_all(int who, const char *text)            /* text: more lines on her */
{
    write_bodies();
    free_result(&as_it_was);
    as_it_was = read_result("movement", "6_characters_and_dance");
    of_her[who] = text;
    write_text();
    of_her[who] = "";
}
static void they_dance_so(int who, int right, struct lies lies, int from, int until, const char *text)
{
    laid.who = who; laid.right = right; laid.lies = lies; laid.from = from; laid.until = until;
    danced = lay_arm;
    elbow_goes = small_bone;
    write_all(who, text);
}

static double turned_between(const float *a, const float *b)    /* degrees */
{
    struct turn t = then((struct turn){ a[0], a[1], a[2], a[3] }, undone((struct turn){ b[0], b[1], b[2], b[3] }));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979;
}
static int same_dance(const struct result *a, const struct result *b, int who) { return same_bytes(a->dances[who][0], b->dances[who][0]) && same_bytes(a->dances[who][1], b->dances[who][1]); }
static int same_dances(const struct result *a, const struct result *b) { return same_dance(a, b, 0) && same_dance(a, b, 1) && same_dance(a, b, 2); }
