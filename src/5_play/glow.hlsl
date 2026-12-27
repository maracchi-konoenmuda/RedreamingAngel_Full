/* glow.hlsl: takes what glows out of the stage's picture, spreads it, and lays it over the picture.
 * In:     the stage, of whose colors the fourth says how much does not glow (look.hlsl)
 * Out:    the same light at half the size, and half of that, and so on; then all of them together, around what glows
 * Test:   tests/5_play/test_glow.c */
#include "layout.h"

struct what { uint level; };                         /* which size is read, from 0 */
ConstantBuffer<what> read : register(b0);
Texture2DMS<float4, STAGE_SAMPLES> stage : register(t15);
Texture2D<float3> sizes[GLOW_SIZES] : register(t16);
SamplerState to_edge : register(s1);

static const float SPREAD = 0.75;                    /* how much of each larger ring of light is seen in the next smaller one */
static const float STRENGTH = 0.45;                  /* of all rings together, over the picture. No measure stands behind it: it is for the eye to judge */

struct place { float4 position : SV_Position; float2 at : AT; };

/* One triangle that covers all. */
place glow_vs(uint id : SV_VertexID)
{
    place p;
    p.at = float2(id == 1 ? 2 : 0, id == 2 ? 2 : 0);
    p.position = float4(2 * p.at.x - 1, 1 - 2 * p.at.y, 0, 1);
    return p;
}

float3 at_size(float2 at) { return sizes[read.level].SampleLevel(to_edge, at, 0); }
float2 one_pixel()
{
    uint across, down;
    sizes[read.level].GetDimensions(across, down);
    return 1 / float2(across, down);
}

/* What glows, of the four pixels that become one. */
float4 glow_take_ps(place p) : SV_Target
{
    uint across, down, samples;
    stage.GetDimensions(across, down, samples);
    float3 light = 0;
    [unroll] for (uint i = 0; i < 4; i++) {
        int2 pixel = min(int2(p.position.xy) * 2 + int2(i & 1, i >> 1), int2(across, down) - 1);
        [unroll] for (uint k = 0; k < STAGE_SAMPLES; k++) {
            float4 seen = stage.Load(pixel, k);
            light += seen.rgb * (1 - seen.a);
        }
    }
    return float4(light / (4 * STAGE_SAMPLES), 1);
}

/* To half the size. The places lie so that each takes in four pixels: nothing small is missed, or it would flicker. */
float4 glow_smaller_ps(place p) : SV_Target
{
    float2 one = one_pixel();
    return float4((at_size(p.at + one * float2(-1, -1)) + at_size(p.at + one * float2(1, -1)) +
                   at_size(p.at + one * float2(-1, 1)) + at_size(p.at + one * float2(1, 1))) / 4, 1);
}

/* To twice the size, soft. */
float3 larger(float2 at)
{
    float2 one = one_pixel();
    float3 light = 0;
    [unroll] for (int y = -1; y <= 1; y++) [unroll] for (int x = -1; x <= 1; x++) light += at_size(at + one * float2(x, y)) * (2 - abs(x)) * (2 - abs(y));
    return light / 16;
}

float4 glow_larger_ps(place p) : SV_Target { return float4(SPREAD * larger(p.at), 1); }
float4 glow_lay_ps(place p) : SV_Target { return float4(saturate(STRENGTH * larger(p.at)), 1); }
