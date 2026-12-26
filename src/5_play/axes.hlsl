/* axes.hlsl: a ball in the upper right corner that turns with the camera, and tells which way it looks.
 *         On it are the ends of the axes x, y and z with their letters, and a ring round each axis.
 * In:     the camera, and the picture's size, from axes.c
 * Out:    the ball, always of the same size
 * Test:   tests/5_play/test_axes.c */
#include "camera.hlsli"
static const float2 PICTURE = float2(own_0, own_1);    /* pixels */
static const float SCALE = own_2;                      /* 1 on a screen of 96 dots per inch, on which the pixels below count */

static const float FROM_CORNER = 84;      /* the ball's middle; leaves some room beside the small balls */
static const float BALL = 56;             /* its radius */
static const float END = 11;              /* the radius of the small balls that carry the letters */
static const float LETTER = 5.5;          /* from a letter's middle to its top */
static const float LINE_HALF = 1.2, RING_HALF = 0.7, LETTER_HALF = 0.9;    /* half as wide as the lines are */

/* The usual colors of the three, light enough for dark letters. */
static const float3 COLORS[3] = { float3(0.95, 0.36, 0.36), float3(0.40, 0.84, 0.40), float3(0.40, 0.62, 1) };
static const float3 LETTER_COLOR = 0.05;
static const float DARK_SIDE = 0.13, LIT_SIDE = 0.36, BALL_COVERS = 0.92;    /* greys of the ball; the stage shimmers through */
static const float RING_NEAR = 0.55, RING_FAR = 0.16;                        /* rings on the ball's back are only hinted at */
static const float STEEPEST = 4;                                              /* where the surface is seen 15 degrees from its side */
static const float FAR_END = 0.4;                                            /* so are the axes that point away */
static const float3 LIGHT = normalize(float3(-0.45, 0.65, 0.6));             /* from the upper left, before the ball */

/* Letters are strokes between places in a box from -1 to 1. */
struct stroke { int axis; float2 from, to; };
static const stroke LETTERS[8] = {
    { 0, float2(-0.7, 1), float2(0.7, -1) }, { 0, float2(0.7, 1), float2(-0.7, -1) },
    { 1, float2(-0.7, 1), float2(0, 0) }, { 1, float2(0.7, 1), float2(0, 0) }, { 1, float2(0, 0), float2(0, -1) },
    { 2, float2(-0.7, 1), float2(0.7, 1) }, { 2, float2(0.7, 1), float2(-0.7, -1) }, { 2, float2(-0.7, -1), float2(0.7, -1) },
};

struct corner { float4 place : SV_Position; noperspective float2 off : OFF; };    /* off: from the ball's middle, up being more */

corner axes_vs(uint id : SV_VertexID)
{
    corner c;
    c.off = float2(id & 1 ? 1 : -1, id & 2 ? 1 : -1) * FROM_CORNER;
    c.place = float4((PICTURE / 2 + (c.off - FROM_CORNER) * SCALE) * 2 / PICTURE, 0, 1);
    return c;
}

float covers(float beyond) { return saturate(0.5 - beyond * SCALE); }    /* of a pixel so far beyond an edge */

float from_line(float2 place, float2 from, float2 to)
{
    float2 way = to - from;
    return length(place - from - way * saturate(dot(place - from, way) / max(dot(way, way), 1e-6)));
}

void lay(inout float4 under, float3 color, float covered)    /* under: its color is already times its cover */
{
    under = lerp(under, float4(color, 1), covered);
}

/* The rings on the ball's near or far side: where the surface is level with its middle, seen along each axis. */
void lay_rings(inout float4 under, float2 off, float side, float covered)
{
    float2 flat_part = off / BALL;
    float deep = sqrt(max(1 - dot(flat_part, flat_part), 1e-4)) * side;
    for (int axis = 0; axis < 3; axis++) {
        float3 toward = float3(right[axis], up[axis], -forward[axis]);
        float height = dot(float3(flat_part, deep), toward);
        /* How fast the height changes in a pixel. At the very edge that has no end, and every ring would be smeared along it. */
        float steep = min(length(toward.xy - toward.z * flat_part / deep), STEEPEST) / BALL;
        lay(under, COLORS[axis], covered * covers(abs(height) / max(steep, 1e-4) - RING_HALF) * covers(length(off) - BALL));
    }
}

void lay_axis(inout float4 under, float2 off, int axis)
{
    float2 end = float2(right[axis], up[axis]) * BALL;
    float strength = lerp(FAR_END, 1, smoothstep(-0.6, 0, -forward[axis]));
    lay(under, COLORS[axis], strength * covers(from_line(off, 0, end) - LINE_HALF));

    float2 on_end = (off - end) / END;
    float3 facing = float3(on_end, sqrt(max(1 - dot(on_end, on_end), 0)));
    float3 color = COLORS[axis] * lerp(0.8, 1.05, saturate(dot(facing, LIGHT)));
    for (int i = 0; i < 8; i++)
        if (LETTERS[i].axis == axis)
            color = lerp(color, LETTER_COLOR, covers(from_line(off - end, LETTERS[i].from * LETTER, LETTERS[i].to * LETTER) - LETTER_HALF));
    lay(under, color, strength * covers(length(off - end) - END));
}

float4 axes_ps(corner c) : SV_Target
{
    float2 on_ball = c.off / BALL;
    float3 facing = float3(on_ball, sqrt(max(1 - dot(on_ball, on_ball), 0)));
    float grey = lerp(DARK_SIDE, LIT_SIDE, saturate(dot(facing, LIGHT)));
    float4 color = float4(grey, grey, grey, 1) * BALL_COVERS * covers(length(c.off) - BALL);

    lay_rings(color, c.off, -1, RING_FAR);
    /* Ends on the same side of the ball never overlap, as the axes stand square to each other. */
    int axis;
    for (axis = 0; axis < 3; axis++) if (forward[axis] > 0) lay_axis(color, c.off, axis);
    lay_rings(color, c.off, 1, RING_NEAR);
    for (axis = 0; axis < 3; axis++) if (forward[axis] <= 0) lay_axis(color, c.off, axis);
    return float4(color.rgb / max(color.a, 1e-4), color.a);
}
