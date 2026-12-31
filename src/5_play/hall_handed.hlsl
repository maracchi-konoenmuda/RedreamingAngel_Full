/* hall_handed.hlsl: the light of the hall as DLSS takes it: in one picture every sample lies at the same place in its pixel, and in the next at another; and beside it what tells DLSS what is seen there.
 * In:     the camera, and the light that hall_light.hlsli finds
 * Out:    the pictures HANDED_LIGHT and so on of hall_layout.h
 * Test:   tests/5_play/test_hall_dlss.c */
#include "hall_light.hlsli"

static const float FARTHEST = 1000;            /* m; where a ray meets nothing */
static const float MIRRORS_FROM = 0.25;         /* pixels in a picture; what moves less is told to mirror less, and what stands, nothing. Else DLSS lets a floor grow darker while the camera stands, and brighter again once it moves. Found by trying */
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
    t.mirrored = mirrored_of_all(mirrored_straight(s), s.rough, saturate(dot(s.normal, -way))) * saturate(length(t.motion) / MIRRORS_FROM);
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

[RootSignature(HALL_ROOTS)] [numthreads(HALL_GROUP, HALL_GROUP, 1)]
void hand_cs(uint3 id : SV_DispatchThreadID, uint3 group : SV_GroupID, uint thread : SV_GroupIndex)
{
    by_chance = true;                          /* our own cleaning wants samples that are spread evenly from pixel to pixel; DLSS takes that for a pattern of the picture */
    finer = now.finer;
    if (thread < BEAM_WORDS) seen_beams[thread] = 0;
    GroupMemoryBarrierWithGroupSync();
    find_beams(thread, way_through(group.xy * HALL_GROUP + HALL_GROUP / 2.0), length(float2(HALL_GROUP / 2 + BESIDE, HALL_GROUP / 2 + BESIDE)) * pixel_angle());
    GroupMemoryBarrierWithGroupSync();
    if (id.x >= now.width || id.y >= now.height) return;
    const uint pixel = id.y * now.width + id.x;
    const float3 way = normalize(way_through(id.xy + 0.5 + float2(now.aside_x, now.aside_y)));
    float3 grainy = 0;
    sample_seen seen = (sample_seen)0;
    for (uint k = 0; k < now.followed; k++) {
        this_pixel = along(id.xy);
        this_sample = now.followed_from + now.first_followed + k;
        chance = mixed_up(pixel ^ mixed_up(this_sample * 9781));
        seen = light_from(now.eye, way, true);
        if (all(isfinite(seen.grainy))) grainy += seen.grainy;
    }
    grainy /= now.followed;
    const float3 clear = all(isfinite(seen.clear)) ? seen.clear : 0;    /* no chance has a part in it: it is the same in all of them */
    const float ahead = seen.first.any ? dot(seen.at - now.eye, now.forward) : FARTHEST;
    const told t = told_of(seen, way);
    hand_on(id.xy, HANDED_LIGHT, float4(clear + grainy, 1));
    hand_on(id.xy, HANDED_DEPTH, ahead);
    hand_on(id.xy, HANDED_MOTION, float4(t.motion, 0, 0));
    hand_on(id.xy, HANDED_COLORS, float4(t.colors, 1));
    hand_on(id.xy, HANDED_MIRRORED, float4(t.mirrored, 1));
    hand_on(id.xy, HANDED_WAYS, float4(t.faces, t.rough));
    hand_on(id.xy, HANDED_MIRRORED_MOTION, float4(t.mirrored_motion, 0, 0));
}
