/* test_drawn.c: lays an arm into the chest of a made-up dancer, has what is drawn of her let down, and looks at many spots of her drawn triangles whether they are out of it.
 * In:     src/4_press/drawn.c, and the dancer and the arm of made_up_arm.h
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_arm.h"

static double *down;

static struct drawn_told let_down(struct drawn *d)
{
    memset(goes, 0, node_count * sizeof *goes);
    const struct drawn_told told = drawn_look(d, pose.places, rest, arms, goes, down);
    drawn_let_down(d, rest, down, goes);
    return told;
}

/* ---- The tests ---- */

static void gets_out(void)
{
    static const float DEEP = 0.012f, DEEPER = 0.036f, FAR_FROM_ARM = 0.07f;  /* m; the arm itself is 3 cm to either side, and a drawn triangle and the slope beside it another 3 */
    struct drawn *d = drawn_begin(&cage);
    bool ribs_stay = true, within = true;
    lay_arm(DEEP);
    memset(goes, 0, node_count * sizeof *goes);
    check(deepest_drawn(DEEP) > 0.8 * DEEP, "the arm is in what is drawn of her before");
    const struct drawn_told told = let_down(d);
    const double left = deepest_drawn(DEEP);
    check(left < IS_OUT, "no spot of any drawn triangle is in the arm afterwards");
    lay_arm(DEEPER);
    let_down(d);
    check(deepest_drawn(DEEPER) < IS_OUT, "nor if it comes three times as deep");
    lay_arm(DEEP);
    let_down(d);
    check(told.deep < IS_OUT && told.let_down > 0.8f * DEEP && told.let_down < 2.5f * DEEP, "it says so, and how far it was let down: more than the arm was in where a triangle hangs on nodes beside it, but not much more");
    for (int n = 0; n < node_count; n++) {
        const double by = long_is(vec_of_floats(goes[n]));
        ribs_stay = ribs_stay && (n >= column_count || !by);
        within = within && by <= cage.flesh.soft[n % column_count + node_count - column_count] * FLESH_WAY + 1e-6;
    }
    const int out = node_count - column_count, wide = cage.flesh.size.wide;
    bool far_stays = true, even = true;
    for (int n = 0; n < column_count; n++) {
        const double by = long_is(vec_of_floats(goes[n + out]));
        far_stays = far_stays && (fabs(rest[n + out][1] - ON_BREAST.y) < FAR_FROM_ARM || !by);
        if (n % wide) even = even && by - long_is(vec_of_floats(goes[n + out - 1])) <= SLOPE * long_is(minus(vec_of_floats(rest[n + out]), vec_of_floats(rest[n + out - 1]))) + 1e-6;
    }
    check(far_stays, "nothing goes down that is far above or below the arm");
    check(even, "and nowhere is there a step from one column to the next");
    check(ribs_stay, "her ribs stay where they are");
    check(within, "and nothing goes further than flesh may there");
    if (left >= IS_OUT || told.let_down >= 2.5f * DEEP) printf("   %.2f mm are left, it was let down by %.2f mm, and says that %.2f mm are left\n", left * 1000, told.let_down * 1000, told.deep * 1000);
    drawn_end(d);
}
static void never_too_far(void)                               /* evened.c may ask for more than there is */
{
    struct drawn *d = drawn_begin(&cage);
    bool within = true;
    lay_arm(-FAR_OFF);
    memset(goes, 0, node_count * sizeof *goes);
    for (int n = 0; n < column_count; n++) down[n] = 1;      /* m */
    drawn_let_down(d, rest, down, goes);
    for (int n = 0; n < node_count; n++) within = within && long_is(vec_of_floats(goes[n])) <= cage.flesh.soft[n % column_count + node_count - column_count] * FLESH_WAY + 1e-6;
    check(within && !all_still(), "however far a column is asked to go down, it goes no further than flesh may there");
    drawn_end(d);
}
/* Flesh that an arm has pressed flat already, and pushed aside; and beside it columns that have to go down further, each by another amount. */
static void none_inside_out(void)
{
    static const double FLAT_TO = 0.3, ASIDE = 0.005, GOES_DOWN = 0.012, NEARLY = 0.00015;    /* of its thickness; m */
    struct drawn *d = drawn_begin(&cage);
    const int wide = cage.flesh.size.wide, deep = cage.flesh.size.deep, top = node_count - column_count;
    bool ribs_stay = true;
    double most = 0;
    lay_arm(-FAR_OFF);
    memset(goes, 0, node_count * sizeof *goes);
    for (int n = column_count; n < node_count; n++) {        /* all of it is lower, the more the softer she is, and the outermost layer goes along her most */
        const struct vec down_it = times(minus(vec_of_floats(rest[n % column_count]), vec_of_floats(rest[n])), 1 - FLAT_TO);
        const double by = cage.flesh.soft[n % column_count + top], layer = (double)(n / column_count) / (deep - 1);
        goes[n][0] = (float)(by * down_it.x), goes[n][1] = (float)(by * (down_it.y + ASIDE * layer * layer * layer)), goes[n][2] = (float)(by * down_it.z);
    }
    check(drawn_is(d, pose.places, rest, arms, goes).smallest > 0.1f, "flesh that is pressed flat and pushed aside has no cell inside out");    /* if not, the rest of this shows nothing */
    place *before = room_for(node_count, sizeof *before);
    for (int n = 0; n < column_count; n++) down[n] = n / wide % 2 ? GOES_DOWN : 0;
    memcpy(before, goes, node_count * sizeof *before);
    drawn_let_down(d, rest, down, goes);
    for (int n = 0; n < column_count; n++) {
        ribs_stay = ribs_stay && !memcmp(goes[n], before[n], sizeof *goes);
        const struct vec asked = plus_times(vec_of_floats(before[n + top]), d->up[n], -fmin(down[n], d->most[n]));
        most = fmax(most, long_is(minus(vec_of_floats(goes[n + top]), asked)));
    }
    const float smallest = drawn_is(d, pose.places, rest, arms, goes).smallest;
    check(smallest > 0, "nor has it once some of its columns are let down");
    check(most < NEARLY, "and the outermost layer is where it was let down to, but for a tenth of a millimetre");
    int softest = 0;
    for (int n = 0; n < column_count; n++) if (cage.flesh.soft[n + top] > cage.flesh.soft[softest + top]) softest = n;
    memset(goes, 0, node_count * sizeof *goes);
    for (int k = 0; k < 3; k++) goes[softest + column_count][k] = 1.5f * (rest[softest][k] - rest[softest + column_count][k]);    /* a node that lies behind her ribs */
    const bool was_behind = drawn_is(d, pose.places, rest, arms, goes).smallest < 0;
    memset(down, 0, column_count * sizeof *down);
    drawn_let_down(d, rest, down, goes);
    for (int n = 0; n < column_count; n++) ribs_stay = ribs_stay && !goes[n][0] && !goes[n][1] && !goes[n][2];
    check(was_behind && ribs_stay && drawn_is(d, pose.places, rest, arms, goes).smallest > 0, "flesh that was behind her ribs is before them again, and it is not the ribs that go");
    if (smallest <= 0 || most >= NEARLY) printf("   the smallest cell has %.3f of its volume; the outermost layer is %.2f mm off\n", smallest, most * 1000);
    free(before);
    drawn_end(d);
}
static void says_how_much_is_left(void)
{
    static const float HALF = 0.5f;
    struct drawn *d = drawn_begin(&cage);
    lay_arm(-FAR_OFF);
    for (int n = 0; n < node_count; n++) for (int k = 0; k < 3; k++) goes[n][k] = HALF * (rest[n % column_count][k] - rest[n][k]);
    struct drawn_told told = drawn_is(d, pose.places, rest, arms, goes);
    check(told.volume > 0.35f && told.volume < 0.6f && told.smallest > 0.3f && told.smallest <= told.volume, "of flesh that is half as thick everywhere it says that some half of its volume is left, in all and in each cell");
    memset(goes, 0, node_count * sizeof *goes);
    told = drawn_is(d, pose.places, rest, arms, goes);
    check(told.volume == 1 && told.smallest == 1 && !told.deep, "and all of it if nothing gives way");
    lay_arm(0.012f);
    told = drawn_is(d, pose.places, rest, arms, goes);
    check(told.deep > 0.8f * 0.012f && told.deep <= DRAWN_SEES && told.point >= 0, "and how deep an arm is in what is drawn as it is, before anything is let down");
    drawn_end(d);
}
/* Of all the triangles that arms have only the last one counts here, and it is by itself in its run. */
static void looks_at_the_last(void)
{
    static int few[RUN + 1][3];
    const int (*all)[3] = cage.flesh.arm_corners, count = cage.flesh.arm_triangles;
    lay_arm(0.02f);
    int deepest = 0, away = 0;
    for (int t = 0; t < count; t++) {
        const struct vec a = vec_of_floats(arms[all[t][0]]), b = vec_of_floats(arms[all[t][1]]), c = vec_of_floats(arms[all[t][2]]), at = times(plus(plus(a, b), c), 1.0 / 3), was = vec_of_floats(arms[all[deepest][0]]);
        if (a.x > 1) away = t; else if (in_arm(at, 0) < in_arm(at, 0.02f) && fabs(at.x - ON_BREAST.x) < 0.02 && (at.z < was.z || fabs(was.x - ON_BREAST.x) > 0.03)) deepest = t;
    }
    for (int t = 0; t <= RUN; t++) memcpy(few[t], all[t < RUN ? away : deepest], sizeof *few);
    cage.flesh.arm_corners = (const int (*)[3])few, cage.flesh.arm_triangles = RUN + 1;
    struct drawn *d = drawn_begin(&cage);
    const struct drawn_told told = let_down(d);
    check(told.let_down > 0.01f && !told.deep, "the last triangle of an arm is looked at as well");
    drawn_end(d);
    cage.flesh.arm_corners = all, cage.flesh.arm_triangles = count;
}
static void only_what_is_hers(void)
{
    struct drawn *d = drawn_begin(&cage);
    bool hers = d->count > 0;
    for (int t = 0; t < d->count; t++) for (int m = 0; m < 3; m++) { const struct pressed_point *p = &d->all[d->triangles[t].points[m]]; hers = hers && (!p->part || on_arms[p->part - 1][p->vertex].weights.x > 0.5f); }    /* her collar bones, from which the arms grow */
    check(hers, "an arm is not looked at as if it were what is pressed");
    drawn_end(d);
}
static void stays_if_nothing_is_near(void)
{
    struct drawn *d = drawn_begin(&cage);
    lay_arm(-0.01f);                                         /* a centimetre before her */
    const struct drawn_told told = let_down(d);
    check(all_still() && !told.let_down && !told.deep && told.point < 0, "without an arm in her nothing changes, bit by bit");
    drawn_end(d);
}
static void says_what_is_left(void)
{
    struct drawn *d = drawn_begin(&cage);
    lay_arm(0.09f);                                          /* deeper than flesh can give way */
    for (int i = 0; i < node_count; i++) for (int k = 0; k < 3; k++) goes[i][k] = 0;
    for (int n = column_count; n < node_count; n++) {                  /* flesh.c has let it down by as much as it could, but for the last centimetre */
        const struct vec way = minus(vec_of_floats(rest[n % column_count]), vec_of_floats(rest[n % column_count + node_count - column_count])), by = times(unit_vec(way), fmax(fmin(cage.flesh.soft[n % column_count + node_count - column_count] * FLESH_WAY, 0.93 * long_is(way)) - 0.01, 0) * (n / column_count) / (cage.flesh.size.deep - 1));
        goes[n][0] = (float)by.x, goes[n][1] = (float)by.y, goes[n][2] = (float)by.z;
    }
    const struct drawn_told told = drawn_look(d, pose.places, rest, arms, goes, down);
    check(told.deep > IS_OUT && told.point >= 0 && told.point < cage.flesh.arm_points, "an arm that is too deep is told, with one of its points");
    check(told.point >= 0 && built_arms[told.point][0] < 0 && fabs(told.at.y - ON_BREAST.y) < 0.06 && strstr(cage_arm_bone(&cage, told.point), " L "), "the arm that is there, by the bone it goes with, and where on her");
    drawn_end(d);
}

int main(void)
{
    lay_her();
    down = room_for(column_count, sizeof *down);
    gets_out();
    never_too_far();
    none_inside_out();
    says_how_much_is_left();
    looks_at_the_last();
    only_what_is_hers();
    stays_if_nothing_is_near();
    says_what_is_left();
    cage_free(&cage);
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
