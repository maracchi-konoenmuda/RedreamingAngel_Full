/* surface.hlsl: works out the finer surface of a part in the pose of this picture: first where each spot is, then all that a vertex says, for each point.
 * In:     the part's vertices and joints, its curved patches and the points on them, as surface.c hands them over
 * Out:    vertices that stand on the stage already, for all layers that draw her
 * Test:   tests/5_play/test_surface.c
 *
 * The place is worked out once for each spot, and not for each point: so points that lie at one spot are at the very same place, and no pixel shows between them. */
#include "layout.h"
#include "round.hlsli"

cbuffer about : register(b0) { surface_values part; };
StructuredBuffer<vertex> vertices : register(t0);
StructuredBuffer<joint> joints : register(t1);
StructuredBuffer<round_triangle> triangles : register(t2);
StructuredBuffer<round_point> points : register(t3);
StructuredBuffer<uint> says : register(t4);             /* of each spot that this part says the place of, by which of its points */
StructuredBuffer<spot_shift> shifts : register(t5);     /* of each spot of the figure, if part.shifted */
RWStructuredBuffer<float3> places : register(u0);       /* of each spot of the figure */
RWStructuredBuffer<vertex> placed : register(u1);       /* of each point of the part */

float3 unit(float3 v) { return v / max(length(v), 1e-9); }    /* a bone without any size leaves nothing of it */

float3x4 to_stage(vertex v)
{
    uint4 by = uint4(v.joints.x & 0xFFFF, v.joints.x >> 16, v.joints.y & 0xFFFF, v.joints.y >> 16);
    float3x4 sum = 0;
    [unroll] for (uint i = 0; i < 4; i++) {
        rows r = joints[by[i]].to_stage;
        sum += v.weights[i] * float3x4(r.row[0], r.row[1], r.row[2]);
    }
    return sum;
}

[numthreads(SURFACE_GROUP, 1, 1)]
void spots_cs(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= part.count) return;
    round_point p = points[says[id.x]];
    round_triangle t = triangles[p.triangle_of];
    float3 at[3], way[6];
    uint kind[6];
    [unroll] for (uint i = 0; i < 3; i++) {
        vertex v = vertices[t.corner[i]];
        float3x4 m = to_stage(v);
        at[i] = mul(m, float4(v.position, 1));
        [unroll] for (uint e = 2 * i; e < 2 * i + 2; e++) { way[e] = unit(mul((float3x3)m, t.end[e].way)); kind[e] = t.end[e].kind; }
    }
    float3 place = round_place(at, way, kind, p.share.x, p.share.y);
    if (part.shifted) place += shifts[part.first_spot + id.x].by;
    places[part.first_spot + id.x] = place;
}

uint mixed_mark(uint3 of_corners, uint moved_by, float3 share) { return (uint)round(dot(float3((of_corners >> moved_by) & 0xFF), share)) << moved_by; }

/* What is not her place is mixed by the shares, so that light and texture look as on the flat triangle. */
[numthreads(SURFACE_GROUP, 1, 1)]
void points_cs(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= part.count) return;
    round_point p = points[id.x];
    uint3 corner = triangles[p.triangle_of].corner;
    float3 share = float3(p.share, 1 - p.share.x - p.share.y);
    float most = max(share.x, max(share.y, share.z));
    vertex to = (vertex)0;
    uint3 marks = 0;
    [unroll] for (uint i = 0; i < 3; i++) {
        vertex v = vertices[corner[i]];
        float3x3 m = (float3x3)to_stage(v);
        to.uv += v.uv * share[i];
        to.back_uv += v.back_uv * share[i];
        to.normal += unit(mul(m, v.normal)) * share[i];
        to.tangent.xyz += unit(mul(m, v.tangent.xyz)) * share[i];
        if (share[i] == most) to.tangent.w = v.tangent.w;
        to.line_normal += v.line_normal * share[i];
        marks[i] = v.marks;
    }
    if (part.shifted) to.normal = unit(unit(to.normal) + shifts[p.spot].tips);
    to.position = places[p.spot];
    to.weights = float4(1, 0, 0, 0);                    /* of the one joint that surface.c gives it, which leaves it where it is */
    to.marks = mixed_mark(marks, 0, share) | mixed_mark(marks, 8, share) | (marks[0] & 0xFF0000) | mixed_mark(marks, 24, share);    /* the third is no amount, but says what kind of thing it is */
    placed[id.x] = to;
}
