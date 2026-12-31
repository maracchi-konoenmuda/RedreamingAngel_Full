/* hall_reach.hlsl: finds out once how much light each lamp brings into each cell of the hall, past all of the set that stands between. By that hall_surface.hlsli asks the lamps that matter there.
 * In:     the set, without crowd and dancers; the lamps
 * Out:    for each cell the shares of all lamps, summed up one after another; a lamp whose cone does not touch the cell has none. After all cells a bit for each lamp that lights any of the haze
 * Test:   tests/5_play/test_hall.c */
#include "hall_surface.hlsli"

RWStructuredBuffer<uint> found : register(u0);

static const uint LOOKS = 16;                  /* from places in the cell to places on the lamp */
static const float HIDDEN_COUNTS = 0.05;       /* a lamp that none of them saw may still light a corner of the cell: it is asked as seldom as if it had this part of its strength */
static const float TOUCHED_COUNTS = 0.001;     /* and one whose cone only touches the cell this part */
static const float NEAR = 0.5;                 /* m; nearer to a lamp its light counts as there, or it would leave nothing for the others */
static const float ROUND_A_CELL = 0.8661 * HALL_CELL;    /* m; half of the longest way through it */
static const uint ALL = 0xFFFF;                /* of the shares of a cell together: 16 bits hold them */

groupshared float brings[HALL_MOST_LAMPS];     /* 0: its light cannot get there. Below 0: the set hides it, as far as LOOKS can tell */

/* The cell as the ball round it, and the lamp as large as it is. A cone that holds every ball whose edge it touches is the same cone, begun a little further back. */
bool touches(hall_lamp l, float3 middle)
{
    if (l.cos_half <= 0) return true;
    float3 to = middle - (l.at - l.way * ((ROUND_A_CELL + l.radius) / sqrt(1 - l.cos_half * l.cos_half)));
    return dot(to, l.way) >= l.cos_half * length(to);
}

float brought(hall_lamp l, float3 corner)
{
    float3 to_middle = corner + 0.5 * HALL_CELL - l.at;
    float seen = 0, open = 0, all = bright(l.strength);
    for (uint i = 0; i < LOOKS; i++) {
        float3 from = corner + float3(any(), any(), any()) * HALL_CELL, to = l.at + in_ball(float4(any(), any(), any(), any())) * l.radius - from;
        float d2 = max(dot(to, to), 1e-4), d = sqrt(d2), gives = opening(l, -to / d) / max(d2, NEAR * NEAR);
        open += gives;
        if (gives > 0 && !blocked(from, to / d, d - 0.01, SEES_SET)) seen += gives;
    }
    all *= max(seen, HIDDEN_COUNTS * open) / LOOKS + TOUCHED_COUNTS / max(dot(to_middle, to_middle), NEAR * NEAR);
    return seen > 0 ? all : -all;
}

/* A group for each cell; its threads share the lamps among them. */
[RootSignature(HALL_ROOTS)] [numthreads(HALL_LAMPS_AT_ONCE, 1, 1)]
void reach_cs(uint3 group : SV_GroupID, uint thread : SV_GroupIndex)
{
    const uint number = group.y * HALL_CELLS_ACROSS * HALL_CELLS_UP + group.x;
    const float3 corner = float3(HALL_CELLS_FROM, HALL_CELLS_LOW, HALL_CELLS_FROM) + float3(number % HALL_CELLS_ACROSS, number / HALL_CELLS_ACROSS % HALL_CELLS_UP, group.y) * HALL_CELL;
    for (uint i = thread; i < now.lamps; i += HALL_LAMPS_AT_ONCE) {
        chance = mixed_up(number * HALL_MOST_LAMPS + i);
        brings[i] = touches(lamps[i], corner + 0.5 * HALL_CELL) ? brought(lamps[i], corner) : 0;
        if (brings[i] > 0 && all(corner < now.haze_to) && all(corner + HALL_CELL > now.haze_from)) InterlockedOr(found[HALL_CELLS * HALL_REACH_WORDS(now.lamps) + i / 32], 1u << i % 32);
    }
    GroupMemoryBarrierWithGroupSync();
    if (thread > 0) return;
    float together = 0;
    for (uint k = 0; k < now.lamps; k++) together += abs(brings[k]);
    uint sum = 0, two = 0;
    for (uint l = 0; l < now.lamps; l++) {
        if (brings[l] != 0) sum += 1 + uint(abs(brings[l]) / together * (ALL - now.lamps));
        two |= sum << 16 * (l & 1);
        if ((l & 1) || l + 1 == now.lamps) { found[number * HALL_REACH_WORDS(now.lamps) + l / 2] = two; two = 0; }
    }
}
