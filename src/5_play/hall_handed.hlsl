/* hall_handed.hlsl: the light of the hall as DLSS takes it: in one picture every sample lies at the same place in its pixel, and in the next at another; and beside it what tells DLSS what is seen there.
 * In:     the camera, and the light that hall_light.hlsli finds
 * Out:    the pictures HANDED_LIGHT and so on of hall_layout.h; or, if our own cleaning comes first, what hall_trace.hlsl gives it, and of the pictures only the clear light and what tells how things move
 * Test:   tests/5_play/test_hall_dlss.c */
#include "hall_light.hlsli"

/* What lies in each: light_asks.h. */
RWStructuredBuffer<float4> clear_light : register(u0);
RWStructuredBuffer<float4> grainy_light : register(u3);
RWStructuredBuffer<float4> colors_seen : register(u4);
RWStructuredBuffer<float4> ways_seen : register(u5);
RWStructuredBuffer<float4> came_from : register(u6);

static const float FARTHEST = 1000;            /* m; where a ray meets nothing */
static const float NOTHING_SENDS = 0.5;        /* the color that the guide asks for there */

/* What tells DLSS how the light of a place came about. */
struct told { float3 colors, mirrored, faces; float rough; float2 motion, mirrored_motion; };

/* How much of the light of all sides a surface mirrors to the eye, by how rough it is and how it is turned: Karis' short form of what Epic's games add up beforehand ("Physically Based Shading on Mobile", 2014). */
float3 mirrored_of_all(float3 straight, float rough, float cosine)
{
    float4 r = rough * float4(-1, -0.0275, -0.572, 0.022) + float4(1, 0.0425, 1.04, -0.04);
    float a = min(r.x * r.x, exp2(-9.28 * cosine)) * r.x + r.y;
    return straight * (-1.04 * a + r.z) + 1.04 * a + r.w;
}

float2 motion_of(float3 before, float3 at) { return pixel_before(before) - pixel_now(at); }

/* What a mirror shows seems to stand behind it, as far as it stands before it. */
float3 behind_mirror(float3 of, surface s) { return of - 2 * dot(of - s.at, s.normal) * s.normal; }
float2 motion_in_mirror(surface s, float3 way)
{
    const float3 on = reflect(way, s.normal), from = s.at + s.flat_normal * OFF_THE_SURFACE;
    met m = nearest(from, on, LONGEST_RAY, SEES_SET | SEES_DARK | SEES_DANCERS);
    const float3 at = from + on * m.metres;
    return motion_of(behind_mirror(was_at(m, at), s), behind_mirror(at, s));
}

float3 her_normal(met m)
{
    hall_hers hers = dancing.hers[m.kind - HALL_DANCERS];
    float3 w = float3(1 - m.inside.x - m.inside.y, m.inside), n = 0;
    for (uint i = 0; i < 3; i++) n += w[i] * placed[hers.first_vertex + her_corners[3 * (hers.first_triangle + m.triangle_) + i]].normal;
    return unit(n);
}

told told_of(sample_seen seen, float3 way)
{
    told t;
    t.motion = t.mirrored_motion = motion_of(was_at(seen.first, seen.at), seen.at);
    t.mirrored = 0;
    if (!seen.first.any) { t.colors = NOTHING_SENDS; t.faces = 0; t.rough = 0; return t; }
    if (is_dancer(seen.first)) {               /* she is drawn: her colors are all there is, and no light changes them */
        t.colors = saturate(seen.clear);
        t.faces = her_normal(seen.first);
        if (dot(t.faces, way) > 0) t.faces = -t.faces;
        t.rough = 1;
        return t;
    }
    const surface s = seen.own;
    t.colors = saturate(s.color * (1 - s.metal) + s.glow);
    t.mirrored = mirrored_of_all(mirrored_straight(s), s.rough, saturate(dot(s.normal, -way)));
    t.faces = s.normal;
    t.rough = s.rough;
    if (!moves_by_itself(seen.first)) t.mirrored_motion = motion_in_mirror(s, way);
    return t;
}

void hand_on(uint2 pixel, uint which, float4 what)
{
    RWTexture2D<float4> to = ResourceDescriptorHeap[now.handed + which];
    to[pixel] = what;
}

[RootSignature(HALL_ROOTS)] [numthreads(8, 8, 1)]
void hand_cs(uint3 id : SV_DispatchThreadID, uint3 group : SV_GroupID, uint thread : SV_GroupIndex)
{
    by_chance = !now.cleaned_first;            /* our own cleaning wants samples that are spread evenly from pixel to pixel; DLSS takes that for a pattern of the picture */
    finer = now.finer;
    if (thread < BEAM_WORDS) seen_beams[thread] = 0;
    GroupMemoryBarrierWithGroupSync();
    find_beams(thread, way_through(group.xy * 8 + 4.0), length(float2(4 + BESIDE, 4 + BESIDE)) * pixel_angle());
    GroupMemoryBarrierWithGroupSync();
    if (id.x >= now.width || id.y >= now.height) return;
    const uint pixel = id.y * now.width + id.x;
    const float3 way = normalize(way_through(id.xy + 0.5 + float2(now.aside_x, now.aside_y)));
    float4 grainy = 0;
    sample_seen seen = (sample_seen)0;
    for (uint k = 0; k < now.followed; k++) {
        this_pixel = along(id.xy);
        this_sample = now.followed_from + now.first_followed + k;
        chance = mixed_up(pixel ^ mixed_up(this_sample * 9781));
        seen = light_from(now.eye, way, true);
        if (all(isfinite(seen.grainy))) grainy += float4(seen.grainy, square(bright(seen.grainy)));
    }
    grainy /= now.followed;
    const float3 clear = all(isfinite(seen.clear)) ? seen.clear : 0;    /* no chance has a part in it: it is the same in all of them */
    const float ahead = seen.first.any ? dot(seen.at - now.eye, now.forward) : FARTHEST;
    const float3 before = was_at(seen.first, seen.at);
    if (now.cleaned_first) {
        clear_light[pixel] = 0;                /* it goes on by itself: our own cleaning would bring together what lies at other places in the pixel, and blur it */
        hand_on(id.xy, HANDED_LIGHT, float4(clear, 1));
        grainy_light[pixel] = grainy;
        colors_seen[pixel] = seen.color;
        ways_seen[pixel] = seen.way;
        came_from[pixel] = float4(id.xy + motion_of(before, seen.at), length(before - now.eye_before), length(seen.at - now.eye) * (moves_by_itself(seen.first) ? -1 : 1));
        hand_on(id.xy, HANDED_DEPTH, HANDED_NEAR / max(ahead, HANDED_NEAR));
        hand_on(id.xy, HANDED_MOTION, float4(motion_of(before, seen.at), 0, 0));
        return;
    }
    const told t = told_of(seen, way);
    hand_on(id.xy, HANDED_LIGHT, float4(clear + grainy.rgb, 1));
    hand_on(id.xy, HANDED_DEPTH, ahead);
    hand_on(id.xy, HANDED_MOTION, float4(t.motion, 0, 0));
    hand_on(id.xy, HANDED_COLORS, float4(t.colors, 1));
    hand_on(id.xy, HANDED_MIRRORED, float4(t.mirrored, 1));
    hand_on(id.xy, HANDED_WAYS, float4(t.faces, t.rough));
    hand_on(id.xy, HANDED_MIRRORED_MOTION, float4(t.mirrored_motion, 0, 0));
}
