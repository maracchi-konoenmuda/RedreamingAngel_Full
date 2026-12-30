/* hall_surface.hlsli: what the set is made of where a ray meets it, and what that makes of light.
 * In:     what a ray has met, and where light comes from
 * Out:    color, roughness, metal and glow there; how much light goes on to whoever looks
 * Test:   tests/5_play/test_hall.c */
#ifndef HALL_SURFACE_HLSLI
#define HALL_SURFACE_HLSLI
#include "hall.hlsli"

struct surface { float3 at, normal, flat_normal, color, glow; float rough, metal; };

static const float BUMPS = 0.7;                /* how much of a texture's bumps is seen */
static const float ROUGHEST_MADE = 0.85, SMOOTHEST_MADE = 0.12, SMOOTHEST = 0.05;
static const float LEAST_SEEN = 0.02;          /* a bump never turns a surface away from who looks at it */
static const float ALL_MIRROR = 0.04;          /* so much what is no metal mirrors when it is looked at straight */

/* The bumps say which way the surface faces, along the ways in which u and v grow over the triangle. */
float3 with_bumps(float3 normal, float3 bump, float3 e, float3 f, float2 g, float2 h)
{
    float area = g.x * h.y - g.y * h.x;
    if (abs(area) <= THIN) return normal;
    /* v grows downwards in the picture, and up in the bumps. */
    float3 along = unit((e * h.y - f * g.y) / area), up = unit((e * h.x - f * g.x) / area);
    along = unit(along - normal * dot(along, normal));
    up = unit(up - normal * dot(up, normal));
    return unit(lerp(normal, unit(along * bump.x + up * bump.y + normal * bump.z), BUMPS));
}

/* metres: how far the light has come from the picture, with all mirrors between, so that textures are as sharp as they are seen. */
surface surface_of(met m, float3 from, float3 way, float metres)
{
    uint t = first_triangles[m.kind] + m.triangle_;
    hall_material k = materials[materials_of[t]];
    hall_vertex a = vertices[corners[3 * t]], b = vertices[corners[3 * t + 1]], c = vertices[corners[3 * t + 2]];
    float3 w = float3(1 - m.inside.x - m.inside.y, m.inside), e = mul(m.turns, b.at - a.at), f = mul(m.turns, c.at - a.at), faces = cross(e, f);
    float2 uv = a.uv * w.x + b.uv * w.y + c.uv * w.z, g = b.uv - a.uv, h = c.uv - a.uv;
    float spread = abs(g.x * h.y - g.y * h.x) / max(length(faces), THIN);

    surface s;
    s.at = from + way * m.metres;
    s.normal = unit(mul(m.turns, a.normal * w.x + b.normal * w.y + c.normal * w.z));    /* nothing is larger one way than another, so normals turn as ways do */
    s.color = k.color;
    s.rough = k.rough;
    s.metal = 0;
    s.glow = k.glow * k.power;
    if (k.colors >= 0) s.color = taken(k.colors, goes_on, uv, level_of(k.colors, spread, metres)).rgb;
    if (k.made_of >= 0) {
        float3 of = taken(k.made_of, goes_on, uv, level_of(k.made_of, spread, metres)).rgb;
        s.metal = of.r;
        if (k.rough < 0) s.rough = lerp(ROUGHEST_MADE, SMOOTHEST_MADE, of.g);
        s.glow *= of.b;
    }
    if (k.screen >= 0) {    /* where its picture is clear it is dark */
        float4 shown = taken(k.screen, stops, uv, level_of(k.screen, spread, metres));
        s.glow = shown.rgb * shown.a * k.glow * k.power;
    }
    if (k.normals >= 0) s.normal = with_bumps(s.normal, taken(k.normals, goes_on, uv, level_of(k.normals, spread, metres)).rgb * 2 - 1, e, f, g, h);

    /* The set is seen from both sides: it always faces who looks at it. */
    if (length(faces) < THIN) faces = s.normal;
    faces = normalize(faces);
    s.flat_normal = dot(faces, way) > 0 ? -faces : faces;
    if (dot(s.normal, s.flat_normal) < 0) s.normal = -s.normal;
    float seen = dot(s.normal, -way);
    if (seen < LEAST_SEEN) s.normal = unit(s.normal - way * (LEAST_SEEN - seen));
    s.rough = clamp(s.rough, SMOOTHEST, 1);
    return s;
}

float3 mirrored_straight(surface s) { return lerp(ALL_MIRROR, s.color, s.metal); }
float3 mirrored_at(float3 straight, float cosine) { return straight + (1 - straight) * pow(1 - saturate(cosine), 5); }    /* Schlick's */

/* Of light from l, how much goes to v: what the surface scatters, and what it mirrors (GGX). mirrored: 0 for a lamp that is not. */
float3 returned(surface s, float3 v, float3 l, float mirrored)
{
    float nl = dot(s.normal, l), nv = max(dot(s.normal, v), 1e-3);
    if (nl <= 0) return 0;
    float3 h = unit(l + v), f = mirrored_at(mirrored_straight(s), dot(v, h));
    float a2 = max(square(square(s.rough)), 1e-6), nh = saturate(dot(s.normal, h));
    float d = a2 / (PI * square(nh * nh * (a2 - 1) + 1));
    float seen = 0.5 / (nl * sqrt(nv * nv * (1 - a2) + a2) + nv * sqrt(nl * nl * (1 - a2) + a2));
    return (s.color * (1 - s.metal) * (1 - f) / PI + f * d * seen * mirrored) * nl;
}

float opening(hall_lamp p, float3 to_point)    /* how much of its light goes that way */
{
    if (p.cos_half < -1) return 1;
    return smoothstep(0, 1, saturate((dot(p.way, to_point) - p.cos_half) * p.edge));
}

/* What the lamps make of a surface: of one of them, at one place on it, picked by u, from 0 to 1, and by how much each would give if nothing stood between. */
float3 by_lamps(surface s, float3 v, float u)
{
    /* The same place on each lamp: only one of them is picked, so none has to be another chance. */
    const float3 in_ball = unit(float3(any(), any(), any()) * 2 - 1) * sqrt(any());
    const uint words = HALL_LAMP_WORDS(now.lamps);
    const int3 cell = clamp(int3(floor((s.at - float3(HALL_CELLS_FROM, HALL_CELLS_LOW, HALL_CELLS_FROM)) / HALL_CELL)), 0, int3(HALL_CELLS_ACROSS, HALL_CELLS_UP, HALL_CELLS_ACROSS) - 1);
    const uint first = ((cell.z * HALL_CELLS_UP + cell.y) * HALL_CELLS_ACROSS + cell.x) * words;
    float all = 0, given = 1;
    float3 its = 0, towards = 0;
    for (uint w = 0; w < words; w++) for (uint left = reach[first + w]; left; left &= left - 1) {
        hall_lamp p = lamps[32 * w + firstbitlow(left)];
        float3 to = p.at + in_ball * p.radius - s.at;
        float d2 = max(dot(to, to), 1e-4), d = sqrt(d2);
        to /= d;
        if (dot(to, s.flat_normal) <= 0) continue;
        float o = opening(p, -to);
        if (o <= 0) continue;
        float3 gives = p.strength * o / d2 * returned(s, v, to, p.mirrored);
        float weight = bright(gives);
        if (weight <= 0) continue;
        all += weight;
        if (picks(u, weight, all)) { its = gives; given = weight; towards = to * d; }
    }
    if (all <= 0) return 0;
    float reach = length(towards);
    return blocked(s.at + s.flat_normal * OFF_THE_SURFACE, towards / reach, reach - 0.01, STOPS_LIGHT) ? 0 : its * all / given;
}
#endif
