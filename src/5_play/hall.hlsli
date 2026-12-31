/* hall.hlsli: what every part of the hall's light uses: the set as it lies in memory, chance, small sums, and a ray that looks for something.
 * In:     the buffers that hall_draw.c binds
 * Out:    functions
 * Test:   tests/5_play/test_hall.c */
#ifndef HALL_HLSLI
#define HALL_HLSLI
#include "hall_layout.h"
#include "unit.hlsli"

ConstantBuffer<hall_frame> now : register(b0);
RaytracingAccelerationStructure around : register(t0);
StructuredBuffer<uint> first_triangles : register(t1);       /* of each kind */
StructuredBuffer<uint> corners : register(t2);               /* three for each triangle */
StructuredBuffer<uint> materials_of : register(t3);          /* one for each triangle */
StructuredBuffer<hall_vertex> vertices : register(t4);
StructuredBuffer<hall_material> materials : register(t5);
StructuredBuffer<hall_lamp> lamps : register(t6);
StructuredBuffer<uint> reach : register(t9);                 /* the lamps' shares in the light of each cell of the hall, from hall_reach.hlsl */
SamplerState goes_on : register(s0);
SamplerState stops : register(s1);

static const float PI = 3.14159265;
static const float OFF_THE_SURFACE = 0.002;    /* m; a ray begins so far from where the last one ended, or it would meet the same spot again */
static const float THIN = 1e-12;               /* triangles smaller than this have no way that they face */

float bright(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float square(float x) { return x * x; }

/* Numbers that look like chance, from 0 to 1: PCG. */
static uint chance;
uint mixed_up(uint v)
{
    v = v * 747796405u + 2891336453u;
    v = ((v >> ((v >> 28) + 4)) ^ v) * 277803737u;
    return (v >> 22) ^ v;
}
float any()
{
    chance = chance * 747796405u + 2891336453u;
    uint word = ((chance >> ((chance >> 28) + 4)) ^ chance) * 277803737u;
    return ((word >> 22) ^ word) * (1.0 / 4294967296.0);
}
/* From 0 to 1 too, but spread evenly over the samples of a pixel, also from one picture to the next, so that a few of them tell more. What is chosen by chance for the eye's own ray
 * has a row of its own each, or two choices would go together. Each row goes on by the part of a prime's root behind the point, 2, 3, 5 and so on, and from pixel to pixel by that of another: so the pixels around, that
 * hall_grain.c brings together, tell evenly much of all too, and what they say together is hardly off. */
enum { ROW_HAZE_LAMP, ROW_HAZE_PLACE, ROW_GLOW_PLACE, ROW_GLOW_UP, ROW_GLOW_TURN, ROW_LAMP, ROW_MIRROR, ROW_ON_X, ROW_ON_Y, ROW_LAMP_FAR, ROW_LAMP_X, ROW_LAMP_Y, ROW_LAMP_Z, ROWS };
static uint this_pixel, this_sample;    /* this_pixel: in the order of along() */
static bool by_chance = false;          /* true: no such order, but chance alone, as DLSS wants it */
/* The number of a pixel along a line that goes through all of them and through any small square of them at a stretch: what is spread evenly along it is so in every such square. */
uint spaced(uint a) { a = (a | a << 8) & 0x00FF00FF; a = (a | a << 4) & 0x0F0F0F0F; a = (a | a << 2) & 0x33333333; return (a | a << 1) & 0x55555555; }
uint along(uint2 pixel) { return spaced(pixel.x) | spaced(pixel.y) << 1; }

float evenly(uint row, uint which = 0, uint of = 1)    /* which: if a sample chooses so many times */
{
    if (by_chance) return any();
    static const uint STEPS[ROWS] = { 1779033703u, 3144134277u, 1013904242u, 2773480762u, 1359893119u, 2600822924u, 528734635u, 1541459225u, 3418070365u, 3814765974u, 474308610u, 1863934769u, 3645816497u };
    static const uint ASIDE[ROWS] = { 1654270250u, 2438529370u, 355462360u, 1731405415u, 2394180231u, 3675008525u, 1203062813u, 2925498710u, 3479995859u, 796084093u, 1830299338u, 2336478295u, 214214161u };
    return (mixed_up(row) + this_pixel * ASIDE[row] + (this_sample * of + which) * STEPS[row]) * (1.0 / 4294967296.0);
}
/* Picks one of several that are offered one after the other, each as often as its weight says. u: from 0 to 1; what is left of it goes on to the next. all: of the weights up to this one. */
bool picks(inout float u, float weight, float all)
{
    float part = weight / all;
    bool takes = u < part;
    u = takes ? u / part : (u - part) / max(1 - part, 1e-6);
    return takes;
}
float2 on_disc(float2 u) { float r = sqrt(u.x), a = 2 * PI * u.y; return r * float2(cos(a), sin(a)); }

float pixel_angle() { return 2 * now.half_height / now.height; }    /* how wide a pixel is, 1 m away */

float4 taken(int number, SamplerState how, float2 uv, float level)
{
    Texture2D<float4> t = ResourceDescriptorHeap[NonUniformResourceIndex(number)];
    return t.SampleLevel(how, uv, level);
}
static float finer = 0;                 /* so many sizes sharper than a pixel is wide: below 0 where each is to become several */
/* The level of a texture at which its points are as large as the pixel. spread: how much of the texture, from 0 to 1 squared, lies on a square metre.
 * It is sharp also where a surface is seen from the side: the many samples even that out. */
float level_of(int number, float spread, float metres)
{
    Texture2D<float4> t = ResourceDescriptorHeap[NonUniformResourceIndex(number)];
    float w, h;
    t.GetDimensions(w, h);
    return max(0, 0.5 * log2(max(spread * w * h, 1e-12)) + log2(metres * pixel_angle()) + finer);
}

struct met { bool any, front; float metres; uint kind, instance, triangle_; float2 inside; float3x3 turns; };    /* front: seen from its front; instance: its number in the list of all that stands there; inside: where in the triangle; turns: a way of its own shape into one of the hall */
template<typename ray_query> met met_by(ray_query q, float far)
{
    met m;
    m.any = q.CommittedStatus() == COMMITTED_TRIANGLE_HIT;
    m.front = q.CommittedTriangleFrontFace();
    m.metres = m.any ? q.CommittedRayT() : far;
    m.kind = q.CommittedInstanceID();
    m.instance = q.CommittedInstanceIndex();
    m.triangle_ = q.CommittedPrimitiveIndex();
    m.inside = q.CommittedTriangleBarycentrics();
    m.turns = (float3x3)q.CommittedObjectToWorld3x4();
    return m;
}
/* What is seen from one side alone is not met from the other. */
met nearest(float3 from, float3 way, float far, uint looks_for)
{
    RayDesc ray = { from, 0, way, far };
    RayQuery<RAY_FLAG_FORCE_OPAQUE | RAY_FLAG_CULL_BACK_FACING_TRIANGLES> q;
    q.TraceRayInline(around, RAY_FLAG_NONE, looks_for, ray);
    q.Proceed();
    return met_by(q, far);
}
bool blocked(float3 from, float3 way, float far, uint looks_for)
{
    RayDesc ray = { from, 0, way, far };
    RayQuery<RAY_FLAG_FORCE_OPAQUE | RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> q;
    q.TraceRayInline(around, RAY_FLAG_NONE, looks_for, ray);
    q.Proceed();
    return q.CommittedStatus() == COMMITTED_TRIANGLE_HIT;
}
#endif
