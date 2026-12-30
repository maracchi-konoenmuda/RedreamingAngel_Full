/* hall_reach.c: finds out which lamps can light which part of the hall, so that no light is asked for where a lamp cannot send any.
 * In:     the lamps
 * Out:    for each cell of the hall a bit for each lamp
 * Test:   tests/5_play/test_hall.c
 *
 * Only the way that a lamp opens counts, not what stands between: a lamp that is left out would have given nothing there, so no picture changes by it.
 * A cell is taken as the ball round it, and a lamp as large as it is. A cone that is to hold every ball whose edge it touches is the same cone, begun a little further back. */
#include "hall_reach.h"

/* s: the sine of half the angle by which the lamp opens. */
static bool reaches(const struct hall_lamp *l, float s, float3 middle, float radius)
{
    const float back = radius / s;
    const float3 from = { l->at.x - l->way.x * back, l->at.y - l->way.y * back, l->at.z - l->way.z * back }, to = way_between(from, middle);
    return dot(to, l->way) >= l->cos_half * vector_length(to);
}

void hall_reach_find(struct hall_list *reach, const struct hall_list *lamps)
{
    static const float ROUND_A_CELL = 0.8661f * HALL_CELL;    /* m; half of its longest diagonal */
    const uint words = HALL_LAMP_WORDS((uint)lamps->count);
    const struct hall_lamp *l = lamps->at;
    uint *of = hall_add(reach, NULL, (size_t)HALL_CELLS_ACROSS * HALL_CELLS_UP * HALL_CELLS_ACROSS * words, sizeof *of);
    for (uint i = 0; i < lamps->count; i++, l++) {
        const bool everywhere = l->cos_half <= 0;             /* it opens by more than half of all ways */
        const float s = everywhere ? 1 : sqrtf(1 - l->cos_half * l->cos_half);
        uint *cell = of + i / 32;
        for (int z = 0; z < HALL_CELLS_ACROSS; z++) for (int y = 0; y < HALL_CELLS_UP; y++) for (int x = 0; x < HALL_CELLS_ACROSS; x++, cell += words) {
            const float3 middle = { HALL_CELLS_FROM + (x + 0.5f) * HALL_CELL, HALL_CELLS_LOW + (y + 0.5f) * HALL_CELL, HALL_CELLS_FROM + (z + 0.5f) * HALL_CELL };
            if (everywhere || reaches(l, s, middle, ROUND_A_CELL + l->radius)) *cell |= 1u << i % 32;
        }
    }
}
