/* look.hlsl: the drawn look of bodies, hair and clothes: light in steps, matcaps, two kinds of shine, light along the edges, and outlines.
 * In:     what figure.hlsli says, and how far away everything is
 * Out:    her color at each pixel
 * Test:   tests/5_play/test_look.c
 *
 * The formulas are the game's, as the earlier viewer has them. */
#include "look.hlsli"
#include "shadow.hlsli"

/* Set by eye in the earlier viewer. */
static const float GAP_BEHIND_EDGE = 0.03;         /* m; with less than that behind it, a silhouette is none */
static const float EDGE_LIGHT_LEAST = 1, EDGE_LIGHT_MOST = 24;    /* pixels: from far away it is still seen, and close up it does not reach for gaps far off */
static const uint WAYS_TO_A_GAP = 8;               /* all round, so that an edge is found whichever way it runs */
static const float WAY_TO_WAY = 0.785398;          /* rad; an eighth of a turn */

/* ---- What shines ---- */

/* The picture of a ball of the same stuff, taken where the ball faces the same way. */
float4 matcap_of(uint number, float3 normal)
{
    float2 at = float2(dot(normal, right), dot(normal, up)) * 0.5 + 0.5;
    return textures[NonUniformResourceIndex(TEXTURE_MATCAPS + number)].SampleGrad(bounded, at, ddx(at), ddy(at));
}

/* How surely this is where she ends, before something further away or before nothing. width: pixels. */
float before_a_gap(int2 pixel, uint sample_of_it, float metres, float width)
{
    uint across, down, samples;
    depths.GetDimensions(across, down, samples);
    float furthest = 0;
    [unroll] for (uint i = 0; i < WAYS_TO_A_GAP; i++) {
        float2 way;
        sincos(i * WAY_TO_WAY, way.y, way.x);
        int2 there = clamp(int2(round(pixel + way * width)), 0, int2(across, down) - 1);
        furthest = max(furthest, metres_away(depths.Load(there, sample_of_it)));
    }
    return smoothstep(GAP_BEHIND_EDGE, 3 * GAP_BEHIND_EDGE, furthest - metres);
}

/* ---- Body, clothes and hair ---- */

/* The fourth says how much of it does not glow. */
float4 drawn_look(corner c, bool front, uint number_of_sample)
{
    float2 uv = front ? c.uv : c.back_uv;
    painted p;
    p.color = textures[TEXTURE_COLORS].Sample(smooth, uv).rgb * material.color.rgb;
    p.bump = textures[TEXTURE_NORMALS].Sample(smooth, uv).rgb;
    p.made_of = saturate(textures[TEXTURE_MADE_OF].Sample(smooth, uv).rgb);
    p.finish = saturate(textures[TEXTURE_FINISH].Sample(smooth, uv).rgb);
    uint number = stuff_number(p.made_of.r);
    stuff s = material.stuffs[number];
    bool is_skin = number == material.skin;
    bool is_hair = (c.marks.b & MARK_HAIR) != 0;

    float2 aside = aside_by_bump(p.bump, material.bumps);
    float3 smooth_normal = unit(c.normal), normal = turned_by_bump(aside, c.normal, c.tangent, c.across, front);
    float metres = length(eye - c.place);
    float3 to_eye = (eye - c.place) / metres;

    float facing = dot(normal, to_light);
    float light = light_there(facing, normal, c.goes_round, p.bump.b);
    float reached = reached_on_her(c.place, front ? smooth_normal : -smooth_normal);
    light = light_reaching(light, reached);
    float3 lit = light_by(steps_of(light, s.softness), s, is_skin, is_hair, metres);

    float share = matcap_there(p.finish.b, material.glows);
    float3 color = color_there(p, matcap_of(number, normal), material.matcaps_painted, share, s, is_skin, is_hair, facing, smooth_normal);
    float metal = material.metallic * p.made_of.g;
    float3 matt = matt_part(color, metal);
    float3 shine = shine_color(color, metal, material.highlights, s, lit) * shine_at(normal, to_eye, light, p.made_of.b, material.glossiness * p.finish.g, s) * reached;
    float3 result = with_shine(color, matt, lit, shine);
    float3 glow = glow_there(p.finish.b, material.glows, s);
    result += glow * color;

    float3 edge = light_along_edges(normal, to_eye, metres, matt, color, metal, s, is_skin) * (is_hair ? EDGE_LIGHT_ON_HAIR : 1);
    uint across, down, samples;
    depths.GetDimensions(across, down, samples);
    float away = dot(c.place - eye, forward);
    float pixels_a_metre = 0.5 * down * camera.upwards / away;
    result += edge * before_a_gap(int2(c.position.xy), number_of_sample, away, clamp(EDGE_LIGHT_WIDTH * pixels_a_metre, EDGE_LIGHT_LEAST, EDGE_LIGHT_MOST));
    return float4(as_seen(result), 1 - saturate(max(glow.r, max(glow.g, glow.b))));
}

float4 look_ps(corner c, bool front : SV_IsFrontFace, uint i : SV_SampleIndex) : SV_Target { return drawn_look(c, front, i); }

/* Bangs, where a brow or an eye lies behind them: it is seen through them, the less the more one looks at her head from its side.
 * The finish says how much; from a little on it is at least a third. */
float4 bangs_ps(corner c, bool front : SV_IsFrontFace, uint i : SV_SampleIndex) : SV_Target
{
    float through = 1 - saturate(textures[TEXTURE_FINISH].Sample(smooth, front ? c.uv : c.back_uv).r);
    through = min(3.5 * through, max(through, 0.33));
    through *= saturate((dot(head.faces, unit(eye - c.place)) - 0.3) / 0.7);
    return float4(drawn_look(c, front, i).rgb, 1 - through);
}

/* ---- The outline: the mesh again, inside out and a little larger ---- */

line_corner line_vs(uint id : SV_VertexID)
{
    vertex v = vertices[id];
    posed p = pose(v);
    float2 marks = marks_of(v).rg / 255.0, aside = v.line_normal;
    float3 normal = unit(aside.x * p.tangent + aside.y * p.across + sqrt(1 - min(1, dot(aside, aside))) * p.normal);

    /* Thin from close by, or it would be a bar; further off it grows, but less than what is seen shrinks. */
    float height = dot(p.place - eye, forward) * (camera.view_share / camera.upwards);    /* m; half of what the camera's view takes in there */
    float width = lerp(0.00105 * saturate(10 * height), 0.005, saturate(height - 0.1));
    width = lerp(width, 0.0035, saturate(0.5 * height - 1.05)) * marks.r * material.line_width;

    float2 way = float2(dot(normal, right), dot(normal, up));
    way /= sqrt(dot(way, way) + 1e-10);
    float3 back = unit(p.place - eye) * (marks.g - 0.502) * material.line_back;
    line_corner c;
    c.position = in_picture(p.place + (way.x * right + way.y * up) * width + back);
    c.uv = in_texture(v.uv);
    c.normal = normal;
    c.marks = marks_of(v);
    return c;
}

float4 line_ps(line_corner c) : SV_Target
{
    float2 of = textures[TEXTURE_MADE_OF].Sample(smooth, c.uv).rg;
    float3 color = textures[TEXTURE_COLORS].Sample(smooth, c.uv).rgb * (1 - saturate(material.metallic * of.g));
    return float4(as_seen(line_round(c, color, material.stuffs[stuff_number(of.r)].line_color)), 1);
}
