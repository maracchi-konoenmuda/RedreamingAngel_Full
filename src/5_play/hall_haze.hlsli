/* hall_haze.hlsli: thin and even haze. One sees it where a beam goes through it.
 * In:     where one looks from, which way and how far; the lamps
 * Out:    the light that the haze sends to whoever looks, and how much of what is behind it is left
 * Test:   tests/5_play/test_hall.c */
#ifndef HALL_HAZE_HLSLI
#define HALL_HAZE_HLSLI
#include "hall_surface.hlsli"

static const float FAR = 200;                 /* m; the hall is smaller */
static const float MOST_BY_GLOW = 2;          /* a rare way that finds a bright strip close by would be a white speck */

/* From where to where a ray runs through the box of haze; nothing if the first is not below the second. */
float2 in_haze(float3 eye, float3 way, float far)
{
    float3 a = (now.haze_from - eye) / way, b = (now.haze_to - eye) / way, lo = min(a, b), hi = max(a, b);
    return float2(max(0, max(lo.x, max(lo.y, lo.z))), min(far, min(hi.x, min(hi.y, hi.z))));
}

/* Only as far as the ray runs inside a lamp's cone. False if it does not. */
bool in_cone(hall_lamp p, float3 eye, float3 way, inout float2 stretch)
{
    if (p.cos_half <= 0) return true;
    float3 o = eye - p.at;
    float c2 = p.cos_half * p.cos_half, vw = dot(way, p.way), ow = dot(o, p.way);
    float a = vw * vw - c2, b = vw * ow - dot(way, o) * c2, c = ow * ow - dot(o, o) * c2, d = b * b - a * c;
    if (d <= 0) return a >= 0;
    float q = sqrt(d), r0 = (-b - q) / a, r1 = (-b + q) / a;
    if (r0 > r1) { float swap = r0; r0 = r1; r1 = swap; }
    bool in0 = ow + r0 * vw > 0, in1 = ow + r1 * vw > 0;    /* the other cone, behind the lamp, does not count */
    if (a < 0) {
        if (!in0 || !in1) return false;
        stretch = float2(max(stretch.x, r0), min(stretch.y, r1));
    } else if (in0 && in1) {
        if (vw > 0) stretch.x = max(stretch.x, r1); else stretch.y = min(stretch.y, r0);
    } else if (in1) stretch.x = max(stretch.x, r1);
    else if (in0) stretch.y = min(stretch.y, r0);
    else return false;
    return stretch.x < stretch.y;
}

/* Which lamps' cones the eye can look through anywhere in the pixels that a group of 8 by 8 works on: a bit for each. The threads of the group share the lamps among them before any of them looks at its pixel. */
groupshared uint seen_beams[HALL_MOST_LAMP_WORDS];
static const float BESIDE = 1;                /* pixels: a little more than a sample may lie outside of its pixel */

/* thread: which of the 64 of its group. middle: the way through the middle of the group's pixels, 1 m ahead. wide: how far from there its corners are, in m. */
void find_beams(uint thread, float3 middle, float wide)
{
    for (uint i = thread; i < now.lamps; i += 64) {
        hall_lamp p = lamps[i];
        float2 stretch = float2(0, length(max(abs(now.haze_from - now.eye), abs(now.haze_to - now.eye))));    /* there all haze ends */
        /* All that lies as near to the cone as the group's outermost pixel to its middle, there where it is widest: that is the same cone, begun further back. */
        if (p.cos_half > 0) p.at -= p.way * (stretch.y * wide / sqrt(1 - p.cos_half * p.cos_half));
        if (in_cone(p, now.eye, normalize(middle), stretch)) InterlockedOr(seen_beams[i / 32], 1u << i % 32);
    }
}

/* One lamp, at one place along the ray, picked by how much each would give there. left: of what lies behind the haze. */
float3 haze_by_lamps(float3 eye, float3 way, float far, out float left)
{
    float2 whole = in_haze(eye, way, far);
    float g = now.haze_forward, all = 0, t_at = 0, t_chance = 1, given = 1;
    float u = evenly(ROW_HAZE_LAMP), place = evenly(ROW_HAZE_PLACE);
    uint picked = 0;
    left = 1;
    if (whole.y <= whole.x) return 0;
    left = exp(-now.haze_density * (whole.y - whole.x));
    for (uint w = 0; w < HALL_LAMP_WORDS(now.lamps); w++) for (uint seen = seen_beams[w]; seen; seen &= seen - 1) {
        const uint i = 32 * w + firstbitlow(seen);
        hall_lamp p = lamps[i];
        float2 stretch = whole;
        if (!in_cone(p, eye, way, stretch)) continue;
        /* Places are spread evenly over the angle that the lamp sees them at: most of them near it, where the light is. */
        float middle = dot(p.at - eye, way), beside = max(length(eye + way * middle - p.at), 0.02);
        float u0 = atan((stretch.x - middle) / beside), u1 = atan((stretch.y - middle) / beside), weight = bright(p.strength) * (u1 - u0) / beside;
        if (weight <= 0) continue;
        all += weight;
        if (picks(u, weight, all)) {
            picked = i;
            given = weight;
            t_at = middle + beside * tan(lerp(u0, u1, place));
            t_chance = beside / ((u1 - u0) * (beside * beside + square(t_at - middle)));
        }
    }
    if (all <= 0) return 0;
    hall_lamp p = lamps[picked];
    float3 at = eye + way * t_at, to = p.at - at;
    float d2 = max(dot(to, to), 1e-3), d = sqrt(d2);
    to /= d;
    float o = opening(p, -to);
    if (o <= 0 || blocked(at, to, d - 0.02, STOPS_LIGHT)) return 0;
    float phase = (1 - g * g) / (4 * PI * pow(max(1 + g * g - 2 * g * dot(to, way), 1e-4), 1.5));    /* Henyey and Greenstein's */
    return p.strength * o / d2 * phase * now.haze_density * exp(-now.haze_density * (t_at - whole.x)) * all / (given * t_chance);
}

/* What screens and strips add to it: one place in it, and one way to look from there. */
float3 haze_by_glow(float3 eye, float3 way, float far)
{
    float2 whole = in_haze(eye, way, far);
    if (whole.y <= whole.x) return 0;
    float t = lerp(whole.x, whole.y, evenly(ROW_GLOW_PLACE)), z = evenly(ROW_GLOW_UP) * 2 - 1, turn = evenly(ROW_GLOW_TURN) * 2 * PI, g = now.haze_forward;
    float3 from = eye + way * t, l = float3(sqrt(1 - z * z) * float2(cos(turn), sin(turn)), z);
    met m = nearest(from, l, FAR, SEES_SET);
    if (!m.any) return 0;
    float phase = (1 - g * g) / pow(1 + g * g + 2 * g * dot(l, way), 1.5);    /* times the 4 pi of all ways */
    return min(surface_of(m, from, l, t + m.metres).glow * phase * now.haze_density * (whole.y - whole.x) * exp(-now.haze_density * (t - whole.x)), MOST_BY_GLOW);
}
#endif
