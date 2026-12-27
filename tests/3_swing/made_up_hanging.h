/* made_up_hanging.h: made-up dancers on whom something hangs: a fringe, a tail of two pieces, a skirt of four strips, a bow that no settings name, and a ribbon in Moonlit.
 * In:     how a test has them dance
 * Out:    their files, with settings for what hangs; the lines of the dance's text; and where each piece ends in a result */
#pragma once
#ifndef OWN_FOLDER
#define OWN_FOLDER "hang"
#endif
#define PROGRAM "swing"
#ifndef EVEN_MORE_BONES
#define EVEN_MORE_BONES
#define EVEN_MORE_BUILT
#endif
#define MORE_BONES TAIL, TAIL_TIP, STRIPS, STRIP_TIPS = STRIPS + 4, BOW = STRIP_TIPS + 4, EVEN_MORE_BONES
/* All that hangs lies along the x of its bone, as in most of the real ones; but for the fringe, which is as the room. */
#define STRIP(name, x, z) { name, PELVIS, { x, 0.95, z }, AS_A_LEG }
#define STRIP_TIP(name, on, x, z) { name, STRIPS + on, { x, 0.7, z }, AS_A_LEG }
#define MORE_BUILT { "Ctr_Tail_01", HEAD, { 0, 1.5, -0.12 }, AS_A_LEG }, { "Ctr_Tail_02", TAIL, { 0, 1.25, -0.12 }, AS_A_LEG }, \
    STRIP("Ctr_F_Strip_01", 0, 0.13), STRIP("Ctr_L_Strip_01", -0.18, 0), STRIP("Ctr_B_Strip_01", 0, -0.13), STRIP("Ctr_R_Strip_01", 0.18, 0), \
    STRIP_TIP("Ctr_F_Strip_02", 0, 0, 0.13), STRIP_TIP("Ctr_L_Strip_02", 1, -0.18, 0), STRIP_TIP("Ctr_B_Strip_02", 2, 0, -0.13), STRIP_TIP("Ctr_R_Strip_02", 3, 0.18, 0), \
    { "Ctr_Bow_01", SPINE2, { 0, 1.3, -0.1 }, AS_THE_ROOM }, EVEN_MORE_BUILT
#include "../2_carry/run_carry.h"

static const double FRINGE = 0.2, TAIL_LONG = 0.25, STRIP_LONG = 0.25, THIGH_THICK = 0.07, STRIP_THICK = 0.01;    /* m, as the stored figure is built */

/* ---- The game's settings for it ---- */

struct line_of { int bone, count; double end[3]; };          /* so many bones from there on, each on the one before, and where the last ends */
static void put_line_of(int who, int from, int bone, int next, int bones, const double end[3], double thick, double furthest)    /* from: nodes before it; next: how many bones on the one that hangs on it is */
{
    for (int i = 0; i <= bones; i++) {
        int is_end = i == bones;
        double by_size = LARGER[who];
        put_node((uint32_t)(bone + (i - is_end) * next), i ? from + i - 1 : -1, (uint32_t)is_end,
                 (double[]){ is_end * end[0] * by_size, is_end * end[1] * by_size, is_end * end[2] * by_size, 0, 0, 1, thick * by_size, 1, 1, 0.1, 0.5, 0.2, 0.2, 0.2, furthest, 0.1 });
    }
}
static uint32_t (*more_settings)(int who, int moonlit, int put);
static uint32_t settings_for_all(int who, int moonlit, int put)
{
    static const double GOES[4] = { 1, 0.5, 0.5, 0.5 };
    double large = LARGER[who];
    if (put) {
        put_cloth("Her_Fringe_UI", 2, 0, 0, 0, GOES);
        put_line_of(who, 0, HAIR, 1, 1, (double[]){ 0, -FRINGE, 0 }, 0, 1.5);
        put_cloth("Her_Tail", 3, 0, 0, 0, GOES);
        put_line_of(who, 0, TAIL, 1, 2, (double[]){ -TAIL_LONG, 0, 0 }, 0, 1.5);
        put_cloth("Her_Skirt", 12, 2, 0, 0, GOES);
        for (int i = 0; i < 4; i++) put_line_of(who, 3 * i, STRIPS + i, STRIP_TIPS - STRIPS, 2, (double[]){ -STRIP_LONG, 0, 0 }, STRIP_THICK, 1.5);
        for (int side = 0; side <= RIGHT; side += RIGHT) { put_number(THIGH + side); put_floats(8, (double[]){ 0, 0, 0, THIGH_THICK * large, -0.4 * large, 0, 0, THIGH_THICK * large }); }
        if (moonlit) {
            put_cloth("Her_Ribbon", 2, 0, 0, 0, GOES);
            put_line_of(who, 0, RIBBON, 1, 1, (double[]){ 0, -FRINGE, 0 }, 0, 1.5);
        }
    }
    return 3 + (moonlit != 0) + (more_settings ? more_settings(who, moonlit, put) : 0);
}

/* ---- What the dance's text says of it ---- */

#define FRINGE_BACK 10
#define FRINGE_CALMED 0.3
#define HANGS_FRINGE "hangs Her_Fringe strand 10 0.3 0 0 0\n"
#define HANGS_ALL HANGS_FRINGE "hangs Her_Tail long 13 0.7 0.7 21 0\nhangs *_Skirt ring 15 0.95 0.3 21 0.012\nhangs Her_Ribbon* strand 30 0.95 1.5 21 0\nhangs-too Ctr_B?w_* *_Skirt\n"

static struct result as_it_was;
static const char *hangs_so = HANGS_ALL;                     /* the lines of each of them */
static void they_dance_so(int (*so)(int who, int moonlit, int b, int f, struct turn *own))
{
    danced = so;
    settings_of = settings_for_all;
    write_bodies();
    free_result(&as_it_was);
    as_it_was = read_result("movement", "6_characters_and_dance");
    for (int who = 0; who < THREE; who++) of_her[who] = hangs_so;
    write_text();
}

/* ---- What comes out ---- */

static struct place ends_at(const struct posed *p, int bone, struct place tip) { return sum(p->at[bone], turned_by(p->round[bone], by(tip, p->larger))); }
static double turned_from_standing(const struct result *r, int who, int outfit, int f, int bone)    /* degrees, as what it hangs on sees it */
{
    struct posed p = pose(r, who, outfit, f);
    struct turn t = then(undone(built[bone].turn), p.own[bone]);
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979;
}
static double turned_apart(const struct result *a, const struct result *b, int who, int outfit, int f, int bone)    /* degrees */
{
    struct posed p = pose(a, who, outfit, f), q = pose(b, who, outfit, f);
    struct turn t = then(undone(p.own[bone]), q.own[bone]);
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979;
}
static int same_dance(const struct result *a, const struct result *b, int who) { return same_bytes(a->dances[who][0], b->dances[who][0]) && same_bytes(a->dances[who][1], b->dances[who][1]); }
static int same_dances(const struct result *a, const struct result *b) { return same_dance(a, b, 0) && same_dance(a, b, 1) && same_dance(a, b, 2); }
/* Bit by bit, but for what hangs between two frames. */
static int else_as_it_was(const struct result *r, int who, int first, int last)
{
    static const int NUMBERS[] = { 3, 4, 3 };
    for (int outfit = 0; outfit < 2; outfit++) for (int b = ALL; b < MOONLIT_BONES; b++) for (uint32_t moves = 0; moves < 3; moves++) for (int f = 0; f < FRAMES; f++) {
        if (b >= HAIR && f >= first && f <= last) continue;
        const float *was = track_at(&as_it_was.dances[who][outfit], moves, b, f), *is = track_at(&r->dances[who][outfit], moves, b, f);
        if (!was != !is || (is && memcmp(was, is, NUMBERS[moves] * sizeof *is))) return 0;
    }
    return 1;
}
