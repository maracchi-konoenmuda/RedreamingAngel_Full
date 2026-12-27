/* panel.hlsli: a panel over the picture, as the words and the timeline lay one.
 * In:     where it lies, and its pixels row by row, as words.c and timeline.c hand them over
 * Out:    its four corners, and which of its pixels lies at a place in the picture
 * Test:   tests/5_play/test_start.c */
#include "layout.h"

ConstantBuffer<panel_values> panel : register(b0);
StructuredBuffer<uint> pixels : register(t0);

float4 panel_corner(uint id)
{
    float2 place = (panel.corner + panel.size * float2(id & 1, id >> 1)) / panel.picture;
    return float4(place.x * 2 - 1, 1 - place.y * 2, 0, 1);
}

/* The card also works on pixels beside the panel's edges, two by two; what lies outside of the buffer must not be read. */
uint2 panel_place(float2 in_picture) { return uint2(clamp(in_picture - panel.corner, 0, panel.size - 1)); }
uint panel_pixel(uint2 at) { return pixels[at.y * uint(panel.size.x) + at.x]; }
