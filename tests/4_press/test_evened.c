/* test_evened.c: has an arm come and go at once in the chest of a made-up dancer, and flesh that trembles and leaps, and looks at how that goes on over time once it is evened.
 * In:     src/4_press/evened.c, and the dancer and the arm of made_up_arm.h
 * Out:    what was wrong; ends with 1 if anything was */
#include "../../src/4_press/evened.c"
#include "made_up_arm.h"

enum { MOST_FRAMES = 90 };
static place *given[MOST_FRAMES];                            /* what came out for each frame */
static struct drawn_told said[MOST_FRAMES];

typedef float in_frame(int frame);                           /* m */
/* Lays the arm, moves all that can move inwards or outwards by so much, and evens that; what is no number: nothing gives way in that frame. Returns how many frames came out, each in its place. */
static int all_evened(int frames, in_frame *deep, in_frame *moves)
{
    struct evened *e = evened_begin(&cage);
    int out = 0;
    for (int f = 0; f < frames; f++) {
        const float by = moves ? moves(f) : 0;
        lay_arm(deep(f));
        for (int n = 0; n < node_count; n++) for (int k = 0; k < 3; k++) goes[n][k] = k == 2 && n >= column_count && !isnan(by) ? by * cage.flesh.soft[n] : 0;
        evened_take(e, pose.places, rest, arms, (moves && !isnan(by)) || deep(f) > 0 ? goes : NULL);
        if (f == frames - 1) evened_over(e);
        while (evened_give(e, goes, &said[out])) { if (!given[out]) given[out] = room_for(node_count, sizeof *given[out]); memcpy(given[out++], goes, node_count * sizeof *goes); }
    }
    evened_free(e);
    return out;
}
static float farthest_step(int frames, bool of_steps)        /* that a node goes from one frame to the next; or by which such a step differs from the one before */
{
    float most = 0;
    for (int f = of_steps ? 2 : 1; f < frames; f++) for (int n = 0; n < node_count; n++) {
        struct vecf step = vecf_less(vecf_is(given[f][n][0], given[f][n][1], given[f][n][2]), vecf_is(given[f - 1][n][0], given[f - 1][n][1], given[f - 1][n][2]));
        if (of_steps) step = vecf_less(step, vecf_less(vecf_is(given[f - 1][n][0], given[f - 1][n][1], given[f - 1][n][2]), vecf_is(given[f - 2][n][0], given[f - 2][n][1], given[f - 2][n][2])));
        most = fmaxf(most, vecf_long(step));
    }
    return most;
}
static float farthest_of(int frame) { float most = 0; for (int n = 0; n < node_count; n++) most = fmaxf(most, vecf_long(vecf_is(given[frame][n][0], given[frame][n][1], given[frame][n][2]))); return most; }

/* ---- The tests ---- */

enum { COMES = 30, GOES = 60 };
static const float DEEP = 0.012f, NOWHERE = -3, SOFT_STEP = 0.0015f;    /* m; the last: so little may a step differ from the one before it, or it is seen as a jolt */
static float in_her_at_once(int f) { return f >= COMES && f < GOES ? DEEP : NOWHERE; }
static float nowhere(int f) { (void)f; return NOWHERE; }

static void comes_softly(void)
{
    check(all_evened(MOST_FRAMES, in_her_at_once, NULL) == MOST_FRAMES, "as many frames come out as went in");
    double deepest = 0;
    for (int f = COMES; f < GOES; f++) { memcpy(goes, given[f], node_count * sizeof *goes); deepest = fmax(deepest, deepest_drawn(DEEP)); }
    check(deepest < IS_OUT, "an arm that is there from one frame to the next is in what is drawn of her in none of them");
    check(farthest_step(MOST_FRAMES, true) < SOFT_STEP, "but her flesh begins to give way before it comes, and does not jolt, nor when it is gone");
    check(!farthest_of(COMES - 2 * AROUND - 1) && !farthest_of(GOES + 2 * AROUND) && farthest_of(COMES - AROUND) > 0, "a moment before, and no earlier; and a moment later nothing is left of it");
    check(said[COMES].point >= 0 || said[COMES].deep < IS_OUT, "and it says how deep the arm still is");
    if (deepest >= IS_OUT || farthest_step(MOST_FRAMES, true) >= SOFT_STEP) printf("   %.2f mm deep, steps differ by %.2f mm\n", deepest * 1000, farthest_step(MOST_FRAMES, true) * 1000);
}
static float trembles(int f) { return f % 2 ? 0.003f : -0.003f; }
static float leaps(int f) { return f < COMES ? 0 : -0.012f; }
static float goes_on(int f) { return -0.0003f * (float)f; }
static float lets_go(int f) { return f < GOES ? -0.009f : NAN; }
static int softest(void) { int most = 0; for (int n = 0; n < node_count; n++) if (cage.flesh.soft[n] > cage.flesh.soft[most]) most = n; return most; }
static void nothing_trembles(void)
{
    all_evened(MOST_FRAMES, nowhere, trembles);
    check(farthest_step(MOST_FRAMES, false) < 0.0005f, "flesh that trembles from frame to frame is still");
    all_evened(MOST_FRAMES, nowhere, leaps);
    const float most = farthest_step(MOST_FRAMES, false);
    check(most > 0.001f && most < 0.0025f && farthest_step(MOST_FRAMES, true) < SOFT_STEP, "a leap becomes a soft way");
    all_evened(MOST_FRAMES, nowhere, goes_on);
    const int middle = MOST_FRAMES / 2, node = softest();
    check(fabsf(given[middle][node][2] - goes_on(middle) * cage.flesh.soft[node]) < 1e-5f, "what goes on evenly goes on as it was, no later and no earlier");
    bool on = true;
    for (int f = 1; f < MOST_FRAMES; f++) on = on && given[f][node][2] <= given[f - 1][node][2];
    check(on && given[MOST_FRAMES - 1][node][2] < 0.95f * goes_on(MOST_FRAMES - 1) * cage.flesh.soft[node], "and does so up to the last frame, and never goes back");
    all_evened(MOST_FRAMES, nowhere, lets_go);
    bool gone = true;
    for (int f = GOES + AROUND; f < MOST_FRAMES; f++) gone = gone && !farthest_of(f);
    check(farthest_of(GOES - 1) > 0.001f && gone, "once nothing gives way any more nothing of it is left");
}
static float is_jammed(int f) { (void)f; return -0.01f; }
static void bones_carry_the_rest(void)
{
    struct evened *e = evened_begin(&cage);
    const int rib = softest() % column_count;                /* where she is soft over it, but it is not itself */
    lay_arm(NOWHERE);
    for (int n = 0; n < node_count; n++) goes[n][0] = goes[n][1] = 0, goes[n][2] = n == rib ? is_jammed(0) : 0;
    evened_take(e, pose.places, rest, arms, goes);
    evened_over(e);
    check(evened_give(e, goes, &said[0]) && all_still(), "what is not soft goes with her bones, even if it was told to stay behind");
    evened_free(e);
}
static float too_deep(int f) { return f >= COMES && f < GOES ? 0.09f : NOWHERE; }
static void says_of_each_frame(void)
{
    all_evened(MOST_FRAMES, too_deep, NULL);
    bool in_these = true, open = true;
    for (int f = 0; f < MOST_FRAMES; f++) in_these = in_these && (said[f].deep > IS_OUT) == (f >= COMES && f < GOES), open = open && said[f].smallest > 0;
    check(in_these, "of an arm that is too deep it is told in the very frames in which it is there");
    check(open && said[COMES].volume < 0.99f && said[COMES].smallest < 0.5f && said[0].volume == 1 && said[0].smallest == 1, "and how much of its volume the flesh keeps then; none of it is turned inside out");
}
static void all_lengths(void)
{
    static const int LENGTHS[] = { 1, 2, AROUND, 2 * AROUND + 1, 3 * AROUND, KEPT + 1 };
    bool right = true;
    for (int i = 0; i < sizeof LENGTHS / sizeof *LENGTHS; i++) right = right && all_evened(LENGTHS[i], nowhere, leaps) == LENGTHS[i];
    check(right, "of a short dance each frame comes out too");
    all_evened(MOST_FRAMES, nowhere, NULL);
    bool still = true;
    for (int f = 0; f < MOST_FRAMES; f++) still = still && !farthest_of(f) && said[f].point < 0;
    check(still, "and where nothing presses nothing changes, bit by bit");
}

int main(void)
{
    lay_her();
    comes_softly();
    nothing_trembles();
    bones_carry_the_rest();
    says_of_each_frame();
    all_lengths();
    cage_free(&cage);
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
