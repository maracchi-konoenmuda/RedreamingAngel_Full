/* pose.hlsli: puts a vertex of a character on the stage as her joints have it: the one sum by which both the plain floor and the ray-traced stage pose her.
 * In:     a vertex; and "joints", a StructuredBuffer<joint> of its part that whoever includes this has bound before
 * Out:    where the vertex is on the stage, and which way it faces
 * Test:   tests/5_play/test_hall_dancers.c */
#include "unit.hlsli"

struct posed { float3 place, normal, tangent, across; };            /* across: the way v grows */

uint4 marks_of(vertex v) { return (v.marks >> uint4(0, 8, 16, 24)) & 0xFF; }

posed pose(vertex v)
{
    uint4 by = uint4(v.joints.x & 0xFFFF, v.joints.x >> 16, v.joints.y & 0xFFFF, v.joints.y >> 16);
    float3x4 to_stage = 0;
    [unroll] for (uint i = 0; i < 4; i++) {
        rows r = joints[by[i]].to_stage;
        to_stage += v.weights[i] * float3x4(r.row[0], r.row[1], r.row[2]);
    }
    posed p;
    p.place = mul(to_stage, float4(v.position, 1));
    p.normal = unit(mul((float3x3)to_stage, v.normal));
    p.tangent = unit(mul((float3x3)to_stage, v.tangent.xyz));
    p.across = cross(p.normal, p.tangent) * v.tangent.w;
    return p;
}
