/* hall_place.hlsl: finishes the vertices of the dancers for rays: puts each where her joints have it, by the same sum as the plain floor.
 * In:     a part of a character, with the shapes of her face and what gives way of her in it, and where its joints are
 * Out:    its vertices on the ray-traced stage
 * Test:   tests/5_play/test_hall_dancers.c */
#include "hall_layout.h"

ConstantBuffer<hall_placing> asked : register(b1);
StructuredBuffer<vertex> vertices : register(t24);
StructuredBuffer<joint> joints : register(t25);
RWStructuredBuffer<hall_placed> placed : register(u1);

#include "pose.hlsli"

[RootSignature(HALL_ROOTS)] [numthreads(64, 1, 1)]
void place_cs(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= asked.count) return;
    vertex v = vertices[id.x];
    posed p = pose(v);
    hall_placed to;
    to.at = p.place;
    to.normal = p.normal;
    to.tangent = p.tangent;
    to.v_goes = v.tangent.w;
    to.uv = v.uv;
    to.back_uv = v.back_uv;
    to.marks = v.marks;
    placed[asked.first + id.x] = to;
}
