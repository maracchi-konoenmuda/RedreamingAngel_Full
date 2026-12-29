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
    static const float DEEP = 0.012f, FAR_FROM_ARM = 0.07f;  /* m; the arm itself is 3 cm to either side, and a drawn triangle and the slope beside it another 3 */
    struct drawn *d = drawn_begin(&cage);
    bool ribs_stay = true, within = true;
    lay_arm(DEEP);
    memset(goes, 0, node_count * sizeof *goes);
    check(deepest_drawn(DEEP) > 0.8 * DEEP, "the arm is in what is drawn of her before");
    const struct drawn_told told = let_down(d);
    const double left = deepest_drawn(DEEP);
    check(left < IS_OUT, "no spot of any drawn triangle is in the arm afterwards");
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
    stays_if_nothing_is_near();
    says_what_is_left();
    cage_free(&cage);
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
