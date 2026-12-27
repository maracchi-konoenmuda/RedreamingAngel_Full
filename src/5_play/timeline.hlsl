/* timeline.hlsl: colors the timeline, and lays the marker over it.
 * In:     for each pixel what lies there and how much of it letters cover, from timeline.c
 * Out:    the timeline's color at each pixel
 * Test:   tests/5_play/test_timeline.c */

cbuffer panel : register(b0)
{
    float2 corner;       /* its upper left, in pixels */
    float2 size;         /* pixels */
    float2 picture;      /* the whole picture's size, in pixels */
    float2 lit;          /* from where to where the current section goes; pixels from the panel's left */
    float marker;        /* the current moment, in pixels from the panel's left; below 0 there is none */
    float marker_top;    /* pixels from the panel's top */
    float unit;          /* how many pixels a pixel of an ordinary screen has here */
};
StructuredBuffer<uint> pixels : register(t0);    /* row by row; letters in the lowest 8 bits, above them what lies there */

/* As in timeline.c, and in the order there. */
static const float3 GROUNDS[] = {
    float3(0.075, 0.080, 0.090),    /* the panel */
    float3(0.075, 0.080, 0.090),    /* the panel, under quieter letters */
    float3(0.170, 0.185, 0.210),    /* a section */
    float3(0.300, 0.320, 0.350),    /* fine lines */
    float3(0.470, 0.500, 0.560),    /* open */
    float3(0.900, 0.660, 0.220),    /* okayish */
    float3(0.300, 0.700, 0.450),    /* accepted */
    float3(0.130, 0.140, 0.160),    /* the note at the mouse */
};
static const float3 LETTERS = float3(0.86, 0.88, 0.91), QUIET_LETTERS = float3(0.62, 0.65, 0.70);
static const float3 LIT = float3(0.86, 0.89, 0.93), LIT_LETTERS = float3(0.07, 0.08, 0.09);
static const float3 MARKER = float3(1.00, 0.42, 0.16);
static const float MARKER_HALF = 1, MARKER_RIM = 2, HEAD = 5;    /* units: the line, with a dark rim, below a head */

float4 timeline_vs(uint id : SV_VertexID) : SV_Position
{
    float2 place = (corner + size * float2(id & 1, id >> 1)) / picture;
    return float4(place.x * 2 - 1, 1 - place.y * 2, 0, 1);
}

float4 timeline_ps(float4 place : SV_Position) : SV_Target
{
    /* The card also works on pixels beside the panel's edges, two by two; what lies outside of the buffer must not be read. */
    uint2 at = uint2(clamp(place.xy - corner, 0, size - 1));
    uint pixel = pixels[at.y * uint(size.x) + at.x];
    uint ground = pixel >> 8;
    bool is_lit = ground == 2 && at.x >= uint(lit.x) && at.x < uint(lit.y);
    float3 letters = is_lit ? LIT_LETTERS : ground == 1 ? QUIET_LETTERS : LETTERS;
    float3 color = lerp(is_lit ? LIT : GROUNDS[ground], letters, (pixel & 255) / 255.0);

    float aside = abs(at.x + 0.5 - marker) / unit, below = (at.y + 0.5 - marker_top) / unit;
    if (marker >= 0 && below >= 0) {
        float half_width = max(MARKER_HALF, HEAD - below);
        if (aside < half_width) color = MARKER;
        else if (aside < half_width + MARKER_RIM - MARKER_HALF) color = GROUNDS[0];
    }
    return float4(color, 1);
}
