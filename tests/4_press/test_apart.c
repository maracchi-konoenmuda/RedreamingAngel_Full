/* test_apart.c: presses arms with sharp edges, points and flat sides, and quick ones, into a small piece of made-up flesh, and looks after each step whether any went through; and what holds flesh back as it gives way.
 * In:     src/4_press/flesh.c and what it needs. All of it is worked out in C, where one can look at flesh and arms after each step; what decides is the same for the card
 * Out:    ends with 1 if anything is wrong. With --says it also says what it measured */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#include "../../src/shared/card.c"
void in_memory_asked_card(double seconds) { (void)seconds; }    /* in place of the memory of make.exe */
#include "../../src/shared/memory.c"
#include "../../src/4_press/flesh_lists.c"
#include "../../src/4_press/flesh.c"
#define MADE_UP_WIDE 14                                      /* nodes: soft in the middle, and little more than what fades to the edges */
#define MADE_UP_HIGH 12
#include "made_up_flesh.h"

static int passed, failures;
static bool says;
static const char *part = "";
static void check(bool right, const char *what) { if (right) passed++; else { failures++; printf("FAILED: %s: %s\n", part, what); } }

static struct flesh_of of = { { WIDE, HIGH, DEEP }, soft, 0, 0, arm_corners };

/* ---- What is to be seen after a step, in doubles ---- */

static struct point plus_by(struct point a, struct point b, double by) { return (struct point){ a.x + by * b.x, a.y + by * b.y, a.z + by * b.z }; }
static double between_edges(struct point a, struct point b, struct point c, struct point d)
{
    const struct point u = less(b, a), v = less(d, c), r = less(a, c);
    const double uu = dot(u, u), vv = dot(v, v), uv = dot(u, v), ur = dot(u, r), vr = dot(v, r), square = uu * vv - uv * uv;
    double s = square > 1e-9 * uu * vv ? fmin(fmax((uv * vr - ur * vv) / square, 0), 1) : 0;
    const double t = fmin(fmax((uv * s + vr) / vv, 0), 1);
    s = fmin(fmax((uv * t - ur) / uu, 0), 1);
    return length_of(less(plus_by(a, u, s), plus_by(c, v, t)));
}
static double off_triangle(struct point p, const struct point t[3])    /* straight above or below it, or else 1 m: its edges are looked at too */
{
    const struct point out = cross(less(t[1], t[0]), less(t[2], t[0]));
    for (int k = 0; k < 3; k++) if (dot(out, cross(less(t[(k + 1) % 3], t[k]), less(p, t[k]))) < 0) return 1;
    return fabs(dot(out, less(p, t[0]))) / length_of(out);
}
static struct point as_point(struct vecf a) { return (struct point){ a.x, a.y, a.z }; }
/* How near flesh and arm are for sure, m, and how many of their triangles go through each other. */
static double apart(const struct flesh *f, int *through)
{
    double least = 1;
    *through = 0;
    for (int s = 0; s < SKIN; s++) for (int a = 0; a < arm_triangles; a++) {
        struct point skin[3], is[3];
        double low[2][3], high[2][3], near_by = 1, nearest = 1;
        for (int k = 0; k < 3; k++) skin[k] = as_point(f->at.at[skin_corner(s, k)]), is[k] = as_point(f->at.arm_at[arm_corners[a][k]]);
        bounds_of(skin, low[0], high[0]), bounds_of(is, low[1], high[1]);
        for (int k = 0; k < 3; k++) near_by = fmin(near_by, fmin(high[0][k] - low[1][k], high[1][k] - low[0][k]));
        if (near_by < -0.002) continue;                      /* m; further than that nobody asks how near */
        bool crossed = false;
        for (int k = 0; k < 3; k++) {
            crossed |= pierces(is[k], is[(k + 1) % 3], skin) || pierces(skin[k], skin[(k + 1) % 3], is);
            nearest = fmin(nearest, fmin(off_triangle(is[k], skin), off_triangle(skin[k], is)));
            for (int l = 0; l < 3; l++) nearest = fmin(nearest, between_edges(is[k], is[(k + 1) % 3], skin[l], skin[(l + 1) % 3]));
        }
        *through += crossed;
        least = fmin(least, nearest);
    }
    return least;
}

/* ---- Step after step ---- */

static struct { int through, too_near, steps; double nearest, smallest, left; } seen;
static double round_her, swings;                             /* m; 0: a slab; and how far her bones push its middle aside */
static struct flesh *lies_before(double x, double y, double z)    /* the flesh at rest, and the arm there, outside, z over the skin */
{
    of.arm_points = arm_points, of.arm_triangles = arm_triangles;
    swings = 0;
    lay_flesh(round_her, 0);
    put_arm(x, y, top_of(round_her) + z);
    struct flesh *f = flesh_begin(&of);
    get_ready(f, (const struct vecf *)rest);
    set_all(f, rest, arm);
    see_who_presses(f, true);
    memset(&seen, 0, sizeof seen);
    seen.nearest = seen.smallest = 1;
    return f;
}
static double smallest_now(const struct flesh *f)            /* cell, against its size at rest */
{
    double all;
    memcpy(rest, f->at.rest, sizeof rest);                   /* in this step */
    for (int n = 0; n < NODES; n++) { const struct vecf by = vecf_less(f->at.at[n], f->at.rest[n]); goes[n][0] = by.x, goes[n][1] = by.y, goes[n][2] = by.z; }
    return smallest_cell(&all);
}
/* Flesh and the arm are to go there, its lowest point z above the skin at rest, in so many steps of a frame. */
static void goes_to(struct flesh *f, double x, double y, double z, int steps)
{
    static const double KEEPS = 0.0001, SURE = 0.9, ROUNDED = 3e-6;    /* m; so near they may come to each other in a step, but for rounding, or half as near as they were */
    int through;
    double was = apart(f, &through);
    lay_flesh(round_her, swings);
    put_arm(x, y, top_of(round_her) + z);
    frame_is(f, rest, arm);
    all_of(f, F_MOST, 0, 0.0027f);                           /* m; as far as an arm goes in a step at the most */
    for (int k = 0; k < steps; k++) {
        one_step(f, true, false, (k + 1.0f) / steps, DRAG * STEPS_LEAST / FRAME);
        const double is = apart(f, &through);
        seen.through += through;
        seen.too_near += is < SURE * fmin(KEEPS, was / 2) - ROUNDED;
        seen.nearest = fmin(seen.nearest, is);
        seen.steps++;
        was = is;
        seen.smallest = fmin(seen.smallest, smallest_now(f));
    }
    all_of(f, F_NO_COUNT, 0, 0);
    all_of(f, F_LEFT, 0, 0);
    seen.left = float_of(f->at.bits[BIT_LEFT]);
    all_of(f, F_WAS, 0, 0);
    all_of(f, F_ARM_WAS, 0, 0);
}
static double deepest(const struct flesh *f)                 /* m; of the outermost nodes, how far one is pressed in */
{
    double most = 0;
    for (int n = NODES - WIDE * HIGH; n < NODES; n++) most = fmax(most, f->at.rest[n].z - f->at.at[n].z);
    return most;
}
static void none_went_through(const struct flesh *f)
{
    if (says) printf("%s: %d steps, %d went through, %d came too near, nearest %.4f mm, smallest cell %.3f, left in %.2f mm, pressed in by %.1f mm\n", part, seen.steps, seen.through, seen.too_near, seen.nearest * 1000, seen.smallest, seen.left * 1000, deepest(f) * 1000);
    check(seen.through == 0, "after no step anything goes through anything");
    check(seen.too_near == 0, "and none comes nearer in a step than a tenth of a millimetre, or half as near as it was");
    check(seen.smallest > 0.05, "and no cell is turned inside out, or as good as flat");
}

/* ---- One kind of touch each ---- */

static const double ABOVE = 0.004, SLOW = 0.0025;            /* m; there an arm begins, over the skin; and so far it goes in a frame */
static const double TALL = 0.06;                             /* m; of a wedge: more than it goes in */

static void no_arm(void) { arm_points = arm_triangles = 0; }
static void goes_in(struct flesh *f, double x, double y, int frames) { for (int k = 1; k <= frames; k++) goes_to(f, x, y, ABOVE - SLOW * k, STEPS_LEAST); }
static void turned_over(void) { for (int i = 0; i < arm_points; i++) arm_shape[i][2] = (float)TALL - arm_shape[i][2]; }    /* the flat side of a wedge is below */
static void goes_in_slowly(const char *what, double x, double y, int frames)    /* what the arm has up to here */
{
    part = what;
    struct flesh *f = lies_before(x, y, ABOVE);
    goes_in(f, x, y, frames);
    none_went_through(f);
    check(seen.left == 0 && deepest(f) > SLOW * frames - 2 * ABOVE, "the arm gets there, and the flesh gives way to it");
    flesh_end(f);
}
static void one_kind_each(void)
{
    no_arm(), add_wedge(0.05, 0.02, TALL);                   /* two edges that cross are nearest */
    goes_in_slowly("a sharp edge between two rows of nodes", 0, 0, 12);
    no_arm(), add_wedge(0, 0.02, TALL);                      /* a corner of the arm and a triangle of her */
    goes_in_slowly("a spike in the middle of a triangle", 0.0017, -0.0017, 12);
    no_arm(), add_wedge(0.4, 0.4, TALL), turned_over();      /* a corner of hers and a triangle of the arm: its edges are all beside her, and the one between its two triangles too */
    round_her = 0.15;
    goes_in_slowly("a flat side, wider than she is, on a mound", 0.13, 0, 6);
    round_her = 0;
}

/* ---- Quick arms, each another way ---- */

static unsigned drawn_last;
static double by_lot(double least, double most)              /* the same ones each time */
{
    drawn_last = drawn_last * 1664525u + 1013904223u;
    return least + (most - least) * (drawn_last >> 8 & 0xffffff) / 16777216.0;
}
/* One to three spikes and edges, as fingers are, that turn and go up to 6 cm in a frame, while her bones push the flesh aside under them: nothing pushes flesh and arm apart quickly enough then, and only cutting each short does. */
static void some_quick_arms(void)
{
    static const unsigned LOTS[] = { 1, 5, 15, 17, 18, 21, 28, 30, 35 };    /* of 40 that were tried, in which without a part of the solver something went wrong: it is said in none of these otherwise */
    static float held[MOST_ARM][3];
    static char what[40];
    for (int lot = 0; lot < (int)(sizeof LOTS / sizeof *LOTS); lot++) {
        drawn_last = LOTS[lot] * 7919u + 13;
        by_lot(0, 1), by_lot(0, 1);
        no_arm();
        const int wedges = (int)by_lot(1, 4);
        for (int k = 0; k < wedges; k++) {
            const int first = arm_points;
            const double length = by_lot(0, 1) < 0.4 ? 0 : by_lot(0.01, 0.08), wide = by_lot(0.003, 0.02);
            add_wedge(length, wide, TALL);
            const double x = k ? by_lot(-0.03, 0.03) : 0, y = k ? by_lot(-0.03, 0.03) : 0, z = k ? by_lot(0, 0.01) : 0, leans = k ? by_lot(-0.6, 0.6) : 0;
            for (int i = first; i < arm_points; i++) arm_shape[i][0] += (float)(x + leans * arm_shape[i][2]), arm_shape[i][1] += (float)y, arm_shape[i][2] += (float)z;
        }
        memcpy(held, arm_shape, sizeof held);
        double x = by_lot(-0.02, 0.02), y = by_lot(-0.02, 0.02), round_y = 0, round_x = 0;    /* radians */
        struct flesh *f = lies_before(x, y, 0.034);
        for (int k = 0; k < 6; k++) {
            x += by_lot(-0.03, 0.03), y += by_lot(-0.03, 0.03);
            const double z = by_lot(-0.045, 0);
            round_y += by_lot(-0.5, 0.5), round_x += by_lot(-0.5, 0.5);
            for (int i = 0; i < arm_points; i++) {
                const double u = held[i][0], v = held[i][1], w = held[i][2], across = w * cos(round_y) - u * sin(round_y);
                arm_shape[i][0] = (float)(u * cos(round_y) + w * sin(round_y)), arm_shape[i][1] = (float)(v * cos(round_x) - across * sin(round_x)), arm_shape[i][2] = (float)(across * cos(round_x) + v * sin(round_x));
            }
            swings = by_lot(-0.015, 0.015);
            goes_to(f, x, y, k ? z : 0, k ? 6 : 12);
        }
        sprintf_s(what, sizeof what, "quick arms, lot %u", LOTS[lot]);
        part = what;
        none_went_through(f);
        flesh_end(f);
    }
}

/* ---- An arm for which there is no room ---- */

static void goes_back(void)
{
    static const int ASIDE = 12;                             /* frames */
    static const double ASIDE_BY = 0.004;                    /* m in each */
    part = "an edge that ploughs along her, 3 cm deep";
    no_arm(), add_wedge(0.05, 0.01, TALL);
    struct flesh *f = lies_before(-0.02, 0, ABOVE);
    goes_in(f, -0.02, 0, 12);
    for (int k = 1; k <= ASIDE; k++) goes_to(f, -0.02 + ASIDE_BY * k, 0, ABOVE - SLOW * 12, STEPS_LEAST);
    none_went_through(f);
    check(seen.left > 0.001 && seen.left < 0.4 * ASIDE * ASIDE_BY, "where there is no room it goes back a little, and so gets on along her; it does not stick at the first fold");
    flesh_end(f);
}
static void frame(struct flesh *f, double z, struct flesh_told *told)    /* one as press.exe has them */
{
    const struct flesh_asked asked = { rest, arm };
    put_arm(0, 0, top_of(0) + z);
    if (!flesh_next(f, &asked, goes, told)) { check(false, "a frame was not worked out"); exit(1); }
}
static struct flesh *lies_in_her(void)                       /* what the arm has up to here, at 26 mm; the next frame may follow */
{
    struct flesh *f = lies_before(0, 0, ABOVE);
    struct flesh_told told;
    for (int k = 0; k <= 12; k++) frame(f, ABOVE - SLOW * k, &told);
    check(told.left_in == 0 && told.touching > 3, "it lies in her");
    return f;
}
static void lets_go(void)
{
    enum { DOWN = 8, WAITS = 6 };                            /* frames */
    static const double BY = 0.02;                           /* m in each: at last the arm is to be 14 cm behind her ribs */
    struct flesh_told told = { 0 };
    part = "an arm that goes on behind her";
    no_arm(), add_wedge(0.05, 0.02, TALL);
    struct flesh *f = lies_in_her();
    double most = 0;
    for (int k = 1; k <= DOWN; k++) frame(f, -0.026 - BY * k, &told), most = fmax(most, deepest(f));
    for (int k = 0; k < WAITS; k++) frame(f, -0.026 - BY * DOWN, &told);
    if (says) printf("%s: pressed in by %.1f mm, and %.1f after that; left in %.1f mm, touching %d\n", part, most * 1000, deepest(f) * 1000, told.left_in * 1000, told.touching);
    check(told.touching == 0 && deepest(f) < most - 0.01, "once it is 5 cm further than she lets it, she lets go of it, and comes back");
    check(told.left_in > 0.05, "and it is said that it is in her");
    flesh_end(f);
}

/* ---- How flesh is ---- */

static void comes_back_softly(void)
{
    enum { UNTIL_REST = 12 };                                /* frames */
    struct flesh_told told;
    part = "an arm that is gone all at once";
    no_arm(), add_wedge(0.04, 0.05, TALL), turned_over();
    struct flesh *f = lies_in_her();
    frame(f, 0.3, &told);
    const double at_once = deepest(f);
    frame(f, 0.3, &told);
    const double then = deepest(f);
    for (int k = 0; k < UNTIL_REST; k++) frame(f, 0.3, &told);
    if (says) printf("%s: %.2f mm are left after a frame, %.2f after two\n", part, at_once * 1000, then * 1000);
    check(at_once > 0.0003 && then > 0.00003 && then < at_once, "she comes back slower and slower, and not to the last bit in one frame");
    bool rests = true;
    for (int n = 0; n < NODES; n++) for (int k = 0; k < 3; k++) rests = rests && goes[n][k] == 0;
    check(rests, "and then she is at rest");
    flesh_end(f);
}
static void swells_little(void)
{
    static const float LIFTS = 300, FIRMLY = 1, AS_FAR = 0.05f;    /* N; N/m: hardly gives in; m: so far it may go in a step */
    const int n = cage_node(CAGE, WIDE / 2, HIGH / 2, DEEP - 1);
    part = "what is drawn out of her by one spot of her skin";
    no_arm(), add_wedge(0.05, 0.02, TALL);
    struct flesh *f = lies_before(0, 0, 0.1);
    goes_to(f, 0, 0, 0.1, 1);
    all_of(f, F_MOST, 0, AS_FAR);
    for (int turn = 0; turn < 200; turn++) for (int c = 0; c < FLESH_COLOURS; c++) {
        add_to(f->at.pulls + PULL_SUMS * n + 2, LIFTS, WHOLE_OF_PULL);
        for (int k = 3; k < 6; k++) add_to(f->at.pulls + PULL_SUMS * n + k, FIRMLY, WHOLE_OF_STIFF);
        all_of(f, F_NODES, c, 0);
        for (int k = 0; k < PULL_SUMS; k++) f->at.pulls[PULL_SUMS * n + k] = 0;
    }
    double most = 0;
    for (int i = NODES - WIDE * HIGH; i < NODES; i++) most = fmax(most, (double)f->at.now[i].z - f->at.rest[i].z);
    if (says) printf("%s: %.2f mm\n", part, most * 1000);
    check(most > 0.005 && most < 0.01, "however hard it is drawn, it comes out by less than 1 cm");
    flesh_end(f);
}
/* A piece of flesh of 1 cm that is pushed over sideways, its floor held: its volume stays, so only what keeps its shape pushes back. */
static float pushes_back(float aside)
{
    const struct vecf a = { 0, 0, 0 }, b = { 0.01f, 0, 0 }, c = { 0, 0.01f, 0 }, d = { 0, 0, 0.01f };
    const struct cell_shape shape = cell_shape_of(a, b, c, d, 1);
    struct pulled p = { 0 };
    cell_pulls(&shape, a, b, c, (struct vecf){ aside, 0, d.z }, 3, &p);
    return -p.pull.x;
}
static void firmer_and_firmer(void)
{
    part = "a piece pushed over by 3 mm, and by 9";
    if (says) printf("%s: %.5f N and %.5f N\n", part, pushes_back(0.003f), pushes_back(0.009f));
    check(pushes_back(0.003f) > 0 && pushes_back(0.009f) > 3.5f * pushes_back(0.003f), "three times as far it pushes back clearly more than three times as hard, though it is no smaller");
}
static void little_room(void)
{
    static float with_room[NODES][3];
    part = "an arm that is near more than there is room for";
    no_arm(), add_wedge(0.05, 0.02, TALL);
    for (int go = 0; go < 2; go++) {
        if (go) pairs_at_first = 1;
        struct flesh *f = lies_in_her();
        if (go) check(f->at.pair_room > 1 && !memcmp(goes, with_room, sizeof goes), "it is looked for again with more room, and all comes out the same, to the last bit");
        memcpy(with_room, goes, sizeof goes);
        flesh_end(f);
    }
}

int main(int count, char **words)
{
    says = count > 1 && !strcmp(words[1], "--says");
    looked = true;                                           /* card.c is not asked, so all is worked out in C */
    one_kind_each();
    some_quick_arms();
    goes_back();
    lets_go();
    comes_back_softly();
    swells_little();
    firmer_and_firmer();
    little_room();
    printf("%d passed, %d failed\n", passed, failures);
    return failures > 0;
}
