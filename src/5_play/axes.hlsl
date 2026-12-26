/* axes.hlsl: the axes x, y and z from the middle of the stage, 1 m long, each with its letter at the end.
 * In:     the camera, and the picture's size, from axes.c
 * Out:    thin lines, as wide near as far
 * Test:   tests/5_play/test_axes.c */
#include "camera.hlsli"
static const float2 PICTURE = float2(own_0, own_1);    /* pixels */
static const float LETTER_SIZE = own_2;                /* pixels in one unit of the letters below */

static const float LETTER_AT = 1.12;      /* m; far enough beyond the line's end not to touch it */
static const float LINE_HALF = 0.18;      /* units; a little over 2 pixels in all on a screen of 96 dots per inch */
static const float SOFT = 1;              /* pixels beyond the line, for its soft edge */

/* The usual colors of the three, light enough for the dark floor. */
static const float3 COLORS[3] = { float3(0.92, 0.28, 0.28), float3(0.30, 0.80, 0.30), float3(0.30, 0.52, 1) };

/* Letters are strokes between places in a box from -1 to 1. */
struct stroke { int axis; float2 from, to; };
static const stroke LETTERS[8] = {
    { 0, float2(-0.7, 1), float2(0.7, -1) }, { 0, float2(0.7, 1), float2(-0.7, -1) },
    { 1, float2(-0.7, 1), float2(0, 0) }, { 1, float2(0.7, 1), float2(0, 0) }, { 1, float2(0, 0), float2(0, -1) },
    { 2, float2(-0.7, 1), float2(0.7, 1) }, { 2, float2(0.7, 1), float2(-0.7, -1) }, { 2, float2(-0.7, -1), float2(0.7, -1) },
};

struct corner
{
    float4 place : SV_Position;
    noperspective float beside : BESIDE;    /* pixels from the line's middle */
    nointerpolation float3 color : COLOR;
};

float2 pixels(float4 place) { return place.xy / place.w * PICTURE / 2; }

/* Lines 0 to 2 are the axes, the others the letters' strokes. */
corner axes_vs(uint id : SV_VertexID, uint number : SV_InstanceID)
{
    corner c = (corner)0;
    c.place = float4(0, 0, -1, 1);          /* outside the picture, for what is behind the camera */
    float2 from, to;
    int axis = number;
    if (number < 3) {
        float4 a = in_picture(0), b = in_picture(float3(axis == 0, axis == 1, axis == 2));
        if (a.z <= 0 && b.z <= 0) return c;
        if (a.z < 0) a = lerp(a, b, a.z / (a.z - b.z));    /* only the part before the camera */
        if (b.z < 0) b = lerp(b, a, b.z / (b.z - a.z));
        from = pixels(a);
        to = pixels(b);
    } else {
        stroke s = LETTERS[number - 3];
        axis = s.axis;
        float4 middle = in_picture(LETTER_AT * float3(axis == 0, axis == 1, axis == 2));
        if (middle.z <= 0) return c;
        from = pixels(middle) + s.from * LETTER_SIZE;
        to = pixels(middle) + s.to * LETTER_SIZE;
    }
    float2 way = to - from;
    way = length(way) > 0.001 ? normalize(way) : float2(1, 0);    /* an axis seen from its end is a point */
    float half_width = LINE_HALF * LETTER_SIZE + SOFT;
    c.beside = id & 2 ? half_width : -half_width;
    float2 place = (id & 1 ? to + way * SOFT : from - way * SOFT) + float2(-way.y, way.x) * c.beside;
    c.place = float4(place * 2 / PICTURE, 0, 1);
    c.color = COLORS[axis];
    return c;
}

float4 axes_ps(corner c) : SV_Target
{
    return float4(c.color, saturate(LINE_HALF * LETTER_SIZE + SOFT / 2 - abs(c.beside)));
}
