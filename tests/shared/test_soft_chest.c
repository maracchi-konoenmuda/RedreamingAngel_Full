/* test_soft_chest.c: lays an arm on the chest of a made-up dancer, in all frames of a made-up dance at once, and sees whether her chest gives way as it should: the graphics card works it out if there is one, or C.
 * In:     src/shared/soft_chest.c and what it needs; build/card.dll if it was built, and a card if there is one
 * Out:    ends with 1 if anything is wrong. With --measures it also says what was measured */
#include <windows.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
#include "../../src/shared/soft_chest.c"
#include "../../src/shared/soft_solve.c"
#include "made_up_dancer.h"
#include <setjmp.h>

/* ---- Her dance: only her left arm moves, without any turn, so that it stays the tube that it was built as ---- */

enum { MOST_FRAMES = 2400, RATE = 60 };
static struct vector arm_at[MOST_FRAMES];                    /* m; of each frame, how far the arm is from where it was built */
static struct track arm_track = { { TRACK_POSITION, UPPER, 0 }, (const float *)arm_at };
static struct clip dance = { .rate = RATE, .track_count = 1, .tracks = &arm_track };

static const struct vector AWAY = { -0.3f, 0, 0.3f }, LAID = { 0.19f, 0.04f, 0.18f }, BESIDE = { -0.2f, 0.2f, 0.1f };    /* m; laid: the middle of the arm just touches her left breast */
static const float DEEPER = 0.03f, BEHIND_RIBS = 0.13f;      /* m; so much further in than that: into her, and behind where anything gives way */
static const double IS_OUT = 0.0005;                         /* m; less than that is not seen */

static struct vector on_her_by(float deeper) { return (struct vector){ LAID.x, LAID.y, LAID.z - deeper }; }
/* From one place to another in the frames from first to last, and there it stays until the next. */
static void goes_to(struct vector from, struct vector to, int first, int last, int until)
{
    for (int f = first; f < until; f++) arm_at[f] = mix_vectors(from, to, last > first ? fminf((float)(f - first) / (float)(last - first), 1) : 1);
}
static struct soft_goes *solve(const struct soft_chest *c, int frames, struct frames of)
{
    static struct vector keys[MOST_FRAMES];
    for (int f = 0; f < frames; f++) keys[f] = (struct vector){ bones[UPPER].built.position.x + arm_at[f].x, bones[UPPER].built.position.y + arm_at[f].y, bones[UPPER].built.position.z + arm_at[f].z };
    arm_track.keys = (const float *)keys, arm_track.head.keys = (uint32_t)frames;
    dance.frames = (uint32_t)frames, dance.length = (float)frames / RATE;
    return soft_chest_solve(c, &dance, of);
}
static struct soft_goes *solve_all(const struct soft_chest *c, int frames) { return solve(c, frames, (struct frames){ 0, frames - 1 }); }

/* ---- What is looked at ---- */

typedef float place[3];
static place *goes, *then, *before_then;
static int node_count, column_count;
static bool measures;

static bool at_frame(const struct soft_goes *g, double frame, float share, place *to)    /* to: all 0 if nothing gives way */
{
    pose_take(&her, &dance, frame / RATE, &pose);
    pose_place(&her, (struct spot){ 0 }, &pose);
    if (soft_chest_at(g, frame / RATE, share, pose.places, to)) return true;
    memset(to, 0, node_count * sizeof *to);
    return false;
}
/* How deep a place is in her left arm or its sleeve: tubes with ABOUT flat sides. arm: how far it is from where it was built. */
static double in_arm(struct vec at, struct vector arm)
{
    const double s = sqrt(0.5), x = -(at.x - arm.x) - 0.10, y = at.y - arm.y - 1.43, z = at.z - arm.z + 0.03, along = (x - y) * s, off = hypot((x + y) * s, z), flat = cos(PI / ABOUT);
    const double sleeve = ARM_STEP * SLEEVE_FROM - 0.02, thick = along > sleeve && along < sleeve + ARM_STEP * (SLEEVE_ALONG - 1) ? SLEEVE_THICK : ARM_THICK;
    return along < 0.09 || along > ARM_STEP * (ALONG - 1) - 0.02 ? 0 : fmax(thick * flat - off, 0);
}
/* How deep any spot of any drawn triangle of hers is in the arm, as the nodes go now. */
static double deepest(const struct soft_cage *cage, struct vector arm)
{
    enum { CUTS_OF_EDGE = 8 };
    static struct vec at[ON_TRUNK];
    double most = 0;
    for (uint32_t v = 0; v < ON_TRUNK; v++) at[v] = vec_is(on_her[v].position.x, on_her[v].position.y, on_her[v].position.z);
    for (int i = 0; i < cage->point_count; i++) {
        const struct soft_point *p = &cage->points[i];
        float shares[8];
        if (p->part || p->vertex >= ON_TRUNK) continue;
        corner_shares(p->on, shares);
        for (int k = 0; k < 8; k++) at[p->vertex] = plus_times(at[p->vertex], vec_of_floats(goes[corner_node(cage->size, p->cell, k)]), shares[k] * p->share);
    }
    for (uint32_t t = 0; t + 6 < her_patch.count; t += 3) for (int a = 0; a <= CUTS_OF_EDGE; a++) for (int b = 0; a + b <= CUTS_OF_EDGE; b++) {    /* the last two are the pendant's */
        const double share[3] = { (double)a / CUTS_OF_EDGE, (double)b / CUTS_OF_EDGE, (double)(CUTS_OF_EDGE - a - b) / CUTS_OF_EDGE };
        most = fmax(most, in_arm(spot_of_triangle(at[her_corners[t]], at[her_corners[t + 1]], at[her_corners[t + 2]], share), arm));
    }
    return most;
}
static double furthest(const place *a, const place *b)       /* b: NULL: from where they would be */
{
    double most = 0;
    for (int n = 0; n < node_count; n++) most = fmax(most, long_is(b ? minus(vec_of_floats(a[n]), vec_of_floats(b[n])) : vec_of_floats(a[n])));
    return most;
}
/* m; how much more or less a node goes in this frame than in the one before, at most. */
static double jolt_of(void)
{
    double most = 0;
    for (int n = 0; n < node_count; n++) most = fmax(most, long_is(minus(plus(vec_of_floats(goes[n]), vec_of_floats(before_then[n])), times(vec_of_floats(then[n]), 2))));
    return most;
}
static double may_go(const struct soft_cage *cage, int column)    /* m */
{
    const int outer = column + node_count - column_count;
    return fmin(0.93 * long_is(minus(vec_of_floats(cage->built[outer]), vec_of_floats(cage->built[column]))), 0.075 * cage->soft[column]);
}
/* How steep the sides of a dent are: the most that a column goes deeper than one beside it that could go further, for each m between them. */
static double steepest(const struct soft_cage *cage)
{
    const int outer = node_count - column_count, wide = cage->size.wide;
    double most = 0;
    for (int n = 0; n < column_count; n++) for (int up = 0; up < 2; up++) {
        const int beside = up ? n - wide : n - 1;
        if (up ? n < wide : n % wide == 0) continue;
        const double by = long_is(vec_of_floats(goes[n + outer])) - long_is(vec_of_floats(goes[beside + outer]));
        const int less = by > 0 ? beside : n;
        if (long_is(vec_of_floats(goes[less + outer])) > may_go(cage, less) - 0.0002) continue;
        most = fmax(most, fabs(by) / long_is(minus(vec_of_floats(cage->built[n + outer]), vec_of_floats(cage->built[beside + outer]))));
    }
    return most;
}
static int columns_that_go(double by)
{
    int count = 0;
    for (int n = node_count - column_count; n < node_count; n++) count += long_is(vec_of_floats(goes[n])) > by;
    return count;
}
static bool same(const struct soft_goes *a, int in_a, const struct soft_goes *b, int in_b)
{
    return !memcmp(&a->steps[(size_t)(in_a - a->of.first) * column_count], &b->steps[(size_t)(in_b - b->of.first) * column_count], column_count * sizeof *a->steps) && a->left[in_a - a->of.first] == b->left[in_b - b->of.first];
}
/* No column goes further than it may, and none that is not soft goes at all, nor any node on her ribs. */
static bool all_within(const struct soft_chest *c)
{
    const struct soft_cage *cage = &c->cage;
    const int outer = node_count - column_count;
    bool within = true;
    for (int n = 0; n < column_count; n++) {
        const double by = long_is(vec_of_floats(goes[n + outer]));
        within = within && !long_is(vec_of_floats(goes[n])) && by <= may_go(cage, n) + 1e-5 && (cage->soft[n] > 0 || !by);
    }
    return within;
}

/* ---- The tests ---- */

static void gives_way(const struct soft_chest *c, const char *which)
{
    enum { FRAMES = 110, COMES = 20, IS_THERE = 60, LEAVES_AT = 85 };
    goes_to(AWAY, AWAY, 0, 0, COMES), goes_to(on_her_by(-0.12f), on_her_by(DEEPER), COMES, IS_THERE, LEAVES_AT), goes_to(on_her_by(DEEPER), AWAY, LEAVES_AT, FRAMES - 1, FRAMES);
    struct soft_goes *g = solve_all(c, FRAMES);
    memset(goes, 0, node_count * sizeof *goes);
    const double before = deepest(&c->cage, arm_at[IS_THERE]);
    double left = 0, told = 0, step = 0, jolt = 0, most = 0;
    bool within = true;
    for (int f = 0; f < FRAMES; f++) {
        memcpy(before_then, then, node_count * sizeof *then), memcpy(then, goes, node_count * sizeof *then);
        at_frame(g, f, 1, goes);
        within = within && all_within(c), most = fmax(most, furthest(goes, NULL));
        if (f) step = fmax(step, furthest(goes, then));
        if (f > 1) jolt = fmax(jolt, jolt_of());
        if (f % 5 == 0 || f == IS_THERE) left = fmax(left, deepest(&c->cage, arm_at[f]));
        told = fmax(told, soft_still_in(g, f).deep);
    }
    if (measures) printf("%s: the arm is %.1f mm in her, and %.2f afterwards; it says %.2f; she gives way by up to %.1f mm, by %.2f in a frame\n", which, 1000 * before, 1000 * left, 1000 * told, 1000 * most, 1000 * step);
    else printf("%s\n", which);
    check(before > 0.8 * DEEPER, "the arm is in what is drawn of her before");
    check(left < IS_OUT && told < IS_OUT, "no spot of any drawn triangle is in the arm afterwards, in any frame, and it says so");
    check(most < 0.075 && within, "nothing goes further than it may, and what is not soft goes nowhere");
    check(step <= 0.007 + 1e-5, "nothing goes faster than 7 mm a frame");
    check(!at_frame(g, 0, 1, goes) && !g->any[0], "nothing gives way where no arm is near");

    at_frame(g, IS_THERE, 1, goes);
    check(jolt < 0.003, "nothing begins or ends to go at a stroke");
    check(columns_that_go(0.001) > 300 && columns_that_go(0.01) < 200, "the skin is drawn along far round the arm, and only under it deep");
    if (measures) printf("   a jolt of %.2f mm at most; %d columns go by more than 1 mm and %d by more than 1 cm, by up to %.2f m for each m more than those beside them\n", 1000 * jolt, columns_that_go(0.001), columns_that_go(0.01), steepest(&c->cage));
    const int outer = node_count - column_count;
    bool far_stays = true, evenly = true;
    for (int n = 0; n < column_count; n++) far_stays = far_stays && (c->cage.built[n + outer][0] < 0.08f || long_is(vec_of_floats(goes[n + outer])) < 0.001);
    check(far_stays, "and hardly at her other side");
    for (int n = 0; n < column_count; n++) for (int z = 1; z < c->cage.size.deep; z++) evenly = evenly && long_is(minus(vec_of_floats(goes[n + z * column_count]), times(vec_of_floats(goes[n + outer]), (double)z / (c->cage.size.deep - 1)))) < 1e-6;
    check(evenly, "a column goes down evenly, from her ribs outwards");
    soft_goes_end(g);

    goes_to(on_her_by(2 * DEEPER), on_her_by(2 * DEEPER), 0, 0, 1);
    g = solve_all(c, 1);
    at_frame(g, 0, 1, goes);
    if (measures) printf("   twice as deep: up to %.2f m for each m more than those beside them\n", steepest(&c->cage));
    check(furthest(goes, NULL) > 0.05 && steepest(&c->cage) < 1.02, "however deep an arm is, the sides of the dent are no steeper than 45 degrees");
    soft_goes_end(g);
}

/* An arm that comes quickly is met before it is there. */
static void comes_at_once(const struct soft_chest *c)
{
    enum { FRAMES = 60, IS_THERE = 30 };
    goes_to(AWAY, AWAY, 0, 0, IS_THERE), goes_to(AWAY, on_her_by(DEEPER), IS_THERE, IS_THERE, FRAMES);
    struct soft_goes *g = solve_all(c, FRAMES);
    double step = 0;
    at_frame(g, 0, 1, goes);
    for (int f = 1; f < FRAMES; f++) { memcpy(then, goes, node_count * sizeof *then); at_frame(g, f, 1, goes); step = fmax(step, furthest(goes, then)); }
    at_frame(g, IS_THERE, 1, goes);
    check(deepest(&c->cage, arm_at[IS_THERE]) < IS_OUT, "an arm that is there from one frame to the next is out of her in that very frame");
    check(step <= 0.007 + 1e-5 && step > 0.004, "and all the same nothing goes faster than 7 mm a frame");
    check(g->any[IS_THERE - 1] && !g->any[0], "as it begins before, but no earlier than it has to");
    soft_goes_end(g);
}

static void whichever_way_it_came(const struct soft_chest *c)
{
    enum { FRAMES = 90, IS_THERE = 30, MIDDLE = 58, LATER = 2000 };
    const struct vector there = on_her_by(DEEPER);
    goes_to(on_her_by(-0.1f), there, 0, IS_THERE, FRAMES);
    struct soft_goes *from_ahead = solve_all(c, FRAMES);
    goes_to(BESIDE, there, 0, IS_THERE, FRAMES);
    struct soft_goes *from_beside = solve_all(c, FRAMES), *few = solve(c, FRAMES, (struct frames){ MIDDLE - 3, FRAMES + 5 });
    goes_to(there, there, 0, 0, 1);
    struct soft_goes *alone = solve_all(c, 1);
    check(from_ahead->any[MIDDLE] && !same(from_ahead, IS_THERE - 4, from_beside, IS_THERE - 4), "an arm comes from ahead, and one from beside her");
    check(same(from_ahead, MIDDLE, from_beside, MIDDLE), "whichever way it came, she gives way the same once it lies still");
    check(same(from_ahead, MIDDLE, alone, 0), "and the same as if there were no other frame");
    check(same(from_beside, MIDDLE, few, MIDDLE) && soft_goes_frames(few).first == MIDDLE - 3 && soft_goes_frames(few).last == FRAMES - 1, "or if only some frames are asked for, and those that are not there are cut off");
    soft_goes_end(few), soft_goes_end(alone), soft_goes_end(from_ahead);

    goes_to(AWAY, BESIDE, 0, LATER, LATER), goes_to(BESIDE, there, LATER, LATER + IS_THERE, LATER + FRAMES);    /* a part of the frames ends between */
    struct soft_goes *later = solve_all(c, LATER + FRAMES);
    bool alike = true, others = true;
    for (int f = 14; f < FRAMES; f++) alike = alike && same(from_beside, f, later, LATER + f);    /* 14: up to then the first frames of a dance are evened with fewer */
    for (int f = 0; f < 1000; f++) others = others && !later->any[f];
    check(alike && others, "it does not matter where in a long dance that is");
    soft_goes_end(from_beside), soft_goes_end(later);
}

static void behind_her_ribs(const struct soft_chest *c)
{
    enum { FRAMES = 2100, THERE = 2047, UNTIL = 2060 };      /* on both sides of where a part of the frames ends */
    goes_to(AWAY, AWAY, 0, 0, FRAMES), goes_to(AWAY, on_her_by(BEHIND_RIBS), THERE, THERE, UNTIL);
    struct soft_goes *g = solve_all(c, FRAMES);
    float least = 1, others = 0;
    bool its = true;
    for (int f = 0; f < FRAMES; f++) {
        const struct soft_still s = soft_still_in(g, f);
        if (f < THERE || f >= UNTIL) { others = fmaxf(others, s.deep), its = its && !s.bone; continue; }
        least = fminf(least, s.deep), its = its && s.bone && (!strcmp(s.bone, "Bip001 L UpperArm") || !strcmp(s.bone, "Bip001 L Forearm") || !strcmp(s.bone, "Ctr_L_Sleeve_01"));
    }
    at_frame(g, THERE + 3, 1, goes);
    if (measures) printf("behind her ribs: it says that the arm is %.1f mm in her, by %s\n", 1000 * least, soft_still_in(g, THERE).bone);
    check(least > 0.03f && !others, "an arm that lies behind her ribs is told, in each of its frames and in no other");
    check(its, "with the bone of that arm");
    check(all_within(c), "and even then nothing goes further than it may");
    check(!soft_still_in(g, -1).bone && !soft_still_in(g, FRAMES).bone, "of a frame that is not there nothing is told");
    soft_goes_end(g);
    g = solve(c, FRAMES, (struct frames){ THERE + 2, THERE + 4 });
    check(soft_still_in(g, THERE + 4).deep > 0.03f && soft_still_in(g, THERE + 4).bone && !soft_still_in(g, THERE).bone && !soft_still_in(g, 1).bone, "if only some frames are asked for it is told of those, by the dance's own numbers");
    soft_goes_end(g);
}

static void between_two_frames(const struct soft_chest *c)
{
    enum { FRAMES = 40, AT = 12 };
    const float next = 0.25f;
    place *is = room_for(node_count, sizeof *is), *after = room_for(node_count, sizeof *after);
    goes_to(on_her_by(-0.02f), on_her_by(DEEPER), 0, FRAMES - 1, FRAMES);
    struct soft_goes *g = solve_all(c, FRAMES);
    at_frame(g, AT, 1, goes), at_frame(g, AT + 1, 1, after), at_frame(g, AT + next, 1, is);
    double off = 0, less = 0;
    for (int n = 0; n < node_count; n++) for (int k = 0; k < 3; k++) off = fmax(off, fabs(is[n][k] - ((1 - next) * goes[n][k] + next * after[n][k])));
    check(furthest(goes, after) > 0.0005 && off < 2e-6, "between two frames it is in between");
    at_frame(g, AT, 0.5f, is);
    for (int n = 0; n < node_count; n++) for (int k = 0; k < 3; k++) less = fmax(less, fabs(is[n][k] - 0.5 * goes[n][k]));
    check(furthest(goes, NULL) > 0.002 && less < 2e-6 && !at_frame(g, AT, 0, is), "and as she is in her dance by half only, it is half as much, and nothing if she is not in it");
    at_frame(g, FRAMES - 1, 1, goes), at_frame(g, FRAMES + 100, 1, is);
    check(furthest(is, NULL) > 0.002 && !furthest(is, goes), "beyond the end of the dance she stays as she is there");
    soft_goes_end(g);
    g = solve(c, FRAMES, (struct frames){ FRAMES, FRAMES + 10 });
    check(!at_frame(g, AT, 1, is) && soft_goes_frames(g).last < soft_goes_frames(g).first, "and if no frame is asked for nothing gives way");
    soft_goes_end(g);
    free(is), free(after);
}

/* She holds still and breathes: the arm goes to and fro by a millimetre, at many places, and where it presses hardly more may go. */
static void only_breathes(const struct soft_chest *c)
{
    enum { PLACES = 40, EACH = 60, AWAY_BY = 12, ACROSS = 8 };    /* frames; a second at each place, and over a fifth of one it is looked at what goes */
    static const float BREATH = 0.0005f;                     /* m each way */
    double most = 0;
    for (int p = 0; p < PLACES; p++) for (int f = 0; f < EACH; f++) {
        const struct vector lies = on_her_by(DEEPER * (0.5f + 0.25f * (float)(p % 5)));
        const float breath = BREATH * sinf((float)f * 2 * (float)PI / EACH);
        arm_at[p * EACH + f] = (struct vector){ lies.x + 0.006f * (float)(p % ACROSS) + breath, lies.y + 0.009f * (float)(p / ACROSS) + breath, lies.z + breath };
    }
    struct soft_goes *g = solve_all(c, PLACES * EACH);
    for (int p = 0; p < PLACES; p++) for (int f = AWAY_BY; f + 2 * AWAY_BY < EACH; f += 4) {    /* not where it comes from one place to the next */
        at_frame(g, p * EACH + f, 1, goes), at_frame(g, p * EACH + f + AWAY_BY, 1, then);
        most = fmax(most, furthest(goes, then));
    }
    if (measures) printf("the arm breathes by %.1f mm: her chest goes by up to %.2f mm in %d frames\n", 2000 * BREATH, 1000 * most, AWAY_BY);
    check(furthest(goes, NULL) > 0.02 && most < 0.003, "while the arm only breathes her chest holds still");
    soft_goes_end(g);
}

/* The card gives no answer: it is said once, and all cores do it. */
static int asked;
static bool fails(const struct soft_at *s) { (void)s; asked++; return false; }
static const char *is_lost(void) { return "the card is lost, as this test has it"; }
static void if_the_card_fails(const struct soft_chest *c)
{
    static const struct card_asks LOST = { .went_wrong = is_lost, .chest_solve = fails };
    enum { FRAMES = 40, IS_THERE = 25 };
    goes_to(AWAY, AWAY, 0, 0, 3), goes_to(on_her_by(-0.12f), on_her_by(DEEPER), 3, IS_THERE, FRAMES);
    card();
    library_asks = &LOST;
    struct soft_goes *g = solve_all(c, FRAMES);
    at_frame(g, IS_THERE, 1, goes);
    check(asked == 1 && !card(), "a card that fails is not asked again");
    check(deepest(&c->cage, arm_at[IS_THERE]) < IS_OUT && all_within(c) && furthest(goes, NULL) > 0.01 && soft_still_in(g, IS_THERE).deep < IS_OUT, "and the arm is out of her all the same");
    soft_goes_end(g);
    goes_to(on_her_by(BEHIND_RIBS), on_her_by(BEHIND_RIBS), 0, 0, 1);
    g = solve_all(c, 1);
    check(soft_still_in(g, 0).deep > 0.03f && soft_still_in(g, 0).bone && asked == 1, "one behind her ribs is told there too");
    soft_goes_end(g);
}
static jmp_buf comes_back;
static void it_ends(void) { longjmp(comes_back, 1); }
static void if_there_is_no_memory(const struct soft_chest *c)
{
    static struct track still = { { TRACK_POSITION, UPPER, 1 }, (const float *)&AWAY };
    const struct clip endless = { .rate = RATE, .frames = INT_MAX - 1, .length = 1, .track_count = 1, .tracks = &still };    /* a year of dance: no computer has room for all of its frames */
    check(!soft_chest_solve(c, &endless, (struct frames){ 0, INT_MAX - 2 }), "if there is no memory for so many frames it says so, and the program goes on");
    struct soft_at s = c->at;
    s.frames = INT_MAX - 1;
    check(!solve_in_c(s), "and so do all cores, if it is only there that it lacks");
    memory_ends_by(it_ends);
    if (!setjmp(comes_back)) { room_for(SIZE_MAX / 2, 1); check(false, "there is no such room"); }
    else check(true, "what cannot go on without memory ends as the program wants it to");
    memory_ends_by(NULL);
}

/* Triangles of some 3 cm, which go straight across a dent: only each fourth point of her is a corner. And arms of so many that a team of the card has to look at them in several turns, as in the files of the game:
 * the upper half of an arm comes in the first of these and the lower one in a later one, and between them the last triangle of its hand again and again. So whatever a turn loses is missed. */
static void draw_her_coarsely(void)
{
    enum { EACH = 4 };
    uint32_t *to = her_corners;
    for (int l = 0; l < SKINS; l++) for (int y = EACH; y < UP; y += EACH) for (int x = EACH; x < ROUND; x += EACH) {
        const uint32_t i = (uint32_t)((l * UP + y) * ROUND + x);
        corners(&to, i - EACH * (ROUND + 1), i - EACH, i - EACH * ROUND, i);
    }
    corners(&to, ON_TRUNK, ON_TRUNK + 1, ON_TRUNK + 2, ON_TRUNK + 3);
    her_part.indices = her_patch.count = (uint32_t)(to - her_corners);

    enum { OF_TEAM = 256 * SOFT_RUN, BETWEEN = 2 * OF_TEAM };    /* triangles: so many a team looks at in a turn, a run for each of its threads; and so many come between */
    static uint32_t many[3 * BETWEEN + sizeof arm_corners / sizeof *arm_corners];
    const uint32_t all = arm_patch.count, before = all / 3 / 2 * 3;
    memcpy(many, arm_corners, before * sizeof *many);
    for (uint32_t i = 0; i < 3 * BETWEEN; i++) many[before + i] = arm_corners[all - 3 + i % 3];
    memcpy(many + before + 3 * BETWEEN, arm_corners + before, (all - before) * sizeof *many);
    parts[1].indices = parts[2].indices = many;
    arm_part.indices = arm_patch.count = all + 3 * BETWEEN;
}

int main(int count, char **word)
{
    measures = count > 1 && !strcmp(word[1], "--measures");
    make_her();
    struct soft_chest *c = soft_chest_begin(&her);
    check(c != NULL, "her chest gives way");
    if (!c) return 1;
    node_count = cage_nodes(c->cage.size), column_count = c->at.columns;
    goes = room_for(node_count, sizeof *goes), then = room_for(node_count, sizeof *then), before_then = room_for(node_count, sizeof *then);
    check(soft_chest_cage(c)->trunk == SPINE && c->at.hers > 0 && c->at.arm_triangles > 0, "as her spine sees it");
    gives_way(c, "her as she is drawn");
    comes_at_once(c);
    whichever_way_it_came(c);
    behind_her_ribs(c);
    between_two_frames(c);
    only_breathes(c);
    if_there_is_no_memory(c);
    soft_chest_end(c);

    draw_her_coarsely();
    c = soft_chest_begin(&her);
    node_count = cage_nodes(c->cage.size), column_count = c->at.columns;
    goes = realloc(goes, node_count * sizeof *goes), then = realloc(then, node_count * sizeof *then), before_then = realloc(before_then, node_count * sizeof *then);
    gives_way(c, "her in triangles of 3 cm");
    if_the_card_fails(c);
    soft_chest_end(c);
    strcpy(bones[LEFT_INNER].name, "Skn_L_Other_01"), strcpy(bones[LEFT_OUTER].name, "Skn_L_Other_04"), strcpy(bones[RIGHT_INNER].name, "Skn_R_Other_01");
    check(!soft_chest_begin(&her), "who has no such chest gives way nowhere");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
