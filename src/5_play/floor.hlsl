/* floor.hlsl: the dark grey floor, with a small dot every 0.5 m and a brighter one every 1 m.
 *         From below only the dots are there, so that one can look up through it.
 * In:     the camera, as floor.c hands it over
 * Out:    the floor's color at each pixel
 * Test:   tests/5_play/test_floor.c */
#include "camera.hlsli"
#include "shadow.hlsli"
static const float BACKGROUND = own_0;               /* the grey around the floor */

/* Neutral light: every color is a grey, so that the characters keep their own. */
static const float FLOOR = 0.13, HALF_METRE_DOT = 0.30, METRE_DOT = 0.62;
/* In shadow the floor is as dark as what lies around it. The dots darken much less: so they stand out as they do in the light,
 * 1.8 to 1 instead of 1.9 to 1 for the small ones, and 5.7 instead of 6 for the large. */
static const float FLOOR_SHADED = 0.055, HALF_METRE_DOT_SHADED = 0.24, METRE_DOT_SHADED = 0.56;
static const float DOT_RADIUS = 0.018;               /* m; seen from the audience's side a few pixels wide */
static const float WHOLE = 14, GONE = 30;            /* m from the middle: from here to there the floor fades out */
static const float SMALLEST = 0.7;                   /* pixels; a dot smaller than this flickers as the camera moves */
static const float CLOSE = 0.15, TOO_CLOSE = 0.4;    /* a pixel's share of the way between dots, where they fade before they shimmer */

struct corner { float4 place : SV_Position; float2 floor : FLOOR; };

corner floor_vs(uint id : SV_VertexID)
{
    corner c;
    c.floor = float2(id & 1 ? GONE : -GONE, id & 2 ? GONE : -GONE);
    c.place = in_picture(float3(c.floor.x, 0, c.floor.y));
    return c;
}

/* How much of this pixel a dot covers, of dots that stand this far from each other. */
float dots(float2 place, float spacing, float2 dx, float2 dy)
{
    float2 off = place - spacing * round(place / spacing);
    float metres = length(off);
    /* The way to the dot's middle in pixels, by turning the pixel's own metres round. */
    float area = dx.x * dy.y - dx.y * dy.x;
    float2 pixels = float2(off.x * dy.y - off.y * dy.x, off.y * dx.x - off.x * dx.y) / area;
    float pixel = metres > 1e-5 ? metres / length(pixels) : max(length(dx), length(dy));    /* m, in that direction */
    float radius = max(DOT_RADIUS, SMALLEST * pixel);
    float covered = saturate((radius - metres) / pixel + 0.5) * DOT_RADIUS / radius;
    return covered * (1 - smoothstep(CLOSE, TOO_CLOSE, max(length(dx), length(dy)) / spacing));
}

/* In a film: a stage of the color of what lies around it, on which the dots are faint and white. */
float4 colored(float2 place, float half_metre, float metre, float gone)
{
    float3 around = float3(own_0, own_1, own_2);
    float3 ground = lerp(around * 0.90, around * float3(0.66, 0.62, 0.74), shadow_on_floor(float3(place.x, 0, place.y)));
    ground = lerp(ground, around, smoothstep(3, 11, length(place)));
    return float4(lerp(ground, float3(1, 1, 1), max(half_metre * 0.25, metre * 0.6) * (1 - gone)), 1);
}

float4 floor_ps(corner c) : SV_Target
{
    float2 dx = ddx(c.floor), dy = ddy(c.floor);
    float half_metre = dots(c.floor, 0.5, dx, dy), metre = dots(c.floor, 1, dx, dy);
    float gone = smoothstep(WHOLE, GONE, length(c.floor));
    if (eye.y < 0) {
        float dot_grey = lerp(HALF_METRE_DOT, METRE_DOT, metre);
        return float4(dot_grey, dot_grey, dot_grey, max(half_metre, metre) * (1 - gone));
    }
    if (own_3 > 0) return colored(c.floor, half_metre, metre, gone);
    float3 greys = lerp(float3(FLOOR, HALF_METRE_DOT, METRE_DOT), float3(FLOOR_SHADED, HALF_METRE_DOT_SHADED, METRE_DOT_SHADED),
                        shadow_on_floor(float3(c.floor.x, 0, c.floor.y)));
    float grey = lerp(lerp(greys.x, greys.y, half_metre), greys.z, metre);
    grey = lerp(grey, BACKGROUND, gone);
    return float4(grey, grey, grey, 1);
}
