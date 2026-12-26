/* axes.hlsl: the axes x, y and z in the upper right corner, each with its letter at the end.
 *         They turn with the camera, and tell which way it looks.
 * In:     the camera, and the picture's size, from axes.c
 * Out:    thin lines, always of the same size
 * Test:   tests/5_play/test_axes.c */
#include "camera.hlsli"
static const float2 PICTURE = float2(own_0, own_1);    /* pixels */
static const float LETTER_SIZE = own_2;                /* pixels in one unit of the letters below */

/* In units: */
static const float LENGTH = 7;
static const float LETTER_AT = 9;         /* far enough beyond the line's end not to touch it */
static const float FROM_CORNER = 12;      /* where the axes meet; leaves room for a letter on every side */
static const float LINE_HALF = 0.18;      /* a little over 2 pixels in all on a screen of 96 dots per inch */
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

/* Lines 0 to 2 are the axes, the others the letters' strokes. */
corner axes_vs(uint id : SV_VertexID, uint number : SV_InstanceID)
{
    /* Pixels from the middle of the picture, up being more. */
    float2 from = PICTURE / 2 - FROM_CORNER * LETTER_SIZE, to = from;
    int axis = number < 3 ? int(number) : LETTERS[number - 3].axis;
    float2 points = float2(right[axis], up[axis]) * LETTER_SIZE;    /* where it goes in the picture, for each unit */
    if (number < 3) to += points * LENGTH;
    else {
        from += points * LETTER_AT + LETTERS[number - 3].from * LETTER_SIZE;
        to += points * LETTER_AT + LETTERS[number - 3].to * LETTER_SIZE;
    }
    float2 way = to - from;
    way = length(way) > 0.001 ? normalize(way) : float2(1, 0);    /* an axis seen from its end is a point */
    corner c;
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
