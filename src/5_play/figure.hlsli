/* figure.hlsli: a character's vertices and material, as every shader that draws her sees them.
 * In:     her vertices, where her joints are, her material and the camera, as figure.c hands them over
 * Out:    where each vertex is on the stage, and which way it faces
 * Test:   tests/5_play/test_dance.c */
#include "camera.hlsli"

ConstantBuffer<paint> material : register(b1);
ConstantBuffer<head_values> head : register(b2);                    /* the one she has where this part belongs to it */
StructuredBuffer<vertex> vertices : register(t0);
StructuredBuffer<joint> joints : register(t1);
Texture2D<float4> textures[TEXTURES_OF_MATERIAL] : register(t2);    /* TEXTURE_COLORS and so on */
Texture2DMS<float, STAGE_SAMPLES> depths : register(t12);           /* of all that hides what is behind it, but for the outlines */
Texture2D<float> hair_shade : register(t13);                        /* where hair shades each face, as seen from straight before it: see face.hlsl */
SamplerState smooth : register(s0);
SamplerState bounded : register(s1);                                /* stops at the texture's edges */

static const float3 to_light = float3(own_0, own_1, own_2);

#include "pose.hlsli"

struct corner
{
    float4 position : SV_Position;
    sample float2 uv : UV;               /* sample: worked out for each sample of a pixel, so that what is painted and lit in steps is smooth too */
    sample float2 back_uv : BACK_UV;
    sample float3 place : PLACE;
    sample float3 normal : NORMAL;
    sample float3 tangent : TANGENT;
    sample float3 across : ACROSS;
    sample float goes_round : GOES_ROUND;       /* how far the light does here */
    nointerpolation uint4 marks : MARKS;
};

float2 in_texture(float2 uv) { return uv * material.piece.xy + material.piece.zw; }

/* Textures give light; the window takes colors as they are seen (sRGB). */
float3 as_seen(float3 light)
{
    light = saturate(light);
    return light <= 0.0031308 ? 12.92 * light : 1.055 * pow(light, 1 / 2.4) - 0.055;
}
