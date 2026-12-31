/* hall_finish.hlsl: from light to a picture: what is very bright glows a little, and the numbers become what a screen takes.
 * In:     the light without grain, in a buffer or in a picture; a stack of ever smaller pictures for the glow
 * Out:    the picture
 * Test:   tests/5_play/test_hall_glow.c */
#include "hall_layout.h"

ConstantBuffer<hall_finish> asked : register(b1);
RWStructuredBuffer<float4> light : register(u0);

static const float GLOWS_FROM = 0.85, GLOW = 0.5;      /* how bright something is that glows, and how strong the glow is: accepted by the owner on 29 December 2026 */
static const float BRIGHTEST = 30;                     /* or one speck would light up all around it */

float3 light_at(uint2 p)
{
    if (!asked.light) return light[p.y * asked.width + p.x].rgb;
    RWTexture2D<float4> enlarged = ResourceDescriptorHeap[asked.light];
    return enlarged[p].rgb;
}

uint2 size_of(RWTexture2D<float4> t) { uint2 s; t.GetDimensions(s.x, s.y); return s; }
float brightest(float3 c) { return max(c.r, max(c.g, c.b)); }

/* Between the four pixels round a place. */
float4 between(RWTexture2D<float4> t, float2 at, uint2 size)
{
    at = clamp(at - 0.5, 0, size - 1.0);
    uint2 a = uint2(at), b = min(a + 1, size - 1);
    float2 f = at - a;
    return lerp(lerp(t[a], t[uint2(b.x, a.y)], f.x), lerp(t[uint2(a.x, b.y)], t[b], f.x), f.y);
}

/* What glows, at half the size. */
[RootSignature(HALL_ROOTS)] [numthreads(8, 8, 1)]
void take_cs(uint3 id : SV_DispatchThreadID)
{
    RWTexture2D<float4> to = ResourceDescriptorHeap[asked.to];
    if (any(id.xy >= size_of(to))) return;
    float3 sum = 0;
    float all = 0;
    for (uint i = 0; i < 4; i++) {
        uint2 p = min(id.xy * 2 + uint2(i & 1, i >> 1), uint2(asked.width, asked.height) - 1);
        float3 c = min(light_at(p), BRIGHTEST);
        float top = brightest(c);
        c *= max(top - GLOWS_FROM, 0) / max(top, 1e-4);
        float w = 1 / (1 + brightest(c));
        sum += c * w;
        all += w;
    }
    to[id.xy] = float4(sum / all, 1);
}

[RootSignature(HALL_ROOTS)] [numthreads(8, 8, 1)]
void smaller_cs(uint3 id : SV_DispatchThreadID)
{
    RWTexture2D<float4> from = ResourceDescriptorHeap[asked.from], to = ResourceDescriptorHeap[asked.to];
    uint2 size = size_of(from);
    if (any(id.xy >= size_of(to))) return;
    static const float K[3] = { 0.25, 0.5, 0.25 };
    float4 sum = 0;
    for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) sum += between(from, id.xy * 2 + 1.0 + float2(x, y), size) * K[x + 1] * K[y + 1];
    to[id.xy] = sum;
}

[RootSignature(HALL_ROOTS)] [numthreads(8, 8, 1)]
void larger_cs(uint3 id : SV_DispatchThreadID)
{
    RWTexture2D<float4> from = ResourceDescriptorHeap[asked.from], to = ResourceDescriptorHeap[asked.to];
    if (any(id.xy >= size_of(to))) return;
    to[id.xy] = to[id.xy] + between(from, (id.xy + 0.5) * 0.5, size_of(from));
}

[RootSignature(HALL_ROOTS)] [numthreads(8, 8, 1)]
void lay_cs(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= asked.width || id.y >= asked.height) return;
    RWTexture2D<float4> glow = ResourceDescriptorHeap[asked.from];
    RWTexture2D<unorm float4> to = ResourceDescriptorHeap[asked.to];
    float3 c = saturate(light_at(id.xy) + between(glow, (id.xy + 0.5) * 0.5, size_of(glow)).rgb * GLOW / asked.glows);
    c = select(c <= 0.0031308, 12.92 * c, 1.055 * pow(c, 1 / 2.4) - 0.055);
    uint n = id.x * 1664525u + id.y * 22695477u;    /* a little chance, so that slow changes show no steps */
    n ^= n >> 15;
    n *= 2654435761u;
    c += ((n >> 16) / 65536.0 - 0.5) / 255;
    to[id.xy] = float4(saturate(c), 1);
}

/* The light in the buffer is added to that in a picture. */
[RootSignature(HALL_ROOTS)] [numthreads(8, 8, 1)]
void pour_cs(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= asked.width || id.y >= asked.height) return;
    RWTexture2D<float4> to = ResourceDescriptorHeap[asked.to];
    to[id.xy] = float4(to[id.xy].rgb + light[id.y * asked.width + id.x].rgb, 1);
}
