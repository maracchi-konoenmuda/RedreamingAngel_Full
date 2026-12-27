/* shadow.hlsl: a character as the stage's light sees her: only how far away she is.
 * In:     what figure.hlsli says
 * Out:    where each of her vertices is in the picture from the light
 * Test:   tests/5_play/test_shadow.c */
#include "figure.hlsli"
#include "shadow.hlsli"

float4 shadow_vs(uint id : SV_VertexID) : SV_Position
{
    float3 at = in_light(pose(vertices[id]).place);
    return float4(2 * at.x - 1, 1 - 2 * at.y, at.z, 1);
}
