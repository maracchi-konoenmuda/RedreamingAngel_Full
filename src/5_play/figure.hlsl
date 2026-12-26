/* figure.hlsl: a character in the colors of her textures, with no light on her yet (issue 5 brings the drawn look).
 * In:     her vertices, where her joints are, her textures and the camera, as figure.c hands them over
 * Out:    her color at each pixel
 * Test:   tests/5_play/test_dance.c */
#include "camera.hlsli"

cbuffer paint : register(b1)
{
    float4 color;        /* multiplies the texture */
    float4 piece;        /* the piece of the texture that is used: width and height, left and first row */
    uint has_back;       /* 1: from behind she has another place in the texture */
};

struct vertex            /* file_vertex in character.h */
{
    float3 position;
    float2 uv, back_uv;
    uint2 joints;        /* four numbers of 16 bits */
    float4 weights;
    float3 normal;
    float4 tangent;
    uint marks;
    float2 line_normal;
};
struct joint { float4 row[3]; };    /* from the mesh to the stage */

StructuredBuffer<vertex> vertices : register(t0);
StructuredBuffer<joint> joints : register(t1);
Texture2D<float4> colors : register(t2);
Texture2D<float4> eye_colors : register(t3);
SamplerState smooth : register(s0);

struct corner
{
    float4 place : SV_Position;
    float2 uv : UV;
    float2 back_uv : BACK_UV;
    nointerpolation uint mark : MARK;
};

corner figure_vs(uint id : SV_VertexID)
{
    vertex v = vertices[id];
    uint4 by = uint4(v.joints.x & 0xFFFF, v.joints.x >> 16, v.joints.y & 0xFFFF, v.joints.y >> 16);
    float3 place = 0;
    for (uint i = 0; i < 4; i++) {
        joint j = joints[by[i]];
        float4 from = float4(v.position, 1);
        place += v.weights[i] * float3(dot(j.row[0], from), dot(j.row[1], from), dot(j.row[2], from));
    }
    corner c;
    c.place = in_picture(place);
    c.uv = v.uv * piece.xy + piece.zw;
    c.back_uv = v.back_uv * piece.xy + piece.zw;
    c.mark = v.marks & 0xFF;
    return c;
}

/* Textures give light; the window takes colors as they are seen (sRGB). */
float3 as_seen(float3 light)
{
    light = saturate(light);
    return light <= 0.0031308 ? 12.92 * light : 1.055 * pow(light, 1 / 2.4) - 0.055;
}

float4 figure_ps(corner c, bool front : SV_IsFrontFace) : SV_Target
{
    float4 seen = colors.Sample(smooth, front || !has_back ? c.uv : c.back_uv) * color;
    return float4(as_seen(seen.rgb), seen.a);
}

/* The pieces that lie in an eye. Each is marked with one of 16 by 16 colors, the first in the last row; half is as painted. */
float4 figure_eyes_ps(corner c) : SV_Target
{
    float4 tint = eye_colors.Load(int3(c.mark & 15, 15 - (c.mark >> 4), 0));
    float4 seen = colors.Sample(smooth, c.uv) * color;
    return float4(as_seen(seen.rgb * 2 * tint.rgb), seen.a * tint.a);
}
