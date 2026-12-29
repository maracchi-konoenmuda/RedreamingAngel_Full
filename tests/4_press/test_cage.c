/* test_cage.c: lays a cage round the chest of a made-up dancer, moves her, and looks whether her skin, her clothes and her arms are where the cage has them.
 * In:     src/4_press/cage.c and what it needs
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_dancer.h"

/* ---- What is looked at ---- */

typedef float place[3];
static struct cage cage;
static struct cage_size size;
static place *built, *rest, *arms;

static void place_her(struct spot spot, place *to) { pose_place(&her, spot, &pose), cage_place(&cage, pose.places, to, arms); }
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
/* The smallest corner of any cell, against as she was built. */
static double smallest(const place *now)
{
    double least = INFINITY;
    for (int z = 0; z + 1 < size.deep; z++) for (int y = 0; y + 1 < size.high; y++) for (int x = 0; x + 1 < size.wide; x++) {
        static const int WAY[4] = { 0, 1, 3, 7 };            /* along the edges from the first corner to the last */
        double is[2];
        for (int k = 0; k < 2; k++) {
            const place *at = k ? now : built;
            const struct vec a = vec_of_floats(at[corner_node(size, (uint32_t)cage_node(size, x, y, z), WAY[0])]);
            struct vec to[3];
            for (int i = 0; i < 3; i++) to[i] = minus(vec_of_floats(at[corner_node(size, (uint32_t)cage_node(size, x, y, z), WAY[i + 1])]), a);
            is[k] = inner(to[0], across(to[1], to[2]));
        }
        least = fmin(least, is[1] / is[0]);
    }
    return least;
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
        if (!z || !x || !y || x == size.wide - 1 || y == size.high - 1) ribs = fmaxf(ribs, cage.flesh.soft[n]);
        most = fmaxf(most, cage.flesh.soft[n]), least = fminf(least, cage.flesh.soft[n]);
        if (z == size.deep - 1 && x == size.wide / 12) side = fmaxf(side, cage.flesh.soft[n]);
        if (x == 1 || y == 1 || x == size.wide - 2 || y == size.high - 2) edge = fmaxf(edge, cage.flesh.soft[n]);
        if (x) step = fmaxf(step, fabsf(cage.flesh.soft[n] - cage.flesh.soft[n - 1]));
    }
    printf("cage %d x %d x %d, %d points; soft from %.2f to %.2f, %.2f at her side, %.2f one column in from the edge, and up to %.2f more from column to column\n", size.wide, size.high, size.deep, cage.point_count, least, most, side, edge, step);
    check(ribs == 0 && least == 0, "nothing gives way at her ribs and at the edges");
    check(step < 0.35f && edge < 0.12f, "it is not soft here and hard right beside it");
    check(most > 0.95f && most <= 1, "her chest is soft");
    check(side > 0.1f && side < 0.6f, "over her ribs she gives way a little");
}

static void as_she_moves(void)
{
    static const double NEARLY = 1e-4, NEAR_ENOUGH = 0.003, FOLDED = 0.2;    /* m; m; of 1 */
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

    double least = 1, step = 0;                              /* both sides against one another, until her skin folds between them */
    static const int FRAMES = 40;
    static const float GO_BY = 0.0005f;                      /* m for each frame: 2 cm in all */
    place *before = room_for(all, sizeof *before);
    memcpy(before, built, all * sizeof *before);
    for (int f = 1; f <= FRAMES; f++) {
        take_pose();
        pose.placed[LEFT_ROOT].position.x += GO_BY * (float)f, pose.placed[RIGHT_ROOT].position.x -= GO_BY * (float)f, pose.placed[LEFT_ROOT].position.z -= GO_BY * (float)f;
        place_her((struct spot){ 0 }, rest);
        least = fmin(least, smallest((const place *)rest)), step = fmax(step, furthest(rest, before, 0, all));
        memcpy(before, rest, all * sizeof *before);
    }
    free(before);
    printf("both sides together by 2 cm each: the smallest cell keeps %.2f of its size; no node goes further than %.2f mm in a frame, her chest %.2f\n", least, 1000 * step, 1000 * GO_BY * sqrt(2));
    check(least > FOLDED, "no cell is turned inside out");
    check(step < 4 * GO_BY, "it goes smoothly");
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
        for (int i = 0; i < cage.flesh.arm_points; i++) nearest = fmin(nearest, long_is(minus(vec_of_floats(arms[i]), at)));
        off = fmax(off, nearest);
    }
    for (int i = 0; i < cage.flesh.arm_points; i++) {
        const struct vec at = vec_of_floats(arms[i]);
        reaches = fmax(reaches, fabs(at.x));
        for (uint32_t v = 0; v < ON_TRUNK; v++) if (long_is(minus(drawn(0, v), at)) < 0.02) { close_by++; break; }
    }
    for (int i = 0; i < cage.flesh.arm_points; i++) for (int k = 0; k < i; k++) twice += !memcmp(arms[i], arms[k], sizeof *arms);
    printf("arms: %d points, %d triangles\n", cage.flesh.arm_points, cage.flesh.arm_triangles);
    check(off < NEARLY && reaches > 0.4, "both arms and sleeves press, and lie as they are drawn");
    check(!close_by, "nothing presses that lies by her trunk as she was built");
    check(!twice, "a point on a seam is there once");
    check(!cage_is_touched(&cage, rest, arms), "arms held off touch nothing");
    take_pose();
    pose.placed[UPPER].position.x += 0.25f, pose.placed[UPPER].position.y -= 0.05f, pose.placed[UPPER].position.z += 0.18f;
    place_her((struct spot){ 0 }, rest);
    check(cage_is_touched(&cage, rest, arms), "an arm that is laid on her chest touches it");
    pose.placed[UPPER].position.z += 0.15f;
    place_her((struct spot){ 0 }, rest);
    check(!cage_is_touched(&cage, rest, arms), "and one before it does not");
}

/* ---- What is soft, and where that ends ---- */

static void softer_outwards(void)
{
    const int columns = size.wide * size.high;
    bool grows = true, evenly = true;
    for (int c = 0; c < columns; c++) for (int z = 1; z < size.deep; z++) {
        const float soft = cage.flesh.soft[z * columns + c], under = cage.flesh.soft[(z - 1) * columns + c], top = cage.flesh.soft[(size.deep - 1) * columns + c];
        if (top <= 0) continue;
        grows = grows && soft > under;
        evenly = evenly && fabsf(soft - under - top / (float)(size.deep - 1)) < 1e-5f;
    }
    check(grows && evenly, "from her ribs outwards she gets softer, evenly from layer to layer");
}
/* Her as she stands, and an arm of which all is within 1 mm of one place. */
static bool touches_at(const place *stands, struct vec at)
{
    for (int i = 0; i < cage.flesh.arm_points; i++) arms[i][0] = (float)(at.x + 0.001 * (i % 3 == 0)), arms[i][1] = (float)(at.y + 0.001 * (i % 3 == 1)), arms[i][2] = (float)(at.z + 0.001 * (i % 3 == 2));
    return cage_is_touched(&cage, stands, arms);
}
static struct vec beyond(int x, int y, double by)            /* m; over a column, outwards */
{
    const struct vec top = vec_of_floats(built[cage_node(size, x, y, size.deep - 1)]), under = vec_of_floats(built[cage_node(size, x, y, size.deep - 2)]);
    return plus_times(top, unit_vec(minus(top, under)), by);
}
static void an_arm_wholly_in_her(void)
{
    static const double NEAR_HER = 0.01;                     /* m; from there on an arm may press */
    int thick = 0;                                           /* the column where most is over the middle of her flesh */
    double over = 0;
    for (int c = 0; c < size.wide * size.high; c++) {
        const double is = long_is(minus(vec_of_floats(built[(size.deep - 1) * size.wide * size.high + c]), vec_of_floats(built[2 * size.wide * size.high + c])));
        if (cage.flesh.soft[(size.deep - 1) * size.wide * size.high + c] > 0.5f && is > over) over = is, thick = c;
    }
    check(over > 2 * NEAR_HER, "there is a place where she is thick enough for that");
    check(touches_at(built, vec_of_floats(built[2 * size.wide * size.high + thick])), "an arm that lies wholly in her touches her, though none of her skin is near it");
}
static void where_it_ends(void)
{
    static const double OVER = 0.006;                        /* m */
    const int middle = size.high / 2, side = size.wide / 12;
    const float *top = &cage.flesh.soft[cage_node(size, 0, 0, size.deep - 1)];
    const struct vec corner = vec_of_floats(built[cage_node(size, 0, 0, size.deep - 1)]);
    check(top[middle * size.wide + side] > 0.1f && top[middle * size.wide + side] < 0.7f && touches_at(built, beyond(side, middle, OVER)), "an arm at her side touches her, where she gives way a little");
    check(top[size.wide + 1] < 0.02f && !touches_at(built, plus_times(corner, unit_vec(minus(corner, vec_of_floats(built[cage_node(size, 1, 1, size.deep - 1)]))), OVER)), "one just off the corner of the cage, where nothing gives way, does not");
}
/* She is five times as large here, so that a thin arm finds room between her nodes. */
static void an_edge_through_a_square(void)
{
    static const double LARGE = 5, AWAY = 3, THIN = 0.0005;   /* times; m to its two ends; m */
    static const float ON[2] = { 0.7f, 0.3f };               /* of the way from node to node: beside the line that cuts the square */
    const int x = size.wide / 2, y = size.high / 2, all = cage_nodes(size);
    place *large = room_for(all, sizeof *large);
    for (int n = 0; n < all; n++) for (int k = 0; k < 3; k++) large[n][k] = (float)(LARGE * built[n][k]);
    struct vec at[2], ends[2];
    double nearest = INFINITY;
    for (int k = 0; k < 2; k++) {                            /* in the outermost layer, and in the one at her ribs */
        const uint32_t cell = (uint32_t)cage_node(size, x, y, k ? 0 : size.deep - 2);
        struct pressed_point p = { .cell = cell, .on = { ON[0], ON[1], k ? 0.0f : 1.0f } };
        at[k] = carried_there(&p, (const place *)large);
    }
    const struct vec along = unit_vec(minus(at[0], at[1]));
    ends[0] = plus_times(at[0], along, AWAY), ends[1] = plus_times(at[1], along, -AWAY);
    for (int n = 0; n < all; n++) { const struct vec off = minus(vec_of_floats(large[n]), at[0]); nearest = fmin(nearest, long_is(minus(off, times(along, inner(off, along))))); }
    check(nearest > 0.011, "none of her nodes is near it");
    for (int i = 0; i < cage.flesh.arm_points; i++) for (int k = 0; k < 3; k++) arms[i][k] = (float)((const double[3]){ ends[0].x, ends[0].y, ends[0].z })[k];
    const int *corners = cage.flesh.arm_corners[0];
    for (int c = 1; c < 3; c++) arms[corners[c]][0] = (float)ends[1].x, arms[corners[c]][1] = (float)(ends[1].y + THIN * c), arms[corners[c]][2] = (float)ends[1].z;
    check(cage_is_touched(&cage, (const place *)large, arms), "a thin arm that goes right through between her nodes touches her");
    free(large);
}
static void whose_arm_it_is(void)
{
    static const struct pull PULLS[3] = { { .bone = HEAD, .share = 0.2f }, { .bone = FORE, .share = 0.5f }, { .bone = UPPER, .share = 0.3f } };
    struct cage_inside inside = { 0 };
    const struct cage other = { .her = &her, .inside = &inside };
    carried_add(&inside.arms.points, PULLS, 1);
    carried_add(&inside.arms.points, PULLS, 3);
    check(!strcmp(cage_arm_bone(&other, 1), "Bip001 L Forearm") && !strcmp(cage_arm_bone(&other, 0), "Bip001 Head"), "a point of an arm is named after the bone that it goes with most");
    carried_free(&inside.arms.points);
}

int main(void)
{
    make_her();
    check(cage_begin(&cage, &her) && cage.trunk == SPINE, "there is a cage, and it hangs on her spine");
    size = cage.flesh.size;
    built = room_for(cage_nodes(size), sizeof *built), rest = room_for(cage_nodes(size), sizeof *rest), arms = room_for(cage.flesh.arm_points, sizeof *arms);
    place_her((struct spot){ 0 }, built);
    as_she_was_built();
    as_she_moves();
    her_arms();
    softer_outwards();
    an_arm_wholly_in_her();
    where_it_ends();
    an_edge_through_a_square();
    whose_arm_it_is();
    cage_free(&cage);
    strcpy(bones[LEFT_INNER].name, "Skn_L_Other_01"), strcpy(bones[LEFT_OUTER].name, "Skn_L_Other_04"), strcpy(bones[RIGHT_INNER].name, "Skn_R_Other_01");
    check(!cage_begin(&cage, &her) && cage.trunk == -1, "who has no such chest has no cage");
    cage_free(&cage);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
