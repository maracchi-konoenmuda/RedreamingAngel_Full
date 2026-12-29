/* test_cage.c: moves a made-up dancer whose chest has a cage round it, and looks whether any of its cells is turned inside out, and whether it is known when an arm is near.
 * In:     src/4_press/cage.c and what it needs
 * Out:    what was wrong; ends with 1 if anything was */
#include "../../src/4_press/unfold.c"
#include "../../src/4_press/cage.c"
#include "../shared/made_up_dancer.h"

/* ---- What is looked at ---- */

typedef float place[3];
static struct cage cage;
static struct cage_size size;
static place *built, *rest, *arms;

static void place_her(struct spot spot, place *to) { pose_place(&her, spot, &pose), cage_place(&cage, pose.places, to, arms); }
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

static void as_her_skin_folds(void)
{
    static const double FOLDED = 0.2;                        /* of 1 */
    const int all = cage_nodes(size);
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

static void touches_or_not(void)
{
    take_pose();
    place_her((struct spot){ 0 }, rest);
    check(!cage_is_touched(&cage, rest, arms), "arms held off touch nothing");
    take_pose();
    pose.placed[UPPER].position.x += 0.25f, pose.placed[UPPER].position.y -= 0.05f, pose.placed[UPPER].position.z += 0.18f;
    place_her((struct spot){ 0 }, rest);
    check(cage_is_touched(&cage, rest, arms), "an arm that is laid on her chest touches it");
    pose.placed[UPPER].position.z += 0.15f;
    place_her((struct spot){ 0 }, rest);
    check(!cage_is_touched(&cage, rest, arms), "and one before it does not");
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
int main(void)
{
    make_her();
    check(cage_begin(&cage, &her) && cage.trunk == SPINE, "there is a cage, and it hangs on her spine");
    size = cage.flesh.size;
    built = room_for(cage_nodes(size), sizeof *built), rest = room_for(cage_nodes(size), sizeof *rest), arms = room_for(cage.flesh.arm_points, sizeof *arms);
    place_her((struct spot){ 0 }, built);
    as_her_skin_folds();
    touches_or_not();
    an_arm_wholly_in_her();
    where_it_ends();
    an_edge_through_a_square();
    cage_free(&cage);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
