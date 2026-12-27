/* face.hlsl: her face and eyes in the drawn look: a map says where the light goes as she turns her head.
 * In:     what figure.hlsli says, and which way her head looks
 * Out:    her color at each pixel
 * Test:   tests/5_play/test_face.c
 *
 * The formulas are the game's, as the earlier viewer has them. */
#include "look.hlsli"
#include "disc.hlsli"

/* Set by eye in the earlier viewer. */
static const float SPOT_ON_NOSE = 0.5;                            /* of the game's: our light is brighter than white already */
static const float HAIR_SHADOW_FALLS = 0.44;                      /* m, for what is marked most; what is, is marked a fiftieth of that or less */
static const float HAIR_SHADOW_SOFTNESS = 0.0007;                 /* m, from its edge to either side */
static const float3 SHADE_IS_PINK = float3(0.13, 0.075, 0.08);    /* of the light, that a face has in shadow too: or it would turn grey */

/* ---- Where hair shades a face ---- */

static const float SHADE_SIDE = 0.5;    /* m of the face's surroundings that her square of hair_shade holds, from side to side */

/* Where a place is in her square of hair_shade: -1 to 1 from its left to its right and from its lower edge to its upper one. */
float2 before_the_face(float3 place)
{
    float3 from_head = place - head.place;
    return float2(dot(from_head, head.left), dot(from_head, head.top)) * 2 / SHADE_SIDE;
}

/* What hair_shade is drawn with: the hair's own form, moved the way its shadow falls. */
float4 hair_shade_vs(uint id : SV_VertexID) : SV_Position
{
    vertex v = vertices[id];
    float3 falls = -to_light * saturate(dot(to_light, head.faces)) * HAIR_SHADOW_FALLS * marks_of(v).r / 255.0;
    return float4(before_the_face(pose(v).place + falls), 0.5, 1);
}

float hair_shade_ps() : SV_Target { return 1; }

/* The mean over a small disc, so that the pixels of hair_shade are not seen: these are 0.5 mm wide, and the 16 places 0.3 mm apart. */
static const uint LOOKS_FOR_HAIR = 16;
float shade_of_hair(float3 place)
{
    float2 at = before_the_face(place) * float2(0.5, -0.5) + 0.5;
    uint wide, high;
    hair_shade.GetDimensions(wide, high);
    float all = 0, squares = high / wide, edge = 0.5 / wide;    /* half a pixel inside of her square, so that nothing of the next one is seen */
    for (uint i = 0; i < LOOKS_FOR_HAIR; i++) {
        float2 there = clamp(at + on_disc(i, LOOKS_FOR_HAIR) * HAIR_SHADOW_SOFTNESS / SHADE_SIDE, edge, 1 - edge);
        all += hair_shade.SampleLevel(bounded, float2(there.x, (head.number + there.y) / squares), 0);
    }
    return all / LOOKS_FOR_HAIR;
}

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

/* shaded: how much of it hair keeps from a point. */
float3 light_on_face(corner c, stuff s, bool is_skin, float metres, float shaded)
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
    steps by_head = mixed(steps_on_face(round, may, softness), steps_on_face(1, 0, softness), shaded);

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

/* The alpha of the colors says where the line lies; it is seen only by who looks squarely at it. */
float nose_line_seen(float3 to_eye)
{
    float squarely = lerp(material.nose_line.x, material.nose_line.y, saturate((dot(head.top, to_eye) + 0.85) * 4 / 3));
    return saturate(50 * (dot(head.faces, to_eye) - squarely));
}

/* The bright spot: while the light is before the face, and the less the more one looks from its side. */
float nose_spot_seen(float3 to_eye)
{
    float ahead = dot(head.faces, to_light), from_left = dot(head.left, to_light);
    float aside = from_left / max(length(float2(ahead, from_left)), 1e-4);
    float there = ahead > 0 ? min(saturate((aside + 0.8) / 0.3), saturate((0.8 - aside) / 0.2)) : 0;
    return there * saturate((1.2 - abs(dot(head.left, to_eye))) / 1.1);
}

float4 face_ps(corner c) : SV_Target
{
    uint number = stuff_of(c.marks);
    stuff s = material.stuffs[number];
    bool is_skin = number == 0 && c.marks.a < 128;
    float metres = length(eye - c.place);
    float3 to_eye = (eye - c.place) / metres;
    float4 painted = textures[TEXTURE_COLORS].Sample(smooth, c.uv);
    float3 color = painted.rgb * material.color.rgb;
    if (nose_line_seen(to_eye) > painted.a) color *= lerp(s.line_color * line_on(color, 1), 1, painted.a);
    float shaded = is_skin ? smoothstep(0.35, 0.7, dot(head.faces, to_light)) * shade_of_hair(c.place) : 0;
    float3 light = light_on_face(c, s, is_skin, metres, shaded);
    light += SPOT_ON_NOSE * LIGHT * s.half_shadow * saturate(textures[TEXTURE_FACE_MAP].Sample(smooth, c.uv).b) * nose_spot_seen(to_eye);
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
    float3 light = light_on_face(c, material.stuffs[0], false, length(eye - c.place), 0);
    return float4(as_seen(color * (0.96 * light + LIGHT_EVERYWHERE)), seen.a * tint.a);
}

/* ---- The outline ---- */

float4 face_line_ps(line_corner c) : SV_Target
{
    float3 color = textures[TEXTURE_COLORS].Sample(smooth, c.uv).rgb;
    return float4(as_seen(line_round(c, color, material.stuffs[stuff_of(c.marks)].line_color)), 1);
}
