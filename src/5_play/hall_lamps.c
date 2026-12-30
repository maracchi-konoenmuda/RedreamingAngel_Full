/* hall_lamps.c: puts up the lamps of the hall. Places and colors of the game's own come from its file; all watts are ours, as the game counts light another way.
 * In:     those that the game has
 * Out:    these, and ours beside them
 * Test:   tests/5_play/test_hall_files.c
 *
 * Every number here is part of the design that the owner accepted on 29 December 2026; that the two lamps from behind are not mirrored was decided on the same day. */
#include "hall_lamps.h"

static const float PI = 3.14159265f;
static const float3 PINK = HALL_PINK, CYAN = HALL_CYAN, VIOLET = HALL_VIOLET, WHITE = { 1, 0.93f, 0.96f }, COLD = { 0.62f, 0.8f, 1 };
static const float WATTS_OF_SPOT = 1600, WATTS_OF_POINT = 90, WATTS_OF_POINT_BEHIND = 260;    /* for one of the game's own measure */
static const float WIDEST = 150;                                                             /* degrees; wider ones would hardly be cones */
enum { FROM_THE_TRUSS = 12, FROM_THE_FLOOR = 8 };                                            /* moving heads */

struct cone { float3 to; float opens, soft; };    /* degrees; soft: the share of it in which its edge fades */

static void put(struct hall_list *lamps, float3 at, const struct cone *cone, float3 color, float watts, float radius, bool mirrored)
{
    const float strength = watts / (4 * PI);
    struct hall_lamp l = { .at = at, .radius = radius, .cos_half = -2, .strength = { color.x * strength, color.y * strength, color.z * strength }, .edge = 1, .mirrored = mirrored };
    if (cone) {
        l.way = unit_vector(way_between(at, cone->to));
        l.cos_half = cosf(cone->opens * PI / 360);
        l.edge = 1 / fmaxf((1 - l.cos_half) * cone->soft, 1e-6f);
    }
    hall_add(lamps, &l, 1, sizeof l);
}

static void put_on_the_dancers(struct hall_list *lamps)
{
    const float3 middle = { 0, 1, 0 }, higher = { 0, 1.2f, 0 };
    put(lamps, (float3){ 9, 13, 17 }, &(struct cone){ middle, 32, 0.6f }, WHITE, 26000, 0.8f, false);    /* the key light; mirrored it would be a white blob on the floor */
    put(lamps, (float3){ -11, 9, 16 }, &(struct cone){ middle, 36, 0.8f }, COLD, 9000, 1.2f, false);
    put(lamps, (float3){ 9, 11, -13 }, &(struct cone){ higher, 26, 0.4f }, PINK, 40000, 0.4f, false);    /* these two from behind. Mirrored they would be two white blobs in front, seen from where the camera starts */
    put(lamps, (float3){ -9, 11, -13 }, &(struct cone){ higher, 26, 0.4f }, CYAN, 32000, 0.4f, false);
}

static void put_the_games(struct hall_list *lamps, const struct hall_rig *rig)
{
    for (int i = 0; i < rig->lamp_count; i++) {
        const struct rig_lamp *l = &rig->lamps[i];
        if (l->to_all_sides) put(lamps, l->at, NULL, l->at.x > 0 ? PINK : VIOLET, l->intensity * (l->behind ? WATTS_OF_POINT_BEHIND : WATTS_OF_POINT), 0.4f, true);
        else put(lamps, l->at, &(struct cone){ { l->at.x + l->way.x, l->at.y + l->way.y, l->at.z + l->way.z }, fminf(l->opens, WIDEST), 0.5f }, l->color, l->intensity * WATTS_OF_SPOT, 0.5f, true);
    }
}

static void put_beams(struct hall_list *lamps)
{
    const float3 by_turns[3] = { PINK, CYAN, VIOLET };
    for (int i = 0; i < FROM_THE_TRUSS; i++) {    /* over the audience, spread like a fan */
        const float x = (FROM_THE_TRUSS - 1) / 2.0f - i, aside = fabsf(x);
        put(lamps, (float3){ x * 4.2f, 21 - aside * 0.7f, aside * 0.9f - 24 }, &(struct cone){ { x * 5.5f, 5 + aside * 0.8f, 34 }, 4, 0.15f }, by_turns[i % 3], 1100000, 0.06f, true);
    }
    for (int i = 0; i < FROM_THE_FLOOR; i++) {
        const float x = (FROM_THE_FLOOR - 1) / 2.0f - i;
        put(lamps, (float3){ x * 5.2f, 0.4f, fabsf(x) * 1.6f - 17 }, &(struct cone){ { x * 10.5f, 26, -6 }, 4, 0.15f }, i % 2 ? PINK : CYAN, 600000, 0.06f, true);
    }
}

void hall_lamps_put(struct hall_list *lamps, const struct hall_rig *rig)
{
    put_on_the_dancers(lamps);
    put_the_games(lamps, rig);
    put_beams(lamps);
}
