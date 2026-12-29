/* made_up_arm.h: an arm that is laid into the chest of the dancer of tests/shared/made_up_dancer.h, as deep as one likes, and how deep any spot of what is drawn of her is in it then.
 * In:     the cage round her
 * Out:    the places of nodes and arms, and that depth
 * Test:   tests/4_press/test_drawn.c, tests/4_press/test_evened.c */
#pragma once
#include "../../src/4_press/unfold.c"
#include "../../src/4_press/cage.c"
#include "../shared/made_up_dancer.h"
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
static bool all_still(void) { for (int n = 0; n < node_count; n++) if (goes[n][0] || goes[n][1] || goes[n][2]) return false; return true; }

static void lay_her(void)                                    /* the cage round her, and room for all of it */
{
    make_her();
    check(cage_begin(&cage, &her), "a cage can be laid round her");
    node_count = cage_nodes(cage.flesh.size), column_count = cage.flesh.size.wide * cage.flesh.size.high;
    rest = room_for(node_count, sizeof *rest), goes = room_for(node_count, sizeof *goes), built_arms = room_for(cage.flesh.arm_points, sizeof *arms), arms = room_for(cage.flesh.arm_points, sizeof *arms);
    cage_place(&cage, pose.places, rest, built_arms);
}
