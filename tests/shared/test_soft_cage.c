/* test_soft_cage.c: lays a cage round the chest of a made-up dancer, moves her, and looks whether her skin, her clothes and her arms are where the cage has them.
 * In:     src/shared/soft_cage.c and what it needs
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_dancer.h"

/* ---- What is looked at ---- */

typedef float place[3];
static struct soft_cage cage;
static struct cage_size size;
static place *built, *rest, *arms;

static void place_her(struct spot spot, place *to)
{
    pose_place(&her, spot, &pose);
    struct matrix *seen = seen_from(&her, pose.places, cage.trunk);
    carried_place(&cage.nodes, seen, to), carried_place(&cage.arms.points, seen, arms);
    free(seen);
}
/* Where a point of hers is drawn, as her spine sees it. */
static struct vec drawn(uint32_t part, uint32_t vertex)
{
    struct matrix *seen = seen_from(&her, pose.places, cage.trunk);
    struct pull pulls[4];
    const int count = pulls_of(&parts[part], vertex, pulls);
    const struct vector at = place_pulled(seen, pulls, count);
    free(seen);
    return vec_is(at.x, at.y, at.z);
}
static struct vec carried_there(const struct soft_point *p, const place *by)    /* where the cage has it */
{
    float shares[8];
    struct vec at = { 0, 0, 0 };
    corner_shares(p->on, shares);
    for (int k = 0; k < 8; k++) at = plus_times(at, vec_of_floats(by[corner_node(size, p->cell, k)]), shares[k]);
    return at;
}
static double furthest(const place *a, const place *b, int from, int to)
{
    double most = 0;
    for (int n = from; n < to; n++) most = fmax(most, long_is(minus(vec_of_floats(a[n]), vec_of_floats(b[n]))));
    return most;
}
/* How far the points in the cage are drawn from where the cage has them, at most. */
static double off_by(const place *by)
{
    double most = 0;
    for (int i = 0; i < cage.point_count; i++) {
        const struct soft_point *p = &cage.points[i];
        if (p->on[2] < 1 && p->part == 0 && p->vertex < ON_TRUNK) most = fmax(most, long_is(minus(drawn(p->part, p->vertex), carried_there(p, by))));
    }
    return most;
}

static void as_she_was_built(void)
{
    static const double NEARLY = 1e-5;                       /* m */
    int in[SKINS] = { 0 }, over = 0, pendant = 0;
    double off = 0;
    for (int i = 0; i < cage.point_count; i++) {
        const struct soft_point *p = &cage.points[i];
        const bool trunk = p->part == 0 && p->vertex < ON_TRUNK;
        pendant += p->part == 0 && !trunk && p->share == 1;
        if (trunk) in[p->vertex / (ROUND * UP)]++, over += p->on[2] >= 1, off = fmax(off, long_is(minus(drawn(0, p->vertex), carried_there(p, built))));
    }
    check(in[SKIN] > ROUND * UP / 3 && in[CLOTH] == in[SKIN], "skin and clothes over it go with the cage alike");
    check(!over, "it reaches out over all of her clothes");
    check(off < NEARLY, "each point is where the cage has it");
    check(pendant == PENDANT_POINTS, "a pendant that hangs before her chest goes along wholly");
    float least = 1, most = 0, rim = 0, side = 0, step = 0, edge = 0;
    for (int n = 0; n < size.wide * size.high; n++) {        /* each column */
        const int x = n % size.wide, y = n / size.wide;
        if (!x || !y || x == size.wide - 1 || y == size.high - 1) rim = fmaxf(rim, cage.soft[n]);
        most = fmaxf(most, cage.soft[n]), least = fminf(least, cage.soft[n]);
        if (x == size.wide / 12) side = fmaxf(side, cage.soft[n]);
        if (x == 1 || y == 1 || x == size.wide - 2 || y == size.high - 2) edge = fmaxf(edge, cage.soft[n]);
        if (x) step = fmaxf(step, fabsf(cage.soft[n] - cage.soft[n - 1]));
    }
    printf("cage %d x %d x %d, %d points; soft from %.2f to %.2f, %.2f at her side, %.2f one column in from the edge, and up to %.2f more from column to column\n", size.wide, size.high, size.deep, cage.point_count, least, most, side, edge, step);
    check(rim == 0 && least == 0, "nothing gives way at the edges");
    check(step < 0.35f && edge < 0.12f, "it is not soft here and hard right beside it");
    check(most > 0.95f && most <= 1, "her chest is soft");
    check(side * SOFT_WAY > 0.037f && side * SOFT_WAY < 0.042f, "over her ribs she gives way by the 4 cm of flesh that she is taken to have there, but for what a column keeps");
}
/* ---- How the columns stand and end ---- */

static struct vec node_at(int x, int y, int z) { return vec_of_floats(cage.built[cage_node(size, x, y, z)]); }    /* as she was built, seen from her spine */
static void columns_stand(void)
{
    double off = 0, hollow = 0, tight = 0;
    int in_hollow = 0;
    for (int y = 0; y < size.high; y++) for (int x = 0; x < size.wide; x++) {
        const struct vec ribs = node_at(x, y, 0), out = node_at(x, y, size.deep - 1);
        const double round = atan2(out.x, out.z + 0.10), up = out.y + 1.25;    /* her spine is 1.25 m up */
        off = fmax(off, fabs(ribs.x * (out.z + 0.10) - out.x * (ribs.z + 0.10)) / hypot(out.x, out.z + 0.10));
        const double over = hypot(out.x, out.z + 0.10) - (0.154 + 0.08 * sqrt(breast((float)round, (float)up, -1) + breast((float)round, (float)up, 1)));    /* over her clothes, as make_trunk has them */
        if (fabs(round) < 0.06 && fabs(up - 1.30) < 0.03) hollow += over, in_hollow++;
        else if (fabs(fabs(round) - 0.36) < 0.1 && fabs(up - 1.30) < 0.03) tight = fmax(tight, over);
    }
    hollow /= in_hollow;
    printf("columns are up to %.4f mm beside the way out from 10 cm behind her spine; the cage ends %.2f mm over her clothes between her breasts, and up to %.2f on them\n", 1000 * off, 1000 * hollow, 1000 * tight);
    check(off < 1e-5, "all columns stand out from 10 cm behind the bone of her spine");
    check(hollow < 0.008 && tight < 0.0025, "they end tight over her clothes, between her breasts too");
}
static void shoulders_go_along(void)
{
    int wholly = 0, by_less = 0;
    bool right = true;
    for (int i = 0; i < cage.point_count; i++) {
        const struct soft_point *p = &cage.points[i];
        if (!p->part || p->on[2] >= 1) continue;
        const float arm = 1 - on_arms[p->part - 1][p->vertex].weights.x;    /* the rest is her collar bone's, and so her trunk's */
        right = right && fabsf(p->share - fminf(2 * (1 - arm), 1)) < 1e-5f, wholly += arm > 0.3f && arm <= 0.5f, by_less += arm > 0.5f;
    }
    printf("of her shoulders %d points go along that are an arm's by a third to a half, and %d that are more of an arm\n", wholly, by_less);
    check(right && wholly && by_less, "what is an arm's by up to a half goes wholly along with the cage, and from there on ever less");
}

static void as_she_moves(void)
{
    static const double NEARLY = 1e-4, NEAR_ENOUGH = 0.003;    /* m */
    const int on_ribs = size.wide * size.high, all = cage_nodes(size);
    take_pose();
    pose.placed[ROOT].turn = pose.placed[SPINE].turn = turn_about((struct vector){ 0.6f, 0, 0.8f }, 0.7f);
    place_her((struct spot){ 0.3f, -0.2f, 0.7f }, rest);
    check(furthest(rest, built, 0, all) < NEARLY, "walking, turning and bending as a whole moves nothing in it");

    take_pose();
    pose.placed[LEFT_ROOT].position.y += 0.015f, pose.placed[RIGHT_ROOT].position.y += 0.015f;
    place_her((struct spot){ 0 }, rest);
    printf("chest up by 15 mm: nodes go by up to %.1f mm, on her ribs by %.2f; drawn points are up to %.2f mm from where the cage has them\n", 1000 * furthest(rest, built, 0, all), 1000 * furthest(rest, built, 0, on_ribs), 1000 * off_by(rest));
    check(furthest(rest, built, on_ribs, all) > 0.012, "the cage goes with her chest");
    check(furthest(rest, built, 0, on_ribs) < NEARLY, "her ribs do not");
    check(off_by(rest) < NEAR_ENOUGH, "her skin is where the cage has it");
    double sum = 0, uneven = 0;
    for (int y = 0; y < size.high; y++) for (int x = 1; x + 1 < size.wide; x++) {    /* how her chest carries her outermost layer: how far one goes otherwise than the mean of the two beside it */
        const int n = cage_node(size, x, y, size.deep - 1);
        const double goes = rest[n][1] - built[n][1], beside = (rest[n - 1][1] - built[n - 1][1] + rest[n + 1][1] - built[n + 1][1]) / 2;
        sum += goes * goes, uneven += (goes - beside) * (goes - beside);
    }
    printf("uneven from node to node by %.4f of how far they go\n", sqrt(uneven / sum));
    check(sqrt(uneven / sum) < 0.1, "and it goes smoothly from node to node");
}

static void her_arms(void)
{
    static const double NEARLY = 1e-4;                       /* m */
    int close_by = 0, twice = 0;
    take_pose();
    place_her((struct spot){ 0 }, rest);
    double off = 0, reaches = 0;
    for (int side = 0; side < SIDES; side++) for (uint32_t v = 0; v < ON_ARM; v++) {    /* each point from halfway down the upper arm on has to be among them */
        if (v < 14 * (ABOUT + 1)) continue;
        const struct vec at = drawn(1 + (uint32_t)side, v);
        double nearest = INFINITY;
        for (int i = 0; i < cage.arms.points.count; i++) nearest = fmin(nearest, long_is(minus(vec_of_floats(arms[i]), at)));
        off = fmax(off, nearest);
    }
    for (int i = 0; i < cage.arms.points.count; i++) {
        const struct vec at = vec_of_floats(arms[i]);
        reaches = fmax(reaches, fabs(at.x));
        for (uint32_t v = 0; v < ON_TRUNK; v++) if (long_is(minus(drawn(0, v), at)) < 0.02) { close_by++; break; }
    }
    for (int i = 0; i < cage.arms.points.count; i++) for (int k = 0; k < i; k++) twice += !memcmp(arms[i], arms[k], sizeof *arms);
    printf("arms: %d points, %d triangles\n", cage.arms.points.count, cage.arms.triangle_count);
    check(off < NEARLY && reaches > 0.4, "both arms and sleeves press, and lie as they are drawn");
    check(!close_by, "nothing presses that lies by her trunk as she was built");
    check(!twice, "a point on a seam is there once");
}

static void whose_arm_it_is(void)
{
    static const struct pull PULLS[3] = { { .bone = HEAD, .share = 0.2f }, { .bone = FORE, .share = 0.5f }, { .bone = UPPER, .share = 0.3f } };
    struct arms some = { 0 };
    carried_add(&some.points, PULLS, 1);
    carried_add(&some.points, PULLS, 3);
    check(!strcmp(arms_bone(&some, &her, 1), "Bip001 L Forearm") && !strcmp(arms_bone(&some, &her, 0), "Bip001 Head"), "a point of an arm is named after the bone that it goes with most");
    arms_free(&some);
}

/* ---- What is done quicker than one by one, and has to come out the same ---- */

static void by_her_trunk(void)
{
    static const double STEP = 0.035;                        /* m */
    const struct matrix *built_places;
    struct sorted s;
    int differs = 0, by_it = 0, all = 0;
    pose_take(&her, &NOTHING_MOVES, 0, &pose), pose_place(&her, (struct spot){ 0 }, &pose);
    built_places = pose.places;
    sorted_begin(&s, &her);
    struct trunk trunk = trunk_of(&s, built_places);
    for (double x = -0.3; x < 0.3; x += STEP) for (double y = 1; y < 1.6; y += STEP) for (double z = -0.2; z < 0.3; z += STEP) {
        const struct vector at = { (float)x, (float)y, (float)z };
        bool is = false;
        double share[3];
        for (int t = 0; t < trunk.count && !is; t++) is = long_is(way_to_triangle(vec_is(at.x, at.y, at.z), trunk.all[t].corners[0], trunk.all[t].corners[1], trunk.all[t].corners[2], share)) < CLEAR;
        differs += is != is_by_trunk(at, &trunk), by_it += is, all++;
    }
    printf("%d of %d places are by her trunk of %d triangles\n", by_it, all, trunk.count);
    check(!differs && by_it && by_it < all, "what is by her trunk is so whether its triangles are looked at in groups or one by one");
    free(trunk.all), free(trunk.groups);
    sorted_free(&s);
}
static void by_a_lonely_triangle(void)                      /* each has to count, wherever in its group it is */
{
    enum { COUNT = 40 };
    struct of_trunk all[COUNT];
    int found = 0, beside = 0;
    for (int t = 0; t < COUNT; t++) all[t] = with_box(vec_is(t, 0, 0), vec_is(t + 0.1, 0, 0), vec_is(t, 0.1, 0));    /* a metre from one to the next */
    struct trunk trunk = { all, COUNT };
    put_in_groups(&trunk);
    for (int t = 0; t < COUNT; t++) found += is_by_trunk((struct vector){ (float)t, 0, 0.02f }, &trunk), beside += is_by_trunk((struct vector){ (float)t + 0.5f, 0, 0 }, &trunk);
    check(found == COUNT && !beside, "of triangles far from one another each is found, and nothing between them");
    free(trunk.groups);
}
static float by_chance(void) { static uint32_t so_far = 1; so_far = so_far * 1664525u + 1013904223u; return (float)(so_far >> 8) / (float)(1 << 24); }    /* 0 to 1, the same in each run */
static void neighbours_pull(void)
{
    const struct cage_size s = { 5, 4, 3 };
    enum { NODES = 60, FIRST = 20 };
    static several x[NODES], to[NODES];
    static double plain[NODES];
    several products;
    double sum = 0;
    for (int n = 0; n < NODES; n++) for (int k = 0; k < SEVERAL; k++) x[n][k] = by_chance();
    for (int z = 0; z < s.deep; z++) for (int y = 0; y < s.high; y++) for (int c = 0; c < s.wide; c++) {    /* from each to the next in each way, and back */
        const int n = cage_node(s, c, y, z), next[3] = { c + 1 < s.wide ? n + 1 : n, y + 1 < s.high ? n + s.wide : n, z + 1 < s.deep ? n + s.wide * s.high : n };
        for (int k = 0; k < 3; k++) { const double by = SMOOTH * (x[n][2] - x[next[k]][2]); plain[n] += by, plain[next[k]] -= by; }
    }
    const struct wishes none = { NULL, 0, s };
    pulled_by(&none, x, to, FIRST, products);
    bool same = true;
    for (int n = 0; n < NODES; n++) same = same && to[n][2] == plain[n], sum += n >= FIRST ? x[n][2] * plain[n] : 0;
    check(same && products[2] == sum, "each node is pulled by those beside it as if they came one after another, to the last digit");
}
static void filled_in(void)
{
    enum { WIDE = 9, ALL = 9 * 7 };
    const struct wrap w = { .wide = WIDE, .high = 7 };
    float of[ALL], was[ALL];
    bool these[ALL], even = true, kept = true;
    for (int n = 0; n < ALL; n++) was[n] = of[n] = by_chance(), these[n] = n % WIDE > 2 && n % WIDE < 7 && n / WIDE != 3;
    fill(&w, of, these);
    for (int n = 0; n < ALL; n++) if (these[n]) even = even && of[n] == mean_beside(&w, of, n % WIDE, n / WIDE); else kept = kept && of[n] == was[n];
    check(even && kept, "what is filled in is the mean of what is round it, and the rest stays");
}
static void each_bone_for_itself(void)
{
    static int THESE[] = { SPINE, LEFT_INNER, COLLAR, RIGHT_ROOT, RIGHT_INNER, PELVIS };
    enum { COUNT = sizeof THESE / sizeof *THESE };
    const int nodes_here = cage_nodes(size), from = size.wide * size.high;
    struct sorted s;
    bool same = true, *asked = room_for(BONES, sizeof *asked);
    sorted_begin(&s, &her);
    const struct wishes w = take_wishes(&s, size, cage.points, cage.point_count, asked);
    const struct asked_bones some = { THESE, COUNT };
    several *asks = asks_of(&s, &w, &some), *beside = room_for((size_t)(COUNT / SEVERAL + 1) * nodes_here, sizeof *beside);
    for (int b = 0; b < COUNT; b += SEVERAL) find_shares(&w, shares_for(asks, size, b), shares_for(beside, size, b), from);
    double most = 0;
    for (int b = 0; b < COUNT; b++) {
        const struct asked_bones one = { &THESE[b], 1 };
        several *its = asks_of(&s, &w, &one), *alone = room_for(nodes_here, sizeof *alone);
        find_shares(&w, its, alone, from);
        for (int n = 0; n < nodes_here; n++) same = same && !memcmp(&alone[n][0], &shares_for(beside, size, b)[n][b % SEVERAL], sizeof(double)), most = fmax(most, alone[n][0]);
        free(its), free(alone);
    }
    check(same && most > 0.5, "what a node goes with a bone comes out the same alone and beside others");
    free(asks), free(beside), free(asked), free(w.of);
    sorted_free(&s);
}

/* ---- What is drawn of her ---- */

static void only_what_is_hers(void)
{
    struct soft_drawn d;
    soft_drawn_take(&d, &cage);
    bool hers = d.triangle_count > 0, goes = true;
    int beside_it = 0;
    for (int t = 0; t < d.triangle_count; t++) {
        bool any = false;
        for (int m = 0; m < 3; m++) {
            const struct soft_point *p = &d.all[d.triangles[t][m]];
            hers = hers && (!p->part || on_arms[p->part - 1][p->vertex].weights.x > 0.5f);    /* her collar bones, from which the arms grow */
            any = any || p->share > 0, beside_it += p->share == 0;
        }
        goes = goes && any;
    }
    check(hers, "an arm is not looked at as if it were what is pressed");
    check(goes && beside_it, "each triangle of hers has a corner that goes with the cage, and at its edge some have others beside it");
    soft_drawn_free(&d);
}

int main(void)
{
    make_her();
    check(soft_cage_lay(&cage, &her) && cage.trunk == SPINE, "there is a cage, and it hangs on her spine");
    size = cage.size;
    built = room_for(cage_nodes(size), sizeof *built), rest = room_for(cage_nodes(size), sizeof *rest), arms = room_for(cage.arms.points.count, sizeof *arms);
    place_her((struct spot){ 0 }, built);
    check(furthest(cage.built, built, 0, cage_nodes(size)) == 0, "it says where its nodes are as she was built");
    as_she_was_built();
    columns_stand();
    shoulders_go_along();
    as_she_moves();
    her_arms();
    whose_arm_it_is();
    by_her_trunk();
    by_a_lonely_triangle();
    neighbours_pull();
    filled_in();
    each_bone_for_itself();
    only_what_is_hers();
    soft_cage_free(&cage);
    strcpy(bones[LEFT_INNER].name, "Skn_L_Other_01"), strcpy(bones[LEFT_OUTER].name, "Skn_L_Other_04"), strcpy(bones[RIGHT_INNER].name, "Skn_R_Other_01");
    check(!soft_cage_lay(&cage, &her) && cage.trunk == -1, "who has no such chest has no cage");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
