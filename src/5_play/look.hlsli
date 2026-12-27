/* look.hlsli: what the drawn look of bodies has in common with that of faces: light in steps, rich colors, and the color of outlines.
 * In:     what figure.hlsli says
 * Out:    what each step makes of the light and of a color
 * Test:   tests/5_play/test_look.c
 *
 * The formulas are the game's, as the earlier viewer has them. */
#include "figure.hlsli"

/* Set by eye in the earlier viewer: in the game these come from the running program, not from a character's files. */
static const float3 LIGHT = float3(1.23, 1.21, 1.23);
static const float LIGHT_EVERYWHERE = 0.04;
static const float3 LINE_TINT = float3(1, 0.92, 1.05);

static const float3 BRIGHTNESS = float3(0.29, 0.6, 0.11);    /* how much of it each of red, green and blue makes */

/* ---- From lit to shadowed ---- */

/* How much of a point lies in each step, together 1; or what each step makes of the light. */
struct steps { float lit, turning, edge, half_shadow, shadow; };
struct tints { float3 lit, turning, edge, half_shadow, shadow; };

static const tints USUAL = { { 1, 1, 1 }, { 0.975, 0.965, 0.985 }, { 0.95, 0.93, 0.965 }, { 0.97, 0.96, 1.05 }, { 0.965, 0.94, 1.07 } };
static const tints SKIN = { { 1, 1, 1 }, { 1, 0.96, 0.95 }, { 1, 0.91, 0.89 }, { 1, 0.97, 0.97 }, { 1, 0.97, 0.98 } };
static const tints HAIR = { { 0.955, 1, 0.975 }, { 0.93, 0.99, 0.96 }, { 0.89, 0.96, 0.935 }, { 0.91, 0.985, 0.965 }, { 0.89, 0.985, 0.97 } };

/* Takes the light a little further round, less so where it faces down. */
float further_round(float facing, float3 normal)
{
    return (1 + facing) * saturate(1.5 + normal.y - 0.5 * min(1, 3 * to_light.y)) - 1;
}

/* light: -1 turned away from it, 1 straight at it. The steps meet at a third either way. */
steps steps_of(float light, float softness)
{
    float s = max(softness, 1e-5);
    float3 slow = float3(3 * light + 3, 3 * light + 1 - 1.5 * s, 3 * light - 1 - 4.5 * s) / (2 - 3 * s);
    float out_of_shadow = (light + 1.0 / 3) / s + 0.5;
    float out_of_half = (light - 1.0 / 3) / s + 0.5;
    steps of;
    of.shadow = saturate(1 - slow.x) + saturate(min(1 - out_of_shadow, slow.x));
    of.half_shadow = saturate(min(out_of_shadow, 1 - slow.y)) + saturate(min(1 - out_of_half, slow.y));
    of.edge = saturate(min(2 - out_of_half, out_of_half));
    of.turning = saturate(min(out_of_half - 1, 1 - slow.z));
    of.lit = saturate(slow.z);
    return of;
}

/* From close by, the shadows keep their hue but not all of their darkness. */
float3 from_close(float3 shade, float metres)
{
    float3 hue = saturate(shade / max(dot(shade, 1.0 / 3), 1e-4));
    return lerp(hue, shade, saturate(0.43725 * metres));
}

float3 light_by(steps of, stuff s, bool is_skin, bool is_hair, float metres)
{
    tints t = USUAL;
    if (is_hair) t = HAIR;
    if (is_skin) t = SKIN;
    /* Shadows take no more than full light, however much brighter it is where it falls. */
    float3 full = LIGHT / max(1, max(LIGHT.r, max(LIGHT.g, LIGHT.b)));
    return LIGHT * (t.lit * of.lit + t.turning * of.turning + t.edge * of.edge) +
           full * (from_close(s.half_shadow, metres) * t.half_shadow * of.half_shadow + from_close(s.shadow, metres) * t.shadow * of.shadow);
}

/* Colors grow richer where the light leaves them. */
float3 enriched(float3 color, float facing, float facing_smooth)
{
    float richest = 1.4375 + 0.2875 * dot(color, BRIGHTNESS);
    float even = saturate(1 - 3 * (facing_smooth - facing));
    even = min(1, 2 * even * sqrt(even));
    float share = lerp(saturate(facing), (facing * 0.5 + 0.5) * even, 0.5);
    float3 rich = pow(max(saturate(color), 1e-5), lerp(richest, 1, share));
    return lerp(lerp(color, rich, 0.5), rich, saturate(facing_smooth));
}

/* ---- The outline ---- */

struct line_corner
{
    float4 position : SV_Position;
    sample float2 uv : UV;
    sample float3 normal : NORMAL;
    nointerpolation uint4 marks : MARKS;
};

/* As dark as the color of what it goes round is rich. */
float3 line_on(float3 color, float lit)
{
    float high = max(color.r, max(color.g, color.b)), low = min(color.r, min(color.g, color.b));
    float richness = (high - low) / max(high, 1e-4);
    return color * (0.8 - 0.2 * (1 + high - richness)) * (0.5 + 0.5 * lit);
}

float3 line_round(line_corner c, float3 color, float3 of_stuff)
{
    /* The line is her far side: turned to the camera, it is lit as what it goes round. */
    float3 normal = unit(c.normal - 2 * dot(c.normal, forward) * forward);
    float lit = saturate(10 * (dot(normal, to_light) - 0.28));
    return LINE_TINT * of_stuff * material.color.rgb * line_on(color, lit) * (min(LIGHT, 1) + LIGHT_EVERYWHERE);
}
