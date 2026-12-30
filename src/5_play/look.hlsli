/* look.hlsli: what the drawn look of bodies has in common with that of faces: the formulas of drawn.hlsli, and those of outline.hlsli.
 * In:     what figure.hlsli says
 * Out:    the color of an outline
 * Test:   tests/5_play/test_look.c */
#include "figure.hlsli"
#include "drawn.hlsli"
#include "outline.hlsli"

/* ---- The outline ---- */

struct line_corner
{
    float4 position : SV_Position;
    sample float2 uv : UV;
    sample float3 normal : NORMAL;
    nointerpolation uint4 marks : MARKS;
};

float3 line_round(line_corner c, float3 color, float3 of_stuff) { return line_color_at(c.normal, forward, color, of_stuff, material.color.rgb); }
