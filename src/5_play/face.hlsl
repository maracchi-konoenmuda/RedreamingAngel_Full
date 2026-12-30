/* face.hlsl: her face and eyes in the drawn look, by the formulas of drawn_face.hlsli.
 * In:     what figure.hlsli says, and which way her head looks
 * Out:    her color at each pixel
 * Test:   tests/5_play/test_face.c */
#include "look.hlsli"
#include "disc.hlsli"
#include "drawn_face.hlsli"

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
    return float4(before_the_face(pose(v).place + hair_shadow_falls(marks_of(v))), 0.5, 1);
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

/* ---- Face and eyes ---- */

on_face point_of(corner c)
{
    on_face p;
    p.metres = length(eye - c.place);
    p.to_eye = (eye - c.place) / p.metres;
    p.painted = textures[TEXTURE_COLORS].Sample(smooth, c.uv);
    p.here = saturate(textures[TEXTURE_FACE_MAP].Sample(smooth, c.uv));
    p.mirrored = saturate(textures[TEXTURE_FACE_MAP].Sample(smooth, float2(1 - c.uv.x, c.uv.y)));
    p.may = c.back_uv;
    p.marks = c.marks;
    p.normal = c.normal;
    return p;
}

float4 face_ps(corner c) : SV_Target
{
    float shaded = face_is_skin(c.marks) ? hair_may_shade() * shade_of_hair(c.place) : 0;
    return float4(as_seen(face_color(point_of(c), material.stuffs[stuff_of(c.marks)], material.color.rgb, material.nose_line, shaded)), 1);
}

float4 eyes_ps(corner c) : SV_Target
{
    on_face p = point_of(c);
    p.painted *= material.color;
    float4 seen = eye_color(p, material.stuffs[0], textures[TEXTURE_EYE_COLORS].Load(eye_color_at(c.marks)));
    return float4(as_seen(seen.rgb), seen.a);
}

/* ---- The outline ---- */

float4 face_line_ps(line_corner c) : SV_Target
{
    float3 color = textures[TEXTURE_COLORS].Sample(smooth, c.uv).rgb;
    return float4(as_seen(line_round(c, color, material.stuffs[stuff_of(c.marks)].line_color)), 1);
}
