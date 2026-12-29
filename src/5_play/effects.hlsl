/* effects.hlsl: beams of light in haze behind the dancers, dust that drifts, and petals that burst out at the chorus and at the drop.
 * In:     the camera, the moment, how strong it all is, and the lens, as effects.c hands them over
 * Out:    the light of the beams, and each mote's color
 * Test:   tests/5_play/test_film.c */
#include "camera.hlsli"
static const float now = own_0, strength = own_1, aperture = own_2, focus = own_3;
static const float BEAT = 0.3846154, FIRST = 0.1095, PI = 3.14159265;
float rnd(float n) { return frac(sin(n * 127.1 + 311.7) * 43758.5453); }

/* Beams: light scattered in haze. */
struct flat { float4 place : SV_Position; float2 at : AT; };
flat beam_vs(uint id : SV_VertexID)
{
    flat f;
    f.at = float2(id & 1 ? 1 : -1, id & 2 ? 1 : -1);
    f.place = float4(f.at, 0, 1);
    return f;
}
float haze(float3 p) { return 1 + 0.35 * sin(p.x * 1.7 + now * 0.31 + sin(p.y * 1.3 - now * 0.23)) * sin(p.z * 1.9 - now * 0.17 + p.y * 0.8); }
float phase(float cosine) { const float g = 0.4; return (1 - g * g) / pow(max(1 + g * g - 2 * g * cosine, 0.01), 1.5); }    /* Henyey-Greenstein, 1 on the mean */
float4 beam_ps(flat f) : SV_Target
{
    float3 way = normalize(forward + right * (f.at.x / camera.across) + up * (f.at.y / camera.upwards));
    const float BACK = -5.5, FRONT = -1.4; const int STEPS = 56;
    float a = (FRONT - eye.z) / way.z, b = (BACK - eye.z) / way.z, near_t = max(min(a, b), 0), far_t = max(a, b);
    float floor_t = way.y < -1e-4 ? -eye.y / way.y : 1e6;
    float end = min(min(far_t, floor_t), 40);
    float3 light = 0;
    [loop] for (uint k = 0; k < 6; k++) {
        float side = ((float)k - 2.5) * 1.25, sway = sin(now * 2 * PI / (BEAT * 16) + k * 1.1);
        float3 lamp = float3(side, 4.6, -3.4), aim = normalize(float3(-side * 0.25 + sway * 0.9, -4.6, 0.5 * cos(now * 0.6 + k)));
        float3 color = k % 3u == 0 ? float3(1, 0.82, 0.92) : k % 3u == 1 ? float3(0.84, 0.88, 1) : float3(1, 0.95, 0.80);
        float toward = phase(dot(aim, -way)), sum = 0;
        if (end > near_t) {
            float dt = (end - near_t) / STEPS;
            [loop] for (int i = 0; i < STEPS; i++) {
                float3 p = eye + way * (near_t + (i + 0.5) * dt), d = p - lamp;
                float along = dot(d, aim), wide = 0.07 + 0.13 * max(along, 0), off = length(d - aim * along) / wide;
                if (along > 0) sum += exp(-off * off * 1.8) * haze(p) * exp(-along * 0.16) * (0.2 / wide) * dt;
            }
        }
        float3 hit = eye + way * floor_t - lamp;    /* the pool of light where it lands */
        float down = dot(hit, aim), off_axis = length(hit - aim * down) / (0.07 + 0.13 * max(down, 0));
        light += color * (sum * toward * 0.62 + (floor_t < 60 ? exp(-off_axis * off_axis * 1.8) * 0.22 : 0));
    }
    float beat = frac((now - FIRST) / BEAT);
    light *= strength * (0.88 + 0.12 * exp(-beat * 4));
    return float4(1 - exp(-light), 0);
}

/* Dust on a swirling field, and petals. */
#define DUST 260
#define PETALS 170
struct mote { float4 place : SV_Position; float2 at : AT; nointerpolation float4 color : COLOR; nointerpolation float kind : KIND; };
float3 swirl(float3 p, float t)    /* the curl of a field of sines: nothing gathers or thins out in it */
{
    return float3(cos(p.y * 1.3 + t * 0.21) * 1.3 - cos(p.z * 1.1 - t * 0.17) * 1.1,
                  cos(p.z * 0.9 + t * 0.19) * 0.9 - cos(p.x * 1.2 + t * 0.13) * 1.2,
                  cos(p.x * 1.0 - t * 0.15) * 1.0 - cos(p.y * 0.8 + t * 0.23) * 0.8);
}
mote mote_vs(uint id : SV_VertexID, uint n : SV_InstanceID)
{
    mote m;
    float2 corner = float2(id & 1 ? 1 : -1, id & 2 ? 1 : -1);
    float r1 = rnd(n * 1.0 + 1), r2 = rnd(n * 1.7 + 2), r3 = rnd(n * 2.3 + 3), r4 = rnd(n * 3.1 + 4), r5 = rnd(n * 4.3 + 5);
    float3 p; float size, alpha; float3 color; m.kind = 0;
    if (n < DUST) {
        p = float3((r1 - 0.5) * 9, 0, -5.5 + 8 * r3);
        float h = frac(r2 + now * (0.018 + 0.03 * r4));
        p.y = h * 3.6;
        p += swirl(p, now) * 0.16;
        size = lerp(0.008, 0.024, r4 * r4);
        alpha = sin(h * PI) * (0.45 + 0.55 * sin(now * (1.5 + 3 * r5) + r1 * 40)) * 0.95 * saturate(strength * 1.4);
        color = r5 < 0.4 ? float3(1, 1, 1) : r5 < 0.7 ? float3(1, 0.93, 0.72) : float3(1, 0.86, 0.94);
        if (r5 > 0.86) { m.kind = 1; size *= 2.4; }    /* a small star */
    } else {
        bool drop = n >= DUST + PETALS;
        float t = now - (drop ? FIRST + 56 * 4 * BEAT : FIRST + 32 * 4 * BEAT);
        float turn = r1 * 2 * PI, out_ = 1.2 + 2.8 * r2;
        float went = (1 - exp(-max(t, 0) * 1.7)) / 1.7;
        p = float3((r3 - 0.5) * 3, 0.5, -1.5) + float3(cos(turn) * out_, 2.6 + 2.6 * r4, sin(turn) * out_ * 0.7) * went;
        p.y -= 0.42 * max(t - 0.35, 0) * (0.7 + 0.6 * r5);
        p += swirl(p + r1 * 9, now * 3) * 0.10 * saturate(t);
        size = 0.022 + 0.02 * r2;
        alpha = t < 0 ? 0 : saturate(t * 12) * saturate(p.y * 5) * saturate((7 - t) * 0.6);
        color = r5 < 0.5 ? float3(1, 0.62, 0.78) : r5 < 0.8 ? float3(1, 0.97, 0.98) : float3(0.80, 0.72, 1);
        float flip = now * (2.5 + 3 * r3) + r4 * 6, spin = now * (0.8 + r2) + r5 * 6;
        corner *= float2(1, 0.25 + 0.55 * abs(cos(flip)));
        m.kind = 2;
        m.at = float2(id & 1 ? 1 : -1, id & 2 ? 1 : -1);
        corner = float2(corner.x * cos(spin) - corner.y * sin(spin), corner.x * sin(spin) + corner.y * cos(spin));
    }
    float away = dot(p - eye, forward);
    alpha *= smoothstep(1.3, 2.2, away);    /* none right before the lens */
    float blur = aperture * abs(away - focus) / max(focus, 0.1) * 0.16;    /* fills the gaps between the pictures from the lens */
    float whole = size + blur;
    m.color = float4(color, saturate(alpha) * size * size / (whole * whole));
    m.at = float2(id & 1 ? 1 : -1, id & 2 ? 1 : -1);
    m.place = in_picture(p);
    m.place.xy += corner * whole * float2(camera.across, camera.upwards);
    if (alpha <= 0) m.place = float4(0, 0, -1, 1);
    return m;
}
float4 mote_ps(mote m) : SV_Target
{
    float r = length(m.at), a;
    if (m.kind < 0.5) a = pow(saturate(1 - r), 1.4) + 0.6 * smoothstep(0.45, 0.25, r);
    else if (m.kind < 1.5) { float2 q = abs(m.at); a = smoothstep(0.10, 0.02, q.x * q.y * 4 + r * 0.06) * saturate(1 - r) * 1.6; }
    else a = smoothstep(1, 0.88, length(float2(m.at.x, m.at.y * (1.25 + 0.45 * m.at.x))));
    return float4(m.color.rgb, saturate(a) * m.color.a);
}
