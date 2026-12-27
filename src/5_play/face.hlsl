/* face.hlsl: her face and eyes in the drawn look: a map says where the light goes as she turns her head.
 * In:     what figure.hlsli says, and which way her head looks
 * Out:    her color at each pixel
 * Test:   tests/5_play/test_face.c
 *
 * The formulas are the game's, as the earlier viewer has them. */
#include "look.hlsli"

ConstantBuffer<head_values> head : register(b2);

/* Set by eye in the earlier viewer. */
static const float3 SHADE_IS_PINK = float3(0.13, 0.075, 0.08);    /* of the light, that a face has in shadow too: or it would turn grey */

/* ---- The light on a face ---- */

/* round: how far round the head the light is, 0 before it and 1 behind it; may: how far it may go before a point is in shadow. */
steps steps_on_face(float round, float may, float softness)
{
    float s = max(softness, 1e-5);
    float from = 0.6 + (may * 1.2 - 0.6) / (4 * s + 1);
    steps of;
    of.shadow = 0;
    of.half_shadow = saturate((round - from + s) / s);
    of.edge = saturate(min((from - round) / s, (round - from + 2 * s) / s));
    of.turning = saturate(min(8 * (round - from + 2 * s + 0.125), (from - s - round) / s));
    of.lit = saturate(1 - of.half_shadow - of.edge - of.turning);
    return of;
}

steps mixed(steps a, steps b, float share)
{
    steps of;
    of.lit = lerp(a.lit, b.lit, share);
    of.turning = lerp(a.turning, b.turning, share);
    of.edge = lerp(a.edge, b.edge, share);
    of.half_shadow = lerp(a.half_shadow, b.half_shadow, share);
    of.shadow = lerp(a.shadow, b.shadow, share);
    return of;
}

float3 light_on_face(corner c, stuff s, bool is_skin, float metres)
{
    /* The map is painted for light from the left of the face; for light from its right it is taken the other way round. */
    float from_left = dot(to_light, head.left);
    float round = abs(atan2(from_left, dot(to_light, head.faces))) / 3.14159265;
    float4 here = saturate(textures[TEXTURE_FACE_MAP].Sample(smooth, c.uv));
    float4 mirrored = saturate(textures[TEXTURE_FACE_MAP].Sample(smooth, float2(1 - c.uv.x, c.uv.y)));
    float4 map = from_left > 0 ? here : mirrored;
    bool by_map = (c.marks.b & MARK_BY_MAP) != 0;
    float may = by_map ? map.r : from_left > 0 ? c.back_uv.x : c.back_uv.y;

    float painted = map.g > 0.4 && map.g < 0.95 ? map.g : here.g;
    float softness = painted < 0.4 || painted > 0.95 ? 0 : lerp(s.softness, 0.025, saturate(2.5 * (painted - 0.5)));
    steps by_head = steps_on_face(round, may, softness);

    /* Under the jaw the map hands over to the way a point faces. A face has no second shadow. */
    float3 normal = unit(c.normal);
    steps by_normal = steps_of(further_round(dot(normal, to_light), normal), s.softness);
    by_normal.half_shadow += by_normal.shadow;
    by_normal.shadow = 0;
    steps of = mixed(by_normal, by_head, by_map ? map.a : 1);
    return light_by(of, s, is_skin, false, metres) + (is_skin ? of.half_shadow * SHADE_IS_PINK * LIGHT : 0);
}

/* As for the body, but what is brighter than white stays so where the light leaves it. */
float3 enriched_bright(float3 color, float facing)
{
    float3 within = color / max(1, max(color.r, max(color.g, color.b)));
    return enriched(within, facing, facing) + (color - within) * 0.5 * (1 - saturate(facing));
}

/* ---- The face, its brows and what is in its mouth ---- */

uint stuff_of(uint4 marks) { return min(marks.b & MARK_STUFF, 2); }

float4 face_ps(corner c) : SV_Target
{
    uint number = stuff_of(c.marks);
    stuff s = material.stuffs[number];
    bool is_skin = number == 0 && c.marks.a < 128;
    float3 color = textures[TEXTURE_COLORS].Sample(smooth, c.uv).rgb * material.color.rgb;
    float3 light = light_on_face(c, s, is_skin, length(eye - c.place));
    if (!is_skin) color = enriched_bright(color, dot(unit(c.normal), to_light));
    return float4(as_seen(color * (0.96 * light + LIGHT_EVERYWHERE)), 1);
}

/* ---- What lies in the eyes ---- */

/* Each piece is marked with one of 16 by 16 colors, the first in the last row; half is as painted. */
float4 eyes_ps(corner c) : SV_Target
{
    float4 tint = textures[TEXTURE_EYE_COLORS].Load(int3(c.marks.r & 15, 15 - (c.marks.r >> 4), 0));
    float4 seen = textures[TEXTURE_COLORS].Sample(smooth, c.uv) * material.color;
    float3 color = enriched_bright(seen.rgb * 2 * tint.rgb, dot(unit(c.normal), to_light));
    float3 light = light_on_face(c, material.stuffs[0], false, length(eye - c.place));
    return float4(as_seen(color * (0.96 * light + LIGHT_EVERYWHERE)), seen.a * tint.a);
}
