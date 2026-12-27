/* look.hlsl: the drawn look of bodies, hair and clothes: light in steps, matcaps, two kinds of shine, light along the edges, and outlines.
 * In:     what figure.hlsli says, and how far away everything is
 * Out:    her color at each pixel
 * Test:   tests/5_play/test_look.c
 *
 * The formulas are the game's, as the earlier viewer has them. She casts no shadow on herself yet (issue 7). */
#include "figure.hlsli"

/* Set by eye in the earlier viewer: in the game these come from the running program, not from a character's files. */
static const float3 LIGHT = float3(1.23, 1.21, 1.23);
static const float LIGHT_EVERYWHERE = 0.04;
static const float3 LINE_TINT = float3(1, 0.92, 1.05);
static const float EDGE_LIGHT = 1.6;               /* how strong it is */
static const float EDGE_LIGHT_WIDTH = 0.004;       /* m */
static const float EDGE_LIGHT_OWN_HUE = 0.35;      /* how far it leans from the light's hue to the stuff's own */
static const float GAP_BEHIND_EDGE = 0.03;         /* m; with less than that behind it, a silhouette is none */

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

float3 enriched_hair(float3 color)
{
    float brightness = dot(color, BRIGHTNESS);
    return pow(max(color, 1e-5), 1 + 0.4 * brightness) * (1.05 - 0.05 * brightness);
}

/* ---- What shines ---- */

/* The picture of a ball of the same stuff, taken where the ball faces the same way. */
float4 matcap_of(uint number, float3 normal)
{
    float2 at = float2(dot(normal, right), dot(normal, up)) * 0.5 + 0.5;
    return textures[NonUniformResourceIndex(TEXTURE_MATCAPS + number)].SampleGrad(bounded, at, ddx(at), ddy(at));
}

float3 with_matcap(float3 color, float4 matcap, float painted, stuff s)
{
    float3 tinted = matcap.rgb * s.matcap_tint;
    float share = saturate(s.matcap_opacity * matcap.a * painted);
    float3 over = lerp(0.5, saturate((tinted - 0.5) * s.matcap_strength + tinted), share);
    float3 result = color >= 0.5 ? 1 - 2 * (1 - color) * (1 - over) : 2 * color * over;
    if (s.matcap_blend == MATCAP_MIXED) result = lerp(color, tinted * s.matcap_strength, share);
    if (s.matcap_blend == MATCAP_ADDED) result = color + tinted * share * s.matcap_strength;
    return result;
}

float shine_at(float3 normal, float3 to_eye, float light, float painted, float gloss, stuff s)
{
    float3 halfway = unit(to_light + to_eye);
    float facing = saturate(0.25 + 0.75 * s.reach * dot(normal, to_light));
    float across = max(0.1, pow(saturate(0.25 + 0.75 * s.reach * dot(to_light, halfway)), 2));
    float bright = saturate(dot(normal, halfway) * 0.5 + 0.5) * saturate(light * 1.5 + 0.5);
    float there = saturate((painted - 1 + bright) / max(s.streak_softness, 1e-5));
    float streak = 100 * there * min(1, 0.16666 / across) * facing;
    float rough = (1 - gloss) * (1 - gloss);
    float tight = pow(saturate(0.25 + 0.75 * s.reach * dot(normal, halfway)), 2) * (rough * rough - 1) + 1.00001;
    float spot = saturate(rough * rough / (tight * tight * across * (4 * rough + 2)) - gloss);
    float round_spot = 100 * painted * saturate(10 * s.spot * spot * facing / max(rough, 1e-5));
    return s.streaks ? streak : round_spot;
}

/* How surely this is where she ends, before something further away or before nothing. width: pixels. */
float before_a_gap(int2 pixel, float metres, float width)
{
    uint across, down;
    depths.GetDimensions(across, down);
    float furthest = 0;
    [unroll] for (uint i = 0; i < 8; i++) {
        float2 way;
        sincos(i * 0.785398, way.y, way.x);
        int2 there = clamp(int2(round(pixel + way * width)), 0, int2(across, down) - 1);
        furthest = max(furthest, metres_away(depths.Load(int3(there, 0))));
    }
    return smoothstep(GAP_BEHIND_EDGE, 3 * GAP_BEHIND_EDGE, furthest - metres);
}

/* Strongest where the light comes from behind. */
float3 light_along_edges(float3 normal, float3 to_eye, float metres, float3 matt, float3 color, float metal, stuff s, bool is_skin)
{
    float behind = saturate(0.5 - 0.5 * dot(to_eye, to_light));
    behind *= behind;
    float above = saturate(normal.y * 0.5 + 0.5);
    above = smoothstep(0, 1, is_skin ? above : above * above);
    above *= is_skin ? lerp(1, 0.5, pow(above, 5)) : lerp(0.7, 1, pow(above, 5));
    float lit = 0.05 + 0.95 * saturate(dot(normal, to_light));
    float from = (is_skin ? 0.75 : 0.65) - 0.45 * min(1, metres / 12);
    float aside = smoothstep(from, from + (is_skin ? 0.2 : 0.3), 1 - dot(to_eye, normal));
    float3 hue = normalize(pow(max(saturate(matt), 1e-4), 0.2));
    float3 reflected = lerp(0.1 * hue, lerp(0.04, color, metal), metal);

    /* The stuff's own hue for it: much stronger than it is written down, and as bright as before. */
    float3 sun = is_skin ? s.sun : dot(s.sun, float3(0.3, 0.6, 0.1)).xxx;
    float3 strong = pow(max(sun, 0), 8);
    float3 own = dot(sun, 0.33) / max(dot(strong, 0.7), 0.01) * strong;
    own = lerp(own, LIGHT, pow(behind, 20));
    float3 light = lerp(LIGHT, own, EDGE_LIGHT_OWN_HUE);

    float far = 1 - 0.7 * saturate(0.2 * metres - 1);
    return EDGE_LIGHT * 48 * s.rim * light * reflected * (behind * 0.5 + 0.5) * above * lit * aside * far;
}

/* ---- Body, clothes and hair ---- */

/* What is painted stands for the first stuff at 1, and for the last at 0. */
uint stuff_number(float painted) { return uint(max(0, STUFFS - 1 - floor(STUFFS * saturate(painted)))); }

float4 look_ps(corner c, bool front : SV_IsFrontFace) : SV_Target
{
    float2 uv = front ? c.uv : c.back_uv;
    float3 color = textures[TEXTURE_COLORS].Sample(smooth, uv).rgb * material.color.rgb;
    float3 bump = textures[TEXTURE_NORMALS].Sample(smooth, uv).rgb;
    float3 of = saturate(textures[TEXTURE_MADE_OF].Sample(smooth, uv).rgb);
    float3 finish = saturate(textures[TEXTURE_FINISH].Sample(smooth, uv).rgb);
    uint number = stuff_number(of.r);
    stuff s = material.stuffs[number];
    bool is_skin = number == material.skin;
    bool is_hair = (c.marks.b & MARK_HAIR) != 0;

    float2 aside = material.bumps * (bump.xy * 2 - 1.004);    /* half, as 8 bits have it, is no bump */
    float3 smooth_normal = unit(c.normal);
    float3 normal = unit(aside.x * c.tangent + aside.y * c.across + sqrt(1 - min(1, dot(aside, aside))) * (front ? 1 : -1) * c.normal);
    float metres = length(eye - c.place);
    float3 to_eye = (eye - c.place) / metres;

    float facing = dot(normal, to_light);
    float light = lerp(facing, further_round(facing, normal), c.goes_round) + bump.b * 2 - 1;
    float3 lit = light_by(steps_of(light, s.softness), s, is_skin, is_hair, metres);

    /* Where something shines by itself, the finish has that above a fifth, and the matcap below. */
    float shown = !material.glows ? finish.b : finish.b <= 0.2 ? min(1, 5.1 * finish.b) : 0;
    color = with_matcap(color, matcap_of(number, normal), material.matcaps_painted ? shown : 1, s);
    if (!is_skin) color = is_hair ? enriched_hair(color) : enriched(color, facing, dot(smooth_normal, to_light));

    float metal = material.metallic * of.g;
    float3 matt = color * 0.96 * (1 - metal);
    float3 shine = material.highlights * s.highlight * lerp(0.04, color, metal) * lit *
                   shine_at(normal, to_eye, light, of.b, material.glossiness * finish.g, s);
    float3 result = matt * lit + shine + max(0, shine - 1) + LIGHT_EVERYWHERE * color;
    if (material.glows) result += s.glow * max(0, 1.25 * (finish.b - 0.2)) * color;

    float3 edge = light_along_edges(normal, to_eye, metres, matt, color, metal, s, is_skin) * (is_hair ? 0.2 : 1);
    uint across, down;
    depths.GetDimensions(across, down);
    float away = dot(c.place - eye, forward);
    float pixels_a_metre = 0.5 * down * camera.upwards / away;
    result += edge * before_a_gap(int2(c.position.xy), away, clamp(EDGE_LIGHT_WIDTH * pixels_a_metre, 1, 24));
    return float4(as_seen(result), 1);
}

/* ---- The outline: the mesh again, inside out and a little larger ---- */

struct line_corner
{
    float4 position : SV_Position;
    float2 uv : UV;
    float3 normal : NORMAL;
};

line_corner line_vs(uint id : SV_VertexID)
{
    vertex v = vertices[id];
    posed p = pose(v);
    float2 marks = marks_of(v).rg / 255.0, aside = v.line_normal;
    float3 normal = unit(aside.x * p.tangent + aside.y * p.across + sqrt(1 - min(1, dot(aside, aside))) * p.normal);

    /* Thin from close by, or it would be a bar; further off it grows, but less than what is seen shrinks. */
    float height = dot(p.place - eye, forward) / camera.upwards;    /* m; half of what is seen there */
    float width = lerp(0.00105 * saturate(10 * height), 0.005, saturate(height - 0.1));
    width = lerp(width, 0.0035, saturate(0.5 * height - 1.05)) * marks.r * material.line_width;

    float2 way = float2(dot(normal, right), dot(normal, up));
    way /= sqrt(dot(way, way) + 1e-10);
    float3 back = unit(p.place - eye) * (marks.g - 0.502) * material.line_back;
    line_corner c;
    c.position = in_picture(p.place + (way.x * right + way.y * up) * width + back);
    c.uv = in_texture(v.uv);
    c.normal = normal;
    return c;
}

/* As dark as the color of what it goes round is rich. */
float3 line_on(float3 color, float lit)
{
    float high = max(color.r, max(color.g, color.b)), low = min(color.r, min(color.g, color.b));
    float richness = (high - low) / max(high, 1e-4);
    return color * (0.8 - 0.2 * (1 + high - richness)) * (0.5 + 0.5 * lit);
}

float4 line_ps(line_corner c) : SV_Target
{
    float2 of = textures[TEXTURE_MADE_OF].Sample(smooth, c.uv).rg;
    float3 color = textures[TEXTURE_COLORS].Sample(smooth, c.uv).rgb * (1 - saturate(material.metallic * of.g));
    /* The line is her far side: turned to the camera, it is lit as what it goes round. */
    float3 normal = unit(c.normal - 2 * dot(c.normal, forward) * forward);
    float lit = saturate(10 * (dot(normal, to_light) - 0.28));
    float3 tint = LINE_TINT * material.stuffs[stuff_number(of.r)].line_color * material.color.rgb;
    return float4(as_seen(tint * line_on(color, lit) * (min(LIGHT, 1) + LIGHT_EVERYWHERE)), 1);
}
