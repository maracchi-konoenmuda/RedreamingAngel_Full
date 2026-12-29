/* pressed_run.h: in which order the stages of pressed_steps.h and pressed_far.h come as flesh gives way to arms, step after step: told once, for C and for the card.
 * In:     ALL_OF(stage, which, by), which does a stage to all things that it has; FLESH_BIT(bit), what is counted right now; LOOK_AGAIN, whether there is more room for pairs now;
 *         RUNS, how its functions are declared; WITH and GIVEN, what these take and are given besides
 * Out:    the functions
 * Test:   tests/4_press/test_apart.c
 *
 * In a step flesh and arms are to go a little further; all that is near is looked for; then the nodes give way, colour by colour (Vertex Block Descent), as if all could go where it would;
 * and at last each goes only so far that nothing ends in anything. On the card a whole run of steps is one question: asking anew for each stage took five times as long as the stage. */
enum { TURNS = 14, BACKS = 4 };                              /* in a step: so often all nodes give way, and arms go back */
enum { CUTS = 3, SHARED_CUTS = 4, ROUNDS_OF_CUTS = 8 };      /* so many cuts, and then it is asked whether all is settled; so many times both go on; and so many times at the most */

RUNS bool look_for_pairs(WITH)
{
    do {
        ALL_OF(F_NO_PAIRS, 0, 0);
        ALL_OF(F_PATCHES, 0, 0);
        ALL_OF(F_ARM_TRIANGLES, 0, 0);
        ALL_OF(F_ARM_POINTS, 0, 0);
        ALL_OF(F_ARM_EDGES, 0, 0);
        if (PAIRS_HAVE_ROOM) return true;
    } while (LOOK_AGAIN);
    return false;
}
RUNS void cut_all(WITH, int how)
{
    ALL_OF(F_PAIR_CUTS, how, 0);
    ALL_OF(F_CELL_CUTS, how, 0);
    ALL_OF(F_NODE_CUT, 0, 0);
    ALL_OF(F_ARM_CUT, 0, 0);
}
RUNS bool is_settled(WITH)
{
    ALL_OF(F_NOT_LOOKED, 0, 0);
    ALL_OF(F_PAIR_CUTS, CUT_LOOK, 0);
    ALL_OF(F_CELL_CUTS, CUT_LOOK, 0);
    return !FLESH_BIT(BIT_UNSETTLED);
}
/* First each goes a share of its way; then what is not settled stays, and what that touches, one after another: this goes only as far as it has to. Planes that stand still would hold all back, and are the last resort.
 * looks: it was aimed before, and there was no room for all pairs. False if there is none again. */
RUNS bool one_step(WITH, bool aims, bool looks, float by, float drag)
{
    if (!looks) {
        if (aims) ALL_OF(F_AIM, 0, by); else ALL_OF(F_AIM_AGAIN, 0, by);
        ALL_OF(F_ARM_AIM, 0, aims ? by : 1);
        ALL_OF(F_SHAPES, 0, 0);
    }
    if (!look_for_pairs(GIVEN)) return false;
    ALL_OF(F_FAR, 0, 0);
    ALL_OF(F_ARM_CLIP, 0, 0);
    ALL_OF(F_CLIP, 0, 0);
    for (int k = 0; k < TURNS; k++) for (int c = 0; c < FLESH_COLOURS; c++) {
        ALL_OF(F_PAIR_PUSHES, c, 0);
        ALL_OF(F_NODES, c, drag);
    }
    ALL_OF(F_CLIP, 0, 0);
    for (int k = 0; k < BACKS; k++) { ALL_OF(F_PAIR_BACK, 0, 0); ALL_OF(F_ARM_BACK, 0, 0); }
    for (int k = 0; !is_settled(GIVEN); k++) {
        if (k == ROUNDS_OF_CUTS) { cut_all(GIVEN, CUT_STANDING); break; }
        for (int n = 0; n < CUTS; n++) cut_all(GIVEN, k < SHARED_CUTS ? CUT_AGAIN : CUT_STAY);
    }
    ALL_OF(F_GO, 0, 0);
    ALL_OF(F_ARM_GO, 0, 0);
    return true;
}
/* Gives back the step that found no room for its pairs, or -1 if all are done. */
RUNS int one_run(WITH, const struct flesh_run *run)
{
    for (int k = run->from; k < run->aims + run->again; k++) {
        if (!one_step(GIVEN, k < run->aims, run->looks && k == run->from, (k + 1.0f) / run->aims, run->drag)) return k;
        if (!run->until_there || k + 1 < run->aims) continue;
        ALL_OF(F_NO_COUNT, 0, 0);
        ALL_OF(F_LEFT, 0, 0);
        ALL_OF(F_STUCK, 0, 0);
        ALL_OF(F_MARK, 0, 0);
        if (float_of(FLESH_BIT(BIT_LEFT)) == 0 && float_of(FLESH_BIT(BIT_STUCK)) == 0) break;
    }
    return -1;
}
