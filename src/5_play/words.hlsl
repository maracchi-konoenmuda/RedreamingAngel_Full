/* words.hlsl: light words on a dark panel, over the picture.
 * In:     how much of each pixel the letters cover, and where the panel lies, from words.c
 * Out:    the panel's color at each pixel
 * Test:   tests/5_play/test_start.c */

cbuffer panel : register(b0)
{
    float2 corner;     /* its upper left, in pixels */
    float2 size;       /* pixels */
    float2 picture;    /* the whole picture's size, in pixels */
};
StructuredBuffer<uint> letters : register(t0);    /* row by row, 0 to 255 */

static const float PANEL = 0.02, PANEL_COVERS = 0.75, LETTER = 0.92;

float4 words_vs(uint id : SV_VertexID) : SV_Position
{
    float2 place = (corner + size * float2(id & 1, id >> 1)) / picture;
    return float4(place.x * 2 - 1, 1 - place.y * 2, 0, 1);
}

float4 words_ps(float4 place : SV_Position) : SV_Target
{
    uint2 at = uint2(place.xy - corner);
    float letter = letters[at.y * uint(size.x) + at.x] / 255.0;
    float grey = lerp(PANEL, LETTER, letter);
    return float4(grey, grey, grey, lerp(PANEL_COVERS, 1, letter));
}
