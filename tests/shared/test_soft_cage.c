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
static struct vec carried_there(const struct pressed_point *p, const place *by)    /* where the cage has it */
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
        const struct pressed_point *p = &cage.points[i];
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
        const struct pressed_point *p = &cage.points[i];
        const bool trunk = p->part == 0 && p->vertex < ON_TRUNK;
        pendant += p->part == 0 && !trunk && p->share == 1;
        if (trunk) in[p->vertex / (ROUND * UP)]++, over += p->on[2] >= 1, off = fmax(off, long_is(minus(drawn(0, p->vertex), carried_there(p, built))));
    }
    check(in[SKIN] > ROUND * UP / 3 && in[CLOTH] == in[SKIN], "skin and clothes over it go with the cage alike");
    check(!over, "it reaches out over all of her clothes");
    check(off < NEARLY, "each point is where the cage has it");
    check(pendant == PENDANT_POINTS, "a pendant that hangs before her chest goes along wholly");
    float least = 1, most = 0, ribs = 0, side = 0, step = 0, edge = 0;
    for (int n = 0; n < cage_nodes(size); n++) {
        const int x = n % size.wide, y = n / size.wide % size.high, z = n / size.wide / size.high;
        if (!z || !x || !y || x == size.wide - 1 || y == size.high - 1) ribs = fmaxf(ribs, cage.soft[n]);
        most = fmaxf(most, cage.soft[n]), least = fminf(least, cage.soft[n]);
        if (z == size.deep - 1 && x == size.wide / 12) side = fmaxf(side, cage.soft[n]);
        if (x == 1 || y == 1 || x == size.wide - 2 || y == size.high - 2) edge = fmaxf(edge, cage.soft[n]);
        if (x) step = fmaxf(step, fabsf(cage.soft[n] - cage.soft[n - 1]));
    }
    printf("cage %d x %d x %d, %d points; soft from %.2f to %.2f, %.2f at her side, %.2f one column in from the edge, and up to %.2f more from column to column\n", size.wide, size.high, size.deep, cage.point_count, least, most, side, edge, step);
    check(ribs == 0 && least == 0, "nothing gives way at her ribs and at the edges");
    check(step < 0.35f && edge < 0.12f, "it is not soft here and hard right beside it");
    check(most > 0.95f && most <= 1, "her chest is soft");
    check(side > 0.1f && side < 0.6f, "over her ribs she gives way a little");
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

/* ---- What is soft, and where that ends ---- */

static void softer_outwards(void)
{
    const int columns = size.wide * size.high;
    bool grows = true, evenly = true;
    for (int c = 0; c < columns; c++) for (int z = 1; z < size.deep; z++) {
        const float soft = cage.soft[z * columns + c], under = cage.soft[(z - 1) * columns + c], top = cage.soft[(size.deep - 1) * columns + c];
        if (top <= 0) continue;
        grows = grows && soft > under;
        evenly = evenly && fabsf(soft - under - top / (float)(size.deep - 1)) < 1e-5f;
    }
    check(grows && evenly, "from her ribs outwards she gets softer, evenly from layer to layer");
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
            const struct pressed_point *p = &d.all[d.triangles[t][m]];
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
    as_she_moves();
    her_arms();
    softer_outwards();
    whose_arm_it_is();
    only_what_is_hers();
    soft_cage_free(&cage);
    strcpy(bones[LEFT_INNER].name, "Skn_L_Other_01"), strcpy(bones[LEFT_OUTER].name, "Skn_L_Other_04"), strcpy(bones[RIGHT_INNER].name, "Skn_R_Other_01");
    check(!soft_cage_lay(&cage, &her) && cage.trunk == -1, "who has no such chest has no cage");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
