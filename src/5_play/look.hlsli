/* look.hlsli: what the drawn look of bodies has in common with that of faces: the formulas of drawn.hlsli, and the color of outlines.
 * In:     what figure.hlsli says
 * Out:    the color of an outline
 * Test:   tests/5_play/test_look.c
 *
 * The formulas are the game's, as the earlier viewer has them. */
#include "figure.hlsli"
#include "drawn.hlsli"

/* ---- The outline ---- */

struct line_corner
{
    float4 position : SV_Position;
    sample float2 uv : UV;
    sample float3 normal : NORMAL;
    nointerpolation uint4 marks : MARKS;
};

float3 line_round(line_corner c, float3 color, float3 of_stuff)
{
    /* The line is her far side: turned to the camera, it is lit as what it goes round. */
    float3 normal = unit(c.normal - 2 * dot(c.normal, forward) * forward);
    float lit = saturate(10 * (dot(normal, to_light) - 0.28));
    return LINE_TINT * of_stuff * material.color.rgb * line_on(color, lit) * (min(LIGHT, 1) + LIGHT_EVERYWHERE);
}
