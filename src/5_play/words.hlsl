/* words.hlsl: light words on a dark panel, over the picture.
 * In:     how much of each pixel the letters cover, and where the panel lies, from words.c
 * Out:    the panel's color at each pixel
 * Test:   tests/5_play/test_start.c */

#include "panel.hlsli"

static const float PANEL = 0.02, PANEL_COVERS = 0.75, LETTER = 0.92;

float4 words_vs(uint id : SV_VertexID) : SV_Position { return panel_corner(id); }

float4 words_ps(float4 place : SV_Position) : SV_Target
{
    uint2 at = uint2(place.xy - panel.corner);
    float letter = pixels[at.y * uint(panel.size.x) + at.x] / 255.0;
    float grey = lerp(PANEL, LETTER, letter);
    return float4(grey, grey, grey, lerp(PANEL_COVERS, 1, letter));
}
