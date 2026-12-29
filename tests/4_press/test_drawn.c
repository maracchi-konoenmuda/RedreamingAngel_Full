/* test_drawn.c: lays an arm into the chest of a made-up dancer, has what is drawn of her let down, and looks at many spots of her drawn triangles whether they are out of it.
 * In:     src/4_press/drawn.c, and the dancer of made_up_dancer.h
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_dancer.h"
#include "../../src/4_press/drawn.c"

typedef float place[3];
static struct cage cage;
static place *rest, *built_arms, *arms, *goes;
static int node_count, column_count;

static const float TRUNK_UP = 1.25f;                         /* m; so high her spine is, without any turn: her places as it sees them are those of the room less that */
static const struct vector ON_BREAST = { -0.0824f, 0.05f, 0.1190f };    /* m, as her spine sees it: the clothes there, right over the middle of her left breast */
static const float ARM_ALONG = 0.17f, PRESSES_FROM = 0.09f, FAR_OFF = 3;    /* m; so far along the arm is what lies there; from there on the cage has an arm press; and nowhere near her */
static const double IS_OUT = 0.001;                          /* m; less than that is not seen */

/* Her left arm lies across her chest, so deep in it; the right one is far off. An arm was built as a tube that goes outwards and down: how far along it, and where round it, each point is stays. */
static void lay_arm(float deep)
{
    const float s = sqrtf(0.5f);
    for (int i = 0; i < cage.flesh.arm_points; i++) {
        const float x = built_arms[i][0], y = built_arms[i][1] + TRUNK_UP - 1.43f, z = built_arms[i][2] + 0.03f, out = -x - 0.10f, along = (out - y) * s, up = (out + y) * s, thin = hypotf(up, z) > (ARM_THICK + SLEEVE_THICK) / 2 ? ARM_THICK / SLEEVE_THICK : 1;    /* the sleeve lies on the arm here */
        const bool left = x < 0;
        arms[i][0] = left ? ON_BREAST.x + along - ARM_ALONG : FAR_OFF, arms[i][1] = ON_BREAST.y + up * thin, arms[i][2] = ON_BREAST.z + ARM_THICK - deep + z * thin;
    }
}
/* How deep a place is in that arm: a tube with ABOUT flat sides. */
static double in_arm(struct vec at, float deep)
{
    const double up = at.y - ON_BREAST.y, out = at.z - (ON_BREAST.z + ARM_THICK - deep), along = at.x - ON_BREAST.x + ARM_ALONG;
    return along < PRESSES_FROM || along > ARM_STEP * (ALONG - 1) - 0.02 ? 0 : ARM_THICK * cos(PI / ABOUT) - sqrt(up * up + out * out);
}
static struct vec drawn_at(uint32_t vertex)                  /* of what is hers, as the review room draws it */
{
    struct vec at = minus(vec_is(on_her[vertex].position.x, on_her[vertex].position.y, on_her[vertex].position.z), vec_is(0, TRUNK_UP, 0));
    for (int i = 0; i < cage.point_count; i++) {
        const struct pressed_point *p = &cage.points[i];
        float shares[8];
        if (p->part || p->vertex != vertex) continue;
        corner_shares(p->on, shares);
        for (int k = 0; k < 8; k++) at = plus_times(at, vec_of_floats(goes[corner_node(cage.flesh.size, p->cell, k)]), shares[k] * p->share);
    }
    return at;
}
static double deepest_drawn(float deep)                      /* over many spots of each triangle of hers */
{
    enum { CUTS_OF_EDGE = 8 };
    static struct vec at[ON_TRUNK];
    double most = 0;
    for (uint32_t v = 0; v < ON_TRUNK; v++) at[v] = drawn_at(v);
    for (int t = 0; t < SKINS * 6 * (ROUND - 1) * (UP - 1); t += 3)
        for (int a = 0; a <= CUTS_OF_EDGE; a++) for (int b = 0; a + b <= CUTS_OF_EDGE; b++) {
            const double share[3] = { (double)a / CUTS_OF_EDGE, (double)b / CUTS_OF_EDGE, (double)(CUTS_OF_EDGE - a - b) / CUTS_OF_EDGE };
            most = fmax(most, in_arm(spot_of_triangle(at[her_corners[t]], at[her_corners[t + 1]], at[her_corners[t + 2]], share), deep));
        }
    return most;
}
static struct drawn_told let_down(struct drawn *d) { memset(goes, 0, node_count * sizeof *goes); return drawn_let_down(d, pose.places, rest, arms, goes); }
static bool all_still(void) { for (int n = 0; n < node_count; n++) if (goes[n][0] || goes[n][1] || goes[n][2]) return false; return true; }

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
static void comes_back_slowly(void)
{
    enum { FRAMES = 60 };                                    /* 1 s */
    struct drawn *d = drawn_begin(&cage);
    lay_arm(0.012f);
    float before = let_down(d).let_down, fastest = 0;
    lay_arm(-FAR_OFF);
    int frames = 0;
    for (; frames < FRAMES && before > 0; frames++) { const float now = let_down(d).let_down; fastest = fmaxf(fastest, before - now); before = now; }
    check(fastest > 0 && fastest <= COMES_BACK + 1e-6, "once the arm is gone it comes back, but not at once");
    check(before == 0 && frames > 4 && all_still(), "and then nothing of it is left");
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
    const struct drawn_told told = drawn_let_down(d, pose.places, rest, arms, goes);
    check(told.deep > IS_OUT && told.point >= 0 && told.point < cage.flesh.arm_points, "an arm that is too deep is told, with one of its points");
    check(told.point >= 0 && built_arms[told.point][0] < 0 && fabs(told.at.y - ON_BREAST.y) < 0.06 && strstr(cage_arm_bone(&cage, told.point), " L "), "the arm that is there, by the bone it goes with, and where on her");
    drawn_end(d);
}

int main(void)
{
    make_her();
    check(cage_begin(&cage, &her), "a cage can be laid round her");
    node_count = cage_nodes(cage.flesh.size), column_count = cage.flesh.size.wide * cage.flesh.size.high;
    rest = room_for(node_count, sizeof *rest), goes = room_for(node_count, sizeof *goes), built_arms = room_for(cage.flesh.arm_points, sizeof *arms), arms = room_for(cage.flesh.arm_points, sizeof *arms);
    cage_place(&cage, pose.places, rest, built_arms);
    gets_out();
    comes_back_slowly();
    stays_if_nothing_is_near();
    says_what_is_left();
    cage_free(&cage);
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
