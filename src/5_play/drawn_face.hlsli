/* drawn_face.hlsli: the drawn look of faces and eyes as formulas: a map says where the light goes as she turns her head. Both the plain floor and the ray-traced stage go by them.
 * In:     what is painted at a point of a face; and, from whoever includes this, drawn.hlsli with its "to_light", and "head", the head_values of the head that the point belongs to
 * Out:    its color
 * Test:   tests/5_play/test_hall_face.c
 *
 * The formulas are the game's, as the earlier viewer has them. */


/* Set by eye in the earlier viewer. */
static const float SPOT_ON_NOSE = 0.5;                            /* of the game's: our light is brighter than white already */
static const float HAIR_SHADOW_FALLS = 0.44;                      /* m, for what is marked most; what is, is marked a fiftieth of that or less */
static const float HAIR_SHADOW_SOFTNESS = 0.0007;                 /* m, from its edge to either side */
static const float3 SHADE_IS_PINK = float3(0.13, 0.075, 0.08);    /* of the light, that a face has in shadow too: or it would turn grey */

/* ---- Where hair shades a face ---- */

/* How far the hair's own form is moved to where its shadow falls. */
float3 hair_shadow_falls(uint4 marks) { return -to_light * saturate(dot(to_light, head.faces)) * HAIR_SHADOW_FALLS * marks.r / 255.0; }

/* Hair shades a face only while the light is before it. */
float hair_may_shade() { return smoothstep(0.35, 0.7, dot(head.faces, to_light)); }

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

/* What is known of a point of a face or of what lies in its eyes. */
struct on_face {
    float4 painted, here, mirrored;    /* its colors; the map there, and where the other half of the face has it */
    float2 may;                        /* of a corner that is not marked MARK_BY_MAP: how far round the light may go, for light from her left and from her right */
    uint4 marks;
    float3 normal, to_eye;             /* the second is 1 long */
    float metres;                      /* to the eye */
};

/* shaded: how much of it hair keeps from a point. */
float3 light_on_face(on_face c, stuff s, bool is_skin, float shaded)
{
    /* The map is painted for light from the left of the face; for light from its right it is taken the other way round. */
    float from_left = dot(to_light, head.left);
    float round = abs(atan2(from_left, dot(to_light, head.faces))) / 3.14159265;
    float4 map = from_left > 0 ? c.here : c.mirrored;
    bool by_map = (c.marks.b & MARK_BY_MAP) != 0;
    float may = by_map ? map.r : from_left > 0 ? c.may.x : c.may.y;

    float painted = map.g > 0.4 && map.g < 0.95 ? map.g : c.here.g;
    float softness = painted < 0.4 || painted > 0.95 ? 0 : lerp(s.softness, 0.025, saturate(2.5 * (painted - 0.5)));
    steps by_head = mixed(steps_on_face(round, may, softness), steps_on_face(1, 0, softness), shaded);

    /* Under the jaw the map hands over to the way a point faces. A face has no second shadow. */
    float3 normal = unit(c.normal);
    steps by_normal = steps_of(further_round(dot(normal, to_light), normal), s.softness);
    by_normal.half_shadow += by_normal.shadow;
    by_normal.shadow = 0;
    steps of = mixed(by_normal, by_head, by_map ? map.a : 1);
    return light_by(of, s, is_skin, false, c.metres) + (is_skin ? of.half_shadow * SHADE_IS_PINK * LIGHT : 0);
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
float nose_line_seen(float2 nose_line, float3 to_eye)
{
    float squarely = lerp(nose_line.x, nose_line.y, saturate((dot(head.top, to_eye) + 0.85) * 4 / 3));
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

bool face_is_skin(uint4 marks) { return stuff_of(marks) == 0 && marks.a < 128; }

/* tint: the material's color. shaded: how much of the light hair keeps from it. */
float3 face_color(on_face c, stuff s, float3 tint, float2 nose_line, float shaded)
{
    bool is_skin = face_is_skin(c.marks);
    float3 color = c.painted.rgb * tint;
    if (nose_line_seen(nose_line, c.to_eye) > c.painted.a) color *= lerp(s.line_color * line_on(color, 1), 1, c.painted.a);
    float3 light = light_on_face(c, s, is_skin, shaded);
    light += SPOT_ON_NOSE * LIGHT * s.half_shadow * c.here.b * nose_spot_seen(c.to_eye);
    if (!is_skin) color = enriched_bright(color, dot(unit(c.normal), to_light));
    return color * (0.96 * light + LIGHT_EVERYWHERE);
}

/* ---- What lies in the eyes ---- */

/* Each piece is marked with one of 16 by 16 colors, the first in the last row; half is as painted. */
int3 eye_color_at(uint4 marks) { return int3(marks.r & 15, 15 - (marks.r >> 4), 0); }

/* c.painted: times the material's color. tint: what lies at eye_color_at. The fourth says how much of it covers what is behind it. */
float4 eye_color(on_face c, stuff s, float4 tint)
{
    float3 color = enriched_bright(c.painted.rgb * 2 * tint.rgb, dot(unit(c.normal), to_light));
    float3 light = light_on_face(c, s, false, 0);
    return float4(color * (0.96 * light + LIGHT_EVERYWHERE), c.painted.a * tint.a);
}
