/* hall_face.hlsli: what a ray sees of a dancer besides her body: her face with the hair's shade on it, her eyes, both of them through her bangs, and her outline; and which of all that it is.
 * In:     what a ray has met of her
 * Out:    the light that comes from there
 * Test:   tests/5_play/test_hall_face.c
 *
 * As on the plain floor, eyes lie over a face or over what is behind her, and never over her hair and clothes; and what is seen through bangs is what would be seen without them,
 * if it is one of her brows or the like, with the eyes over it. */
#ifndef HALL_FACE_HLSLI
#define HALL_FACE_HLSLI
#include "hall_dancers.hlsli"

static head_values head;                       /* that of what is looked at just now */
#include "drawn_face.hlsli"

static const float HAIR_REACHES = 0.5;         /* m before and behind a point of the face: all that shades it lies within */
static const float FACE_BEHIND_BANGS = 0.4;    /* m; it is no further behind them */
static const float EYES_BEFORE_BANGS = 0.05;   /* m; so far a lash may stick out of them */
static const uint MOST_EYES = 8;               /* pieces of an eye that lie one over another; what is more is left out */

/* What lies over something is mixed with it in the colors of the screen, as on the plain floor; but here they may be brighter than white. */
float3 on_screen(float3 light) { light = max(light, 0); return select(light <= 0.0031308, 12.92 * light, 1.055 * pow(light, 1 / 2.4) - 0.055); }
float3 from_screen(float3 c) { return select(c <= 0.04045, c / 12.92, pow((max(c, 0) + 0.055) / 1.055, 2.4)); }
float3 laid_over(float3 below, float3 above, float covers) { return covers <= 0 ? below : covers >= 1 ? above : from_screen(lerp(on_screen(below), on_screen(above), covers)); }

/* ---- What a ray meets of her ---- */

struct her_place { uint triangle_; hall_painted k; place_on_her p; };
/* metres: how far the light has come from the picture to where this ray begins. From now on "head" is that of this place. */
her_place looked_at(met m, float3 from, float3 way, float metres)
{
    her_place h;
    h.triangle_ = dancing.hers[m.kind - HALL_DANCERS].first_triangle + m.triangle_;
    hall_belongs belongs = her_materials_of[h.triangle_];
    h.k = all_painted[belongs.material];
    h.p = place_met(m, h.k, h.triangle_, from, way, metres);
    head = heads[belongs.head];
    return h;
}

/* As nearest, but also tells whether anything lies before that which lets a ray through: some piece of an eye. */
met nearest_and_eyes(float3 from, float3 way, float near, float far, uint looks_for, out float eyes)
{
    RayDesc ray = { from, near, way, far };
    RayQuery<RAY_FLAG_CULL_BACK_FACING_TRIANGLES> q;
    q.TraceRayInline(around, RAY_FLAG_NONE, looks_for | SEES_LAID, ray);
    eyes = 0;
    while (q.Proceed()) {
        if ((q.CandidateInstanceID() - HALL_DANCERS) % HERS_ALL != HERS_EYES) continue;
        float metres = q.CandidateTriangleRayT();
        eyes = eyes > 0 ? min(eyes, metres) : metres;
    }
    return met_by(q, far);
}

/* ---- The face ---- */

on_face point_of(her_place h)
{
    on_face f;
    f.painted = painted_at(h.p, colors_of(h.k), h.p.uv);
    f.here = saturate(painted_at(h.p, h.k.textures[TEXTURE_FACE_MAP], h.p.uv));
    f.mirrored = saturate(painted_at(h.p, h.k.textures[TEXTURE_FACE_MAP], float2(1 - h.p.uv.x, h.p.uv.y)));
    f.may = h.p.back_uv;
    f.marks = h.p.marks;
    f.normal = h.p.normal;
    f.to_eye = h.p.to_eye;
    f.metres = h.p.metres;
    return f;
}

/* Whether the hair's own form, moved the way its shadow falls, lies before this point or behind it, as seen from straight before the face. Its edge is a little soft. */
bool hair_shades(met m, float3 at)
{
    float2 aside = on_disc(float2(any(), any())) * HAIR_SHADOW_SOFTNESS;
    RayDesc ray = { at + head.left * aside.x + head.top * aside.y + head.faces * HAIR_REACHES, 0, -head.faces, 2 * HAIR_REACHES };
    RayQuery<RAY_FLAG_CULL_OPAQUE> q;
    q.TraceRayInline(around, RAY_FLAG_NONE, SEES_LAID, ray);
    uint hers = m.kind - which_of_her(m) + HERS_HAIR_SHADE;
    while (q.Proceed()) if (q.CandidateInstanceID() == hers) return true;
    return false;
}

float3 face_seen(her_place h, met m)
{
    bool is_skin = face_is_skin(h.p.marks);
    float shaded = is_skin ? hair_may_shade() : 0;
    if (shaded > 0 && !hair_shades(m, h.p.at)) shaded = 0;
    return face_color(point_of(h), h.k.paint.stuffs[stuff_of(h.p.marks)], h.k.paint.color.rgb, h.k.paint.nose_line, shaded) * GAIN * (is_skin ? SKIN_GAIN : 1);
}

/* ---- The eyes ---- */

float4 eye_seen(her_place h)
{
    on_face f = point_of(h);
    f.painted *= h.k.paint.color;
    Texture2D<float4> colors = ResourceDescriptorHeap[NonUniformResourceIndex(h.k.textures[TEXTURE_EYE_COLORS])];
    float4 seen = eye_color(f, h.k.paint.stuffs[0], colors.Load(eye_color_at(h.p.marks)));
    return float4(seen.rgb * GAIN, saturate(seen.a));
}

/* below: what lies behind them. left: how much of that is still seen. first: the nearest piece that is seen, if there is any. */
float3 with_eyes(float3 below, float3 from, float3 way, float near, float far, float metres, out float left, out met first)
{
    met pieces[MOST_EYES];
    uint count = 0;
    first = (met)0;
    RayDesc ray = { from, near, way, far };
    RayQuery<RAY_FLAG_CULL_OPAQUE> q;
    q.TraceRayInline(around, RAY_FLAG_NONE, SEES_LAID, ray);
    while (q.Proceed()) {
        if (count == MOST_EYES || (q.CandidateInstanceID() - HALL_DANCERS) % HERS_ALL != HERS_EYES) continue;
        met m;
        m.any = true;
        m.front = q.CandidateTriangleFrontFace();
        m.metres = q.CandidateTriangleRayT();
        m.kind = q.CandidateInstanceID();
        m.instance = q.CandidateInstanceIndex();
        m.triangle_ = q.CandidatePrimitiveIndex();
        m.inside = q.CandidateTriangleBarycentrics();
        m.turns = (float3x3)q.CandidateObjectToWorld3x4();
        pieces[count++] = m;
    }
    /* One over another in the order in which they are drawn, not by how near they are. */
    left = 1;
    for (uint drawn = 0; drawn < count; drawn++) {
        uint next = drawn;
        for (uint i = drawn + 1; i < count; i++)
            if (pieces[i].kind < pieces[next].kind || (pieces[i].kind == pieces[next].kind && pieces[i].triangle_ < pieces[next].triangle_)) next = i;
        met m = pieces[next];
        pieces[next] = pieces[drawn];
        her_place h = looked_at(m, from, way, metres);
        if (!m.front && !h.k.both_sides) continue;
        float4 eye = eye_seen(h);
        below = laid_over(below, eye.rgb, eye.a);
        left *= 1 - eye.a;
        if (eye.a > 0 && (!first.any || m.metres < first.metres)) first = m;
    }
    return below;
}

/* ---- What bangs let through ---- */

/* bangs: how they look there. */
float3 through_her_bangs(her_place h, met m, float3 bangs, float3 from, float3 way, float metres)
{
    float through = through_bangs(painted_at(h.p, h.k.textures[TEXTURE_FINISH], h.p.front ? h.p.uv : h.p.back_uv).r, dot(head.faces, h.p.to_eye));
    if (through <= 0) return bangs;
    float eyes;
    float near = max(0, m.metres - EYES_BEFORE_BANGS);
    met b = nearest_and_eyes(from, way, near, m.metres + FACE_BEHIND_BANGS, SEES_SET | SEES_BUT_BANGS, eyes);
    if (!b.any || !is_dancer(b) || (b.kind - HALL_DANCERS) / HERS_ALL != (m.kind - HALL_DANCERS) / HERS_ALL) return bangs;
    her_place behind = looked_at(b, from, way, metres);
    if (behind.k.look != PAINTED_FACE || !behind.k.shows_through) return bangs;
    float3 seen = face_seen(behind, b);
    float left;
    met piece;
    if (eyes > 0) seen = with_eyes(seen, from, way, near, b.metres, metres, left, piece);
    return laid_over(seen, bangs, 1 - through);
}

/* ---- The outline ---- */

float3 line_seen(her_place h, met m)
{
    hall_hers hers = dancing.hers[m.kind - HALL_DANCERS];
    float3 w = float3(1 - m.inside.x - m.inside.y, m.inside), normal = 0;
    for (uint i = 0; i < 3; i++) normal += w[i] * pushed[hers.first_vertex + her_corners[3 * h.triangle_ + i]].normal;
    float3 color = painted_at(h.p, colors_of(h.k), h.p.uv).rgb;
    uint number = stuff_of(h.p.marks);
    if (h.k.look == PAINTED_DRAWN) {
        float2 of = painted_at(h.p, h.k.textures[TEXTURE_MADE_OF], h.p.uv).rg;
        color *= 1 - saturate(h.k.paint.metallic * of.g);
        number = stuff_number(of.r);
    }
    return line_color_at(normal, now.forward, color, h.k.paint.stuffs[number].line_color, h.k.paint.color.rgb) * GAIN;
}

/* ---- All of her ---- */

/* first: the eye sees her itself, and not in a mirror. eyes: as nearest_and_eyes says it. */
float3 dancer_seen(met m, float3 from, float3 way, float metres, bool first, float eyes)
{
    her_place h = looked_at(m, from, way, metres);
    if (which_of_her(m) == HERS_OUTLINE) return line_seen(h, m);
    if (h.k.look == PAINTED_FACE) {
        float3 face = face_seen(h, m);
        float left;
        met piece;
        if (eyes > 0) face = with_eyes(face, from, way, 0, m.metres, metres, left, piece);
        return face;
    }
    if (h.k.look != PAINTED_DRAWN) return painted_at(h.p, colors_of(h.k), h.p.front || !h.k.paint.has_back ? h.p.uv : h.p.back_uv).rgb * h.k.paint.color.rgb * GAIN;
    float3 body = body_seen(h.p, h.k, first);
    return first && which_of_her(m) != HERS_ONE_SIDE && which_of_her(m) != HERS_BOTH_SIDES ? through_her_bangs(h, m, body, from, way, metres) : body;
}
#endif
