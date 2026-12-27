/* figure.hlsl: places a character; and draws what has no drawn look, in the colors of its textures.
 * In:     what figure.hlsli says
 * Out:    her color at each pixel
 * Test:   tests/5_play/test_dance.c */
#include "figure.hlsli"

corner figure_vs(uint id : SV_VertexID)
{
    vertex v = vertices[id];
    posed p = pose(v);
    corner c;
    c.position = in_picture(p.place);
    c.uv = in_texture(v.uv);
    c.back_uv = in_texture(v.back_uv);
    c.place = p.place;
    c.normal = p.normal;
    c.tangent = p.tangent;
    c.across = p.across;
    c.marks = marks_of(v);
    c.goes_round = c.marks.b & MARK_HAIR ? 0 : c.marks.a / 255.0;
    return c;
}

float4 as_painted(corner c, bool front)
{
    float4 seen = textures[TEXTURE_COLORS].Sample(smooth, front || !material.has_back ? c.uv : c.back_uv) * material.color;
    return float4(as_seen(seen.rgb), seen.a);
}

/* Solid, whatever its alpha says: the stage would take that for a glow. */
float4 figure_ps(corner c, bool front : SV_IsFrontFace) : SV_Target { return float4(as_painted(c, front).rgb, 1); }

float4 laid_over_ps(corner c, bool front : SV_IsFrontFace) : SV_Target { return as_painted(c, front); }
