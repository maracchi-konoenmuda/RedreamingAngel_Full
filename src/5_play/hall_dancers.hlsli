/* hall_dancers.hlsli: what a ray sees of a dancer: the drawn look of the plain floor, with what is meant to be different on the ray-traced stage.
 * In:     what a ray has met of her
 * Out:    the light that comes from there
 * Test:   tests/5_play/test_hall_dancers.c
 *
 * Different, as the owner accepted it on 29 December 2026: she is brighter; the stage's colors run along her edges; and what throws a shadow on her is she herself alone, by a ray. */
#ifndef HALL_DANCERS_HLSLI
#define HALL_DANCERS_HLSLI
#include "hall.hlsli"

ConstantBuffer<hall_dancing> dancing : register(b2);
StructuredBuffer<hall_placed> placed : register(t20);         /* of all dancers, one after another */
StructuredBuffer<uint> her_corners : register(t21);           /* three for each triangle, counted from her first vertex */
StructuredBuffer<uint> her_materials_of : register(t22);      /* one for each triangle */
StructuredBuffer<hall_painted> all_painted : register(t23);

static const float3 to_light = dancing.to_light;
#include "drawn.hlsli"

/* Set by eye in the trial of the stage. */
static const float GAIN = 1.2, SKIN_GAIN = 0.84;              /* so much brighter than on the plain floor; and skin that much less again: 1.008 in all */
static const float3 FROM_THE_LEFT = float3(1, 0.25, 0.6), FROM_THE_RIGHT = float3(0.2, 0.8, 1);    /* pink and cyan */
static const float STAGE_ALONG_EDGES = 0.55;                  /* how strong these two are */
static const float2 FROM_ASIDE = float2(0.3, 0.9);            /* how far an edge has to face to the side: there they begin, and here they are full */
static const float OWN_COLOR_ALONG_EDGES = 0.7;               /* the rest is the light's */

static const float OFF_HER = 0.003;                           /* m; a ray for her shadow begins so far off her skin, and so far towards the light */
static const float SHADOW_REACHES = 1.5;                      /* m; nothing of her is further away from the rest of her */
static const float FULLY_TURNED_TO_LIGHT = 0.25;              /* the cosine; between a right angle to the light and this her shadow fades in, as on the plain floor */
static const float GAP_BEHIND_HER = 0.06;                     /* m; with less than that behind it, an edge is none */
static const float SHARPER = 0.5;                             /* of a texture's sizes: the many samples even that out */
static const float LEAST_FACING = 0.2;                        /* seen even more from the side, a texture gets no less sharp */

bool is_dancer(met m) { return m.kind >= HALL_DANCERS; }

struct place_on_her {
    float3 at, normal, tangent, across, to_eye;
    float metres, spread, goes_round;                         /* metres: to the eye, with all mirrors between; spread: as in level_of */
    float2 uv, back_uv;
    uint4 marks;
    uint sees_her;                                            /* her bit */
    bool front;
};

uint4 marks_apart(uint marks) { return (marks >> uint4(0, 8, 16, 24)) & 0xFF; }

place_on_her place_met(met m, hall_painted k, uint triangle_, float3 from, float3 way, float metres)
{
    hall_hers hers = dancing.hers[m.kind - HALL_DANCERS];
    hall_placed a = placed[hers.first_vertex + her_corners[3 * triangle_]], b = placed[hers.first_vertex + her_corners[3 * triangle_ + 1]], c = placed[hers.first_vertex + her_corners[3 * triangle_ + 2]];
    float3 w = float3(1 - m.inside.x - m.inside.y, m.inside);
    float2 e = (b.uv - a.uv) * k.paint.piece.xy, f = (c.uv - a.uv) * k.paint.piece.xy;
    place_on_her p;
    p.at = from + way * m.metres;
    p.to_eye = -way;
    p.metres = metres + m.metres;
    p.normal = a.normal * w.x + b.normal * w.y + c.normal * w.z;
    p.tangent = a.tangent * w.x + b.tangent * w.y + c.tangent * w.z;
    p.across = a.v_goes * cross(a.normal, a.tangent) * w.x + b.v_goes * cross(b.normal, b.tangent) * w.y + c.v_goes * cross(c.normal, c.tangent) * w.z;
    p.uv = (a.uv * w.x + b.uv * w.y + c.uv * w.z) * k.paint.piece.xy + k.paint.piece.zw;
    p.back_uv = (a.back_uv * w.x + b.back_uv * w.y + c.back_uv * w.z) * k.paint.piece.xy + k.paint.piece.zw;
    p.spread = abs(e.x * f.y - e.y * f.x) / max(length(cross(b.at - a.at, c.at - a.at)), THIN);
    p.marks = marks_apart(a.marks);
    p.goes_round = p.marks.b & MARK_HAIR ? 0 : dot(w, float3(a.marks >> 24, b.marks >> 24, c.marks >> 24)) / 255;
    p.sees_her = uint(SEES_DANCER) << (m.kind - HALL_DANCERS) / HERS_ALL;
    p.front = m.front;
    return p;
}

float4 painted_at(place_on_her p, int number, float2 uv)
{
    float facing = max(abs(dot(unit(p.normal), p.to_eye)), LEAST_FACING);
    return taken(number, goes_on, uv, level_of(number, p.spread, p.metres / facing) - SHARPER);
}
int colors_of(hall_painted k) { return dancing.cleaned ? k.cleaned_colors : k.textures[TEXTURE_COLORS]; }

/* How much of the drawn light nothing of herself stops. out: the way that the seen side faces. */
float reached_on_her(place_on_her p, float3 out_)
{
    float turned = smoothstep(0, FULLY_TURNED_TO_LIGHT, dot(out_, to_light));
    return turned > 0 && blocked(p.at + (out_ + to_light) * OFF_HER, to_light, SHADOW_REACHES, p.sees_her) ? 1 - turned : 1;
}

/* Whether she ends here, before something further away or before nothing: just beside her the eye sees past her. */
bool before_a_gap(place_on_her p, float3 aside)
{
    float3 eye = p.at + p.to_eye * p.metres;
    return !blocked(eye, unit(p.at + aside * EDGE_LIGHT_WIDTH - eye), p.metres + GAP_BEHIND_HER, p.sees_her);
}

/* first: the eye sees her itself, and not in a mirror, where no light runs along her edges. */
float3 body_seen(place_on_her p, hall_painted k, bool first)
{
    float2 uv = p.front ? p.uv : p.back_uv;
    painted has;
    has.color = painted_at(p, colors_of(k), uv).rgb * k.paint.color.rgb;
    has.bump = painted_at(p, k.textures[TEXTURE_NORMALS], uv).rgb;
    has.made_of = saturate(painted_at(p, k.textures[TEXTURE_MADE_OF], uv).rgb);
    has.finish = saturate(painted_at(p, k.textures[TEXTURE_FINISH], uv).rgb);
    uint number = stuff_number(has.made_of.r);
    stuff s = k.paint.stuffs[number];
    bool is_skin = number == k.paint.skin, is_hair = (p.marks.b & MARK_HAIR) != 0;

    float3 smooth_normal = unit(p.normal), normal = turned_by_bump(aside_by_bump(has.bump, k.paint.bumps), p.normal, p.tangent, p.across, p.front);
    float facing = dot(normal, to_light), reached = reached_on_her(p, p.front ? smooth_normal : -smooth_normal);
    float light = light_reaching(light_there(facing, normal, p.goes_round, has.bump.b), reached);
    float3 lit = light_by(steps_of(light, s.softness), s, is_skin, is_hair, p.metres);

    float4 matcap = taken(k.textures[TEXTURE_MATCAPS + number], stops, float2(dot(normal, now.right), dot(normal, now.up)) * 0.5 + 0.5, 0);
    float3 color = color_there(has, matcap, k.paint.matcaps_painted, matcap_there(has.finish.b, k.paint.glows), s, is_skin, is_hair, facing, smooth_normal);
    float metal = k.paint.metallic * has.made_of.g;
    float3 matt = matt_part(color, metal);
    float3 shine = shine_color(color, metal, k.paint.highlights, s, lit) * shine_at(normal, p.to_eye, light, has.made_of.b, k.paint.glossiness * has.finish.g, s) * reached;
    float3 result = with_shine(color, matt, lit, shine) + glow_there(has.finish.b, k.paint.glows, s) * color;

    float seen = dot(normal, p.to_eye), along = edge_there(seen, p.metres, is_skin);
    if (first && along > 0) {
        float3 aside = unit(normal - p.to_eye * seen);
        if (before_a_gap(p, aside)) {
            result += light_along_edges(normal, p.to_eye, p.metres, matt, color, metal, s, is_skin) * (is_hair ? EDGE_LIGHT_ON_HAIR : 1);
            float to_the_right = dot(aside, now.right);
            result += (to_the_right > 0 ? FROM_THE_RIGHT : FROM_THE_LEFT) * (along * smoothstep(FROM_ASIDE.x, FROM_ASIDE.y, abs(to_the_right)) * STAGE_ALONG_EDGES) * lerp(1, color, OWN_COLOR_ALONG_EDGES);
        }
    }
    return result * GAIN * (is_skin ? SKIN_GAIN : 1);
}

/* metres: how far the light has come from the picture to where this ray begins. */
float3 dancer_seen(met m, float3 from, float3 way, float metres, bool first)
{
    uint t = dancing.hers[m.kind - HALL_DANCERS].first_triangle + m.triangle_;
    hall_painted k = all_painted[her_materials_of[t]];
    place_on_her p = place_met(m, k, t, from, way, metres);
    if (k.look == PAINTED_DRAWN) return body_seen(p, k, first);
    float3 color = painted_at(p, colors_of(k), p.front || !k.paint.has_back ? p.uv : p.back_uv).rgb * k.paint.color.rgb;
    /* Faces do not have their maps, lines and eyes here yet: skin in full light. */
    if (k.look == PAINTED_FACE) return color * (0.96 * LIGHT + LIGHT_EVERYWHERE) * GAIN * SKIN_GAIN;
    return color * GAIN;
}
#endif
