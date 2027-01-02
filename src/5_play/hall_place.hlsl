/* hall_place.hlsl: finishes the vertices of the dancers for rays: puts each where her joints have it, and where her outline has it, by the same sums as the plain floor.
 * In:     a part of a character, with the shapes of her face and what gives way of her in it, where its joints are, which way her head looks, and the camera
 * Out:    its vertices on the ray-traced stage
 * Test:   tests/5_play/test_hall_dancers.c */
#include "hall_layout.h"

ConstantBuffer<hall_placing> asked : register(b1);
StructuredBuffer<vertex> vertices : register(t24);
StructuredBuffer<joint> joints : register(t25);
RWStructuredBuffer<hall_placed> placed : register(u1);
ConstantBuffer<hall_dancing> dancing : register(b2);
StructuredBuffer<hall_painted> all_painted : register(t23);
StructuredBuffer<head_values> heads : register(t27);
StructuredBuffer<uint> pushed_as : register(t28);
RWStructuredBuffer<hall_pushed> pushed : register(u2);

static const float3 to_light = dancing.to_light;
static const head_values head = heads[asked.head];
#include "pose.hlsli"
#include "drawn.hlsli"
#include "drawn_face.hlsli"
#include "outline.hlsli"

hall_pushed pushed_out(vertex v, posed p, uint as)
{
    hall_pushed to = { p.place, line_normal_of(v, p) };
    if (as == PUSHED_AS_SHADE) to.at += hair_shadow_falls(marks_of(v));
    else if (as != PUSHED_NOT) {
        paint k = all_painted[as].paint;
        to.at = in_line(p.place, to.normal, marks_of(v), k.line_width, k.line_back, dancing.eye, dancing.right, dancing.up, dancing.forward, dancing.half_height);
    }
    return to;
}

[RootSignature(HALL_ROOTS)] [numthreads(HALL_PLACED_AT_ONCE, 1, 1)]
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
    pushed[asked.first + id.x] = pushed_out(v, p, pushed_as[asked.pushed_as + id.x]);
}
