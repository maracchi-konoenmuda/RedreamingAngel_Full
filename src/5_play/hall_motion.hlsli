/* hall_motion.hlsli: where that which a ray has met was in the picture before.
 * In:     what a ray has met; the dancers' vertices and the places of the crowd, now and in the picture before
 * Out:    a place in the hall, and where in that picture it was seen
 * Test:   tests/5_play/test_hall_motion.c
 *
 * Whatever a ray can meet is followed by the data that it was put up with: of a dancer her finished vertices, of all else the matrix by which it stands. No kind needs a line of its own here. */
#ifndef HALL_MOTION_HLSLI
#define HALL_MOTION_HLSLI
#include "hall_dancers.hlsli"

StructuredBuffer<hall_stood> stood : register(t7);            /* of each that stands in the hall, by its number in the list, but not of the dancers, who come last there */
StructuredBuffer<hall_placed> placed_before : register(t8);   /* as `placed`; where nobody moved it is the same */

bool moves_by_itself(met m) { return m.any && m.kind != HALL_SET && m.kind != HALL_DARK; }

float3 was_at(met m, float3 at)
{
    if (!moves_by_itself(m)) return at;
    float3 w = float3(1 - m.inside.x - m.inside.y, m.inside);
    if (is_dancer(m)) {
        hall_hers hers = dancing.hers[m.kind - HALL_DANCERS];
        uint t = 3 * (hers.first_triangle + m.triangle_);
        uint3 i = hers.first_vertex + uint3(her_corners[t], her_corners[t + 1], her_corners[t + 2]);
        return at + (placed_before[i.x].at - placed[i.x].at) * w.x + (placed_before[i.y].at - placed[i.y].at) * w.y + (placed_before[i.z].at - placed[i.z].at) * w.z;
    }
    uint t = 3 * (first_triangles[m.kind] + m.triangle_);
    float4 own = float4(vertices[corners[t]].at * w.x + vertices[corners[t + 1]].at * w.y + vertices[corners[t + 2]].at * w.z, 1);
    hall_stood s = stood[m.instance];
    return float3(dot(s.x, own), dot(s.y, own), dot(s.z, own));
}

/* Where a place is seen, in pixels: in this picture, and in the one before. */
float2 seen_in(float3 d, float3 right, float3 up, float3 forward, float shape, float half_height)
{
    float away = max(dot(d, forward), 1e-3);
    return (float2(dot(d, right) / shape, -dot(d, up)) / (away * half_height) * 0.5 + 0.5) * float2(now.width, now.height);
}
float2 pixel_now(float3 at) { return seen_in(at - now.eye, now.right, now.up, now.forward, now.shape, now.half_height); }
float2 pixel_before(float3 at) { return seen_in(at - now.eye_before, now.right_before, now.up_before, now.forward_before, now.shape_before, now.half_height_before); }
#endif
