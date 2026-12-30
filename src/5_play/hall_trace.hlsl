/* hall_trace.hlsl: the light of the hall, by rays: the set under its lamps, haze that shows their beams, what floor and screens send on, and the dancers in their drawn look.
 * In:     the camera, and what lies in hall.hlsli
 * Out:    for each pixel the mean of all samples that were gathered since the picture began
 * Test:   tests/5_play/test_hall.c */
#include "hall_haze.hlsli"
#include "hall_face.hlsli"

RWStructuredBuffer<float4> gathered : register(u0);

static const uint MOST_BOUNCES = 4;            /* ways that light goes on from surface to surface; more is hardly seen in a hall so dark */
static const float LONGEST_RAY = 500;          /* m */
static const float LEAST_SHARE = 0.002;        /* of the light; what brings less is not followed on */
/* Single samples that are much brighter than all around would be white specks for a long time: they are cut off. */
static const float MOST_BY_HAZE = 20, MOST_LIT = 50, MOST_AT_A_BOUNCE = 5;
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

/* Where the light that a surface sends to the last ray may have come from: a mirror's way, or any. share: how much of it goes on. False if none does. */
bool goes_on_from(surface s, inout float3 way, inout float3 share)
{
    float3 straight = mirrored_straight(s), f = mirrored_at(straight, dot(s.normal, -way));
    float3x3 about = round_about(s.normal);
    float mirror = clamp(bright(f) / (bright(f) + bright(s.color) * (1 - s.metal) + 1e-4), 0.1, 0.95), a = square(s.rough);
    float2 p = on_disc(float2(any(), any()));
    if (any() < mirror) {    /* one of the small mirrors that can be seen from here (Heitz 2018) */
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

/* The light of the haze between the eye and what lies that far off. left: how much of the light from there comes through it. */
float3 haze_before(float3 eye, float3 way, float metres, out float left)
{
    float3 haze = haze_by_lamps(eye, way, metres, left);
    return min(haze, MOST_BY_HAZE) + haze_by_glow(eye, way, metres);
}

/* All the light that comes from there along one way. */
float3 light_from(float3 eye, float3 way)
{
    float3 share = 1, seen = 0;
    float metres = 0;
    for (uint bounce = 0; bounce < MOST_BOUNCES; bounce++) {
        float pieces;
        met m = nearest_and_pieces(eye, way, 0, LONGEST_RAY, SEES_SET | SEES_DARK | SEES_DANCERS | SEES_OUTLINES, pieces);
        if (pieces > 0 && !is_dancer(m)) {    /* a lash that sticks out of her face, or what is laid over her, before the hall: as much haze lies before it as reaches to it */
            float behind;
            float3 lash = with_pieces(EYES | LAID, 0, eye, way, 0, m.metres, metres, behind);
            if (bounce == 0 && behind < 1) {
                float left;
                float3 haze = haze_before(eye, way, pieces, left);
                lash = lash * left + (1 - behind) * haze;
            }
            seen += share * lash;
            share *= behind;
        }
        if (bounce == 0) {
            float left;
            seen += share * haze_before(eye, way, m.metres, left);
            share *= left;
        }
        if (!m.any) return seen + share * now.sky;
        if (is_dancer(m)) {    /* she is drawn, and lit by nothing of the hall */
            float3 hers = share * dancer_seen(m, eye, way, metres, bounce == 0, pieces);
            return seen + (bounce == 0 ? hers : min(hers, MOST_AT_A_BOUNCE));
        }
        metres += m.metres;
        surface s = surface_of(m, eye, way, metres);
        seen += bounce == 0 ? share * s.glow : min(share * s.glow, MOST_AT_A_BOUNCE);
        seen += min(share * by_lamps(s, -way), bounce == 0 ? MOST_LIT : MOST_AT_A_BOUNCE);
        if (!goes_on_from(s, way, share)) break;
        eye = s.at + s.flat_normal * OFF_THE_SURFACE;
    }
    return seen;
}

[RootSignature(HALL_ROOTS)] [numthreads(8, 8, 1)]
void trace_cs(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= now.width || id.y >= now.height) return;
    uint pixel = id.y * now.width + id.x;
    float3 sum = 0;
    for (uint k = 0; k < now.samples; k++) {
        uint number = now.first_sample + k;
        chance = mixed_up(pixel ^ mixed_up(number * 9781 + now.seed));
        float2 at = ((id.xy + in_pixel(pixel, number)) / float2(now.width, now.height) * 2 - 1) * float2(now.shape, -1) * now.half_height;
        float3 seen = light_from(now.eye, normalize(now.forward + now.right * at.x + now.up * at.y));
        sum += all(isfinite(seen)) ? seen : 0;
    }
    float part = now.samples / float(now.first_sample + now.samples);
    float3 mean = sum / now.samples;
    gathered[pixel] = float4(now.first_sample == 0 ? mean : lerp(gathered[pixel].rgb, mean, part), 1);
}
