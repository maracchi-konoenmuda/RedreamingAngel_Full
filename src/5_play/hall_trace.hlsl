/* hall_trace.hlsl: the light of the hall, by rays: the set under its lamps, haze that shows their beams, what floor and screens send on, and the dancers in their drawn look.
 * In:     the camera, and what lies in hall.hlsli
 * Out:    for each pixel the mean of all samples that were gathered since the picture began: apart what is clear and what is grainy, and what tells hall_grain.c which pixels belong together
 * Test:   tests/5_play/test_hall.c */
#include "hall_haze.hlsli"
#include "hall_motion.hlsli"
#include "hall_face.hlsli"

/* What lies in each: light_asks.h. */
RWStructuredBuffer<float4> clear_light : register(u0);
RWStructuredBuffer<float4> grainy_light : register(u3);
RWStructuredBuffer<float4> colors_seen : register(u4);
RWStructuredBuffer<float4> ways_seen : register(u5);
RWStructuredBuffer<float4> came_from : register(u6);

static const uint MOST_BOUNCES = 4;            /* ways that light goes on from surface to surface; more is hardly seen in a hall so dark */
static const float LONGEST_RAY = 500;          /* m */
/* From a surface a ray goes on by chance: as often as so many times its share of the light says, and then it counts for those that did not. What little light the dark parts of the set would send on is not worth a ray each time. */
static const float GO_ON_AT_FIRST = 4, GO_ON_LATER = 1;    /* from the surface that the eye itself sees, and from the others */
static const float LEAST_SHARE = 0.002;        /* of the light; what brings less is not followed on */
/* Single samples that are much brighter than all around would be white specks for a long time: they are cut off. */
static const float MOST_BY_HAZE = 20, MOST_LIT = 50, MOST_AT_A_BOUNCE = 5;
static const float GLOW_TELLS = 0.3;           /* how much what shines has a part in telling neighbors apart; the rest is the color of the surface */
static const float EDGE_WIDTH = 0.9;           /* pixels: how far beside its middle a pixel looks */

/* Places in the pixel, evenly spread over its samples, and more of them near its middle. Each pixel begins somewhere else. */
float2 in_pixel(uint pixel, uint number)
{
    float2 begins = float2(mixed_up(pixel), mixed_up(pixel + 77777777)) / 4294967296.0;
    float2 u = frac(begins + number * float2(0.7548776662466927, 0.5698402909980532));
    return 0.5 + float2(u.x < 0.5 ? sqrt(2 * u.x) - 1 : 1 - sqrt(2 - 2 * u.x), u.y < 0.5 ? sqrt(2 * u.y) - 1 : 1 - sqrt(2 - 2 * u.y)) * EDGE_WIDTH;
}

/* Three ways at right angles, the third of them n. */
float3x3 round_about(float3 n)
{
    float s = n.z >= 0 ? 1 : -1, a = -1 / (s + n.z), b = n.x * n.y * a;
    return float3x3(1 + s * n.x * n.x * a, s * b, -s * n.x, b, s + n.y * n.y * a, -n.y, n);
}

/* Where the light that a surface sends to the last ray may have come from: a mirror's way, or any. u: three numbers from 0 to 1 that choose. share: how much of it goes on. False if none does. */
bool goes_on_from(surface s, float3 u, inout float3 way, inout float3 share)
{
    float3 straight = mirrored_straight(s), f = mirrored_at(straight, dot(s.normal, -way));
    float3x3 about = round_about(s.normal);
    float mirror = clamp(bright(f) / (bright(f) + bright(s.color) * (1 - s.metal) + 1e-4), 0.1, 0.95), a = square(s.rough);
    float2 p = on_disc(u.xy);
    if (u.z < mirror) {    /* one of the small mirrors that can be seen from here (Heitz 2018) */
        float3 v = mul(about, -way), vh = normalize(float3(a * v.xy, max(v.z, 1e-3)));
        float3 t1 = normalize(cross(abs(vh.z) < 0.999 ? float3(0, 0, 1) : float3(1, 0, 0), vh)), t2 = cross(vh, t1);
        p.y = lerp(sqrt(1 - p.x * p.x), p.y, 0.5 * (1 + vh.z));
        float3 n = p.x * t1 + p.y * t2 + sqrt(max(0, 1 - dot(p, p))) * vh, h = normalize(float3(a * n.xy, max(n.z, 0))), l = reflect(-v, h);
        if (l.z <= 0) return false;
        float a2 = a * a;
        share *= mirrored_at(straight, dot(v, h)) * (2 * l.z / (l.z + sqrt(a2 + (1 - a2) * l.z * l.z))) / mirror;
        way = mul(l, about);
    } else {
        way = mul(float3(p, sqrt(max(0, 1 - dot(p, p)))), about);
        share *= s.color * (1 - s.metal) * (1 - f) / (1 - mirror);
    }
    return dot(way, s.flat_normal) > 0 && bright(share) >= LEAST_SHARE;
}

/* The light of the haze between the eye and what lies that far off. */
float3 haze_before(float3 eye, float3 way, float metres)
{
    return haze_by_lamps(eye, way, metres, MOST_BY_HAZE) + haze_by_glow(eye, way, metres);
}

/* All the light that comes from there along one way; and what the eye itself meets there. followed: with all that chance has a part in. */
struct sample_seen {
    float3 clear, grainy;        /* clear: what shines or is drawn, seen by the eye itself. grainy: all that chance has a part in */
    float4 color, way;           /* as in LIGHT_COLORS and LIGHT_WAYS */
    met first;
    float3 at;
};
sample_seen light_from(float3 eye, float3 way, bool followed)
{
    sample_seen seen = (sample_seen)0;
    float3 share = 1;
    float metres = 0;
    for (uint bounce = 0; bounce < MOST_BOUNCES; bounce++) {
        const hall_sight sight = { eye, way, metres };
        float pieces;
        met m = nearest_and_pieces(sight, 0, LONGEST_RAY, SEES_SET | SEES_DARK | SEES_DANCERS | SEES_OUTLINES, pieces);
        if (pieces > 0 && !is_dancer(m)) {    /* a lash that sticks out of her face, or what is laid over her, before the hall: as much haze lies before it as reaches to it */
            float behind;
            met piece;
            float3 lash = share * with_pieces(EYES | LAID, 0, sight, 0, m.metres, behind, piece);
            if (bounce > 0) seen.grainy += lash;
            else if (behind < 1) {
                float left = left_by_haze(eye, way, pieces);
                if (followed) seen.grainy += (1 - behind) * haze_before(eye, way, pieces);
                seen.clear = lash * left;
                seen.color.w = 1 - behind;
                seen.first = piece;
            }
            share *= behind;
        }
        if (bounce == 0) {
            if (followed) seen.grainy += share * haze_before(eye, way, m.metres);
            share *= left_by_haze(eye, way, m.metres);
            if (!seen.first.any) seen.first = m;
            seen.at = eye + way * seen.first.metres;
            seen.way.w = m.metres;
        }
        if (!m.any) {
            if (bounce == 0) seen.clear += share * now.sky; else seen.grainy += share * now.sky;
            return seen;
        }
        if (is_dancer(m)) {    /* she is drawn, and lit by nothing of the hall */
            float3 hers = share * dancer_seen(m, sight, bounce == 0, pieces);
            if (bounce == 0) { seen.clear = hers; seen.color.w = 1; } else seen.grainy += min(hers, MOST_AT_A_BOUNCE);
            return seen;
        }
        metres += m.metres;
        surface s = surface_of(m, eye, way, metres);
        if (bounce == 0) {
            seen.clear += share * s.glow;
            seen.color.rgb = lerp(s.color, min(s.glow, 1), GLOW_TELLS);
            seen.way.xyz = s.normal;
            if (!followed) break;
        } else seen.grainy += min(share * s.glow, MOST_AT_A_BOUNCE);
        if (bounce == 0) seen.grainy += min(share * by_lamps(s, -way), MOST_LIT);
        else seen.grainy += min(share * by_a_lamp(s, -way), MOST_AT_A_BOUNCE);
        if (!goes_on_from(s, bounce == 0 ? float3(evenly(ROW_ON_X), evenly(ROW_ON_Y), evenly(ROW_MIRROR)) : float3(any(), any(), any()), way, share)) break;
        float often = min(bright(share) * (bounce == 0 ? GO_ON_AT_FIRST : GO_ON_LATER), 1);
        if (any() >= often) break;
        share /= often;
        eye = s.at + s.flat_normal * OFF_THE_SURFACE;
    }
    return seen;
}

/* From the eye through a place in the picture, in pixels; 1 m ahead. */
float3 way_through(float2 place)
{
    float2 at = (place / float2(now.width, now.height) * 2 - 1) * float2(now.shape, -1) * now.half_height;
    return now.forward + now.right * at.x + now.up * at.y;
}

[RootSignature(HALL_ROOTS)] [numthreads(HALL_GROUP, HALL_GROUP, 1)]
void trace_cs(uint3 id : SV_DispatchThreadID, uint3 group : SV_GroupID, uint thread : SV_GroupIndex)
{
    if (thread < BEAM_WORDS) seen_beams[thread] = 0;
    GroupMemoryBarrierWithGroupSync();
    find_beams(thread, way_through(group.xy * HALL_GROUP + HALL_GROUP / 2.0), length(float2(HALL_GROUP / 2 + BESIDE, HALL_GROUP / 2 + BESIDE)) * pixel_angle());
    GroupMemoryBarrierWithGroupSync();
    if (id.x >= now.width || id.y >= now.height) return;
    uint pixel = id.y * now.width + id.x;
    float3 clear = 0, at_nearest = 0;
    float4 grainy = 0, color = 0, facing = 0;
    met nearest_met = (met)0;
    nearest_met.metres = 2 * LONGEST_RAY;
    for (uint k = 0; k < now.samples; k++) {
        uint number = now.numbers_from + now.first_sample + k;
        this_pixel = along(id.xy);
        this_sample = now.followed_from + now.first_followed + k;
        chance = mixed_up(pixel ^ mixed_up(this_sample * 9781));
        sample_seen seen = light_from(now.eye, normalize(way_through(id.xy + in_pixel(pixel, number))), k < now.followed);
        color += seen.color;
        facing += seen.way;
        if (seen.first.metres < nearest_met.metres) { nearest_met = seen.first; at_nearest = seen.at; }
        if (!all(isfinite(seen.clear + seen.grainy))) continue;
        clear += seen.clear;
        grainy += float4(seen.grainy, square(bright(seen.grainy)));
    }
    /* first 0: what lies there is of another picture, and may be anything. */
#define TAKE_IN(buffer, sum, count, first) buffer[pixel] = first == 0 ? (sum) / count : lerp(buffer[pixel], (sum) / count, count / float(first + count))
    TAKE_IN(clear_light, float4(clear, 0), now.samples, now.first_sample);
    TAKE_IN(grainy_light, grainy, now.followed, now.first_followed);
    TAKE_IN(colors_seen, color, now.samples, now.first_sample);
    TAKE_IN(ways_seen, facing, now.samples, now.first_sample);

    /* The nearest thing in the pixel says where it came from. */
    float3 before = was_at(nearest_met, at_nearest);
    came_from[pixel] = float4(id.xy + pixel_before(before) - pixel_now(at_nearest), length(before - now.eye_before), length(at_nearest - now.eye) * (moves_by_itself(nearest_met) ? -1 : 1));
}
