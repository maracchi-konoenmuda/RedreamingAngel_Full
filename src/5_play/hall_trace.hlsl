/* hall_trace.hlsl: the light of the hall as our own cleaning takes it: samples all over each pixel, gathered as long as nothing changes.
 * In:     the camera, and the light that hall_light.hlsli finds
 * Out:    for each pixel the mean of all samples that were gathered since the picture began: apart what is clear and what is grainy, and what tells light.cu which pixels belong together
 * Test:   tests/5_play/test_hall.c */
#include "hall_light.hlsli"

/* What lies in each: light_asks.h. */
RWStructuredBuffer<float4> clear_light : register(u0);
RWStructuredBuffer<float4> grainy_light : register(u3);
RWStructuredBuffer<float4> colors_seen : register(u4);
RWStructuredBuffer<float4> ways_seen : register(u5);
RWStructuredBuffer<float4> came_from : register(u6);

static const float EDGE_WIDTH = 0.9;           /* pixels: how far beside its middle a pixel looks */

/* Places in the pixel, evenly spread over its samples, and more of them near its middle. Each pixel begins somewhere else. */
float2 in_pixel(uint pixel, uint number)
{
    float2 begins = float2(mixed_up(pixel), mixed_up(pixel + 77777777)) / 4294967296.0;
    float2 u = frac(begins + number * float2(0.7548776662466927, 0.5698402909980532));
    return 0.5 + float2(u.x < 0.5 ? sqrt(2 * u.x) - 1 : 1 - sqrt(2 - 2 * u.x), u.y < 0.5 ? sqrt(2 * u.y) - 1 : 1 - sqrt(2 - 2 * u.y)) * EDGE_WIDTH;
}

[RootSignature(HALL_ROOTS)] [numthreads(HALL_GROUP, HALL_GROUP, 1)]
void trace_cs(uint3 id : SV_DispatchThreadID, uint3 group : SV_GroupID, uint thread : SV_GroupIndex)
{
    if (thread < BEAM_WORDS) seen_beams[thread] = 0;
    GroupMemoryBarrierWithGroupSync();
    find_beams(thread, way_through(group.xy * HALL_GROUP + HALL_GROUP / 2.0), length(float2(HALL_GROUP / 2 + BESIDE, HALL_GROUP / 2 + BESIDE)) * pixel_angle());
    GroupMemoryBarrierWithGroupSync();
    if (id.x >= now.width || id.y >= now.height) return;
    uint pixel = id.y * now.width + id.x;
    float3 clear = 0, at_nearest = 0;
    float4 grainy = 0, color = 0, facing = 0;
    met nearest_met = (met)0;
    nearest_met.metres = 2 * LONGEST_RAY;
    for (uint k = 0; k < now.samples; k++) {
        uint number = now.numbers_from + now.first_sample + k;
        this_pixel = along(id.xy);
        this_sample = now.followed_from + now.first_followed + k;
        chance = mixed_up(pixel ^ mixed_up(this_sample * 9781));
        sample_seen seen = light_from(now.eye, normalize(way_through(id.xy + in_pixel(pixel, number))), k < now.followed);
        color += seen.color;
        facing += seen.way;
        if (seen.first.metres < nearest_met.metres) { nearest_met = seen.first; at_nearest = seen.at; }
        if (!all(isfinite(seen.clear + seen.grainy))) continue;
        clear += seen.clear;
        grainy += float4(seen.grainy, square(bright(seen.grainy)));
    }
    /* first 0: what lies there is of another picture, and may be anything. */
#define TAKE_IN(buffer, sum, count, first) buffer[pixel] = first == 0 ? (sum) / count : lerp(buffer[pixel], (sum) / count, count / float(first + count))
    TAKE_IN(clear_light, float4(clear, 0), now.samples, now.first_sample);
    TAKE_IN(grainy_light, grainy, now.followed, now.first_followed);
    TAKE_IN(colors_seen, color, now.samples, now.first_sample);
    TAKE_IN(ways_seen, facing, now.samples, now.first_sample);

    /* The nearest thing in the pixel says where it came from. */
    float3 before = was_at(nearest_met, at_nearest);
    came_from[pixel] = float4(id.xy + pixel_before(before) - pixel_now(at_nearest), length(before - now.eye_before), length(at_nearest - now.eye) * (moves_by_itself(nearest_met) ? -1 : 1));
}
