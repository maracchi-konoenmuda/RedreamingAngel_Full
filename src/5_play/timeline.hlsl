/* timeline.hlsl: colors the timeline, and lays the marker over it.
 * In:     for each pixel what lies there and how much of it letters cover, from timeline.c
 * Out:    the timeline's color at each pixel
 * Test:   tests/5_play/test_timeline.c */

#include "panel.hlsli"

static const float3 PANEL = float3(0.075, 0.080, 0.090);
static const float3 LETTERS = float3(0.86, 0.88, 0.91), QUIET_LETTERS = float3(0.62, 0.65, 0.70);
static const float3 LIT = float3(0.86, 0.89, 0.93), LIT_LETTERS = float3(0.07, 0.08, 0.09);
static const float3 MARKER = float3(1.00, 0.42, 0.16);
static const float MARKER_HALF = 1, MARKER_RIM = 2, HEAD = 5;    /* units: the line, with a dark rim, below a head */

float3 color_of(uint ground)
{
    switch (ground) {
    case GROUND_SECTION: return float3(0.170, 0.185, 0.210);
    case GROUND_FINE_LINE: return float3(0.300, 0.320, 0.350);
    case GROUND_OPEN: return float3(0.470, 0.500, 0.560);
    case GROUND_OKAYISH: return float3(0.900, 0.660, 0.220);
    case GROUND_ACCEPTED: return float3(0.300, 0.700, 0.450);
    case GROUND_NOTE: return float3(0.130, 0.140, 0.160);
    default: return PANEL;
    }
}

float4 timeline_vs(uint id : SV_VertexID) : SV_Position { return panel_corner(id); }

float4 timeline_ps(float4 place : SV_Position) : SV_Target
{
    /* The card also works on pixels beside the panel's edges, two by two; what lies outside of the buffer must not be read. */
    uint2 at = uint2(clamp(place.xy - panel.corner, 0, panel.size - 1));
    uint pixel = pixels[at.y * uint(panel.size.x) + at.x];
    uint ground = pixel >> 8;
    bool is_lit = ground == GROUND_SECTION && at.x >= uint(panel.lit.x) && at.x < uint(panel.lit.y);
    float3 letters = is_lit ? LIT_LETTERS : ground == GROUND_QUIET ? QUIET_LETTERS : LETTERS;
    float3 color = lerp(is_lit ? LIT : color_of(ground), letters, (pixel & 255) / 255.0);

    float aside = abs(at.x + 0.5 - panel.marker) / panel.unit, below = (at.y + 0.5 - panel.marker_top) / panel.unit;
    if (panel.marker >= 0 && below >= 0) {
        float half_width = max(MARKER_HALF, HEAD - below);
        if (aside < half_width) color = MARKER;
        else if (aside < half_width + MARKER_RIM - MARKER_HALF) color = PANEL;
    }
    return float4(color, 1);
}
