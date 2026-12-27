/* marks.hlsl: the lines and the numbers that tell where everything is on the stage. Both are greys, as the stage is.
 * In:     the camera, the lines on the stage, and where the numbers lie in the picture, from marks.c
 * Out:    lines at least a pixel wide, however far away, and letters as large as marks.c says
 * Test:   tests/5_play/test_marks.c */
#include "camera.hlsli"
static const float2 PICTURE = float2(own_0, own_1);    /* pixels */
static const float LINE = 0.75, NUMBER = 0.80;         /* greys */
static const uint PAPER_WIDTH = 288;                   /* pixels; as in marks.c */

float4 at_pixel(float2 pixel) { return float4(pixel.x / PICTURE.x * 2 - 1, 1 - pixel.y / PICTURE.y * 2, 0, 1); }

StructuredBuffer<mark_line> lines : register(t0);

struct line_corner { float4 place : SV_Position; noperspective float beside : BESIDE; noperspective float half_width : HALF; nointerpolation float light : LIGHT; };

/* Clipped before it is widened: what lies behind the eye has no place in the picture. */
line_corner mark_line_vs(uint id : SV_VertexID, uint which : SV_InstanceID)
{
    mark_line l = lines[which];
    float3 ends[2] = { l.from, l.to };
    float away[2] = { dot(l.from - eye, forward), dot(l.to - eye, forward) };
    line_corner c = (line_corner)0;
    if (max(away[0], away[1]) <= near_plane) return c;
    [unroll] for (int i = 0; i < 2; i++)
        if (away[i] < near_plane) {
            ends[i] = lerp(ends[i], ends[1 - i], (near_plane - away[i]) / (away[1 - i] - away[i]));
            away[i] = near_plane;
        }
    float2 pixels[2];
    [unroll] for (int k = 0; k < 2; k++) {
        float3 seen = ends[k] - eye;
        float2 at = float2(dot(seen, right) * camera.across, dot(seen, up) * camera.upwards) / away[k];
        pixels[k] = float2(at.x + 1, 1 - at.y) / 2 * PICTURE;
    }
    uint end = id >> 1;
    float2 way = pixels[1] - pixels[0];
    way = length(way) > 1e-4 ? normalize(way) : float2(1, 0);
    c.half_width = l.width * camera.upwards * PICTURE.y / 4 / away[end];
    c.beside = (id & 1 ? 1 : -1) * (max(c.half_width, 0.5) + 1);    /* a pixel more, for soft edges */
    c.place = at_pixel(pixels[end] + float2(-way.y, way.x) * c.beside);
    c.light = l.light;
    return c;
}

float4 mark_line_ps(line_corner c) : SV_Target
{
    float drawn = max(c.half_width, 0.5);
    float covered = saturate(drawn + 0.5 - abs(c.beside)) * min(1, max(c.half_width / drawn, 0.6));    /* far away it gets fainter, but is still seen */
    return float4(LINE, LINE, LINE, covered * c.light);
}

StructuredBuffer<mark_number> numbers : register(t0);
StructuredBuffer<uint> paper : register(t1);

struct number_corner { float4 place : SV_Position; float2 on_paper : PAPER; nointerpolation float4 piece : PIECE; nointerpolation float smaller : SMALLER; };

number_corner mark_number_vs(uint id : SV_VertexID, uint which : SV_InstanceID)
{
    mark_number n = numbers[which];
    float2 part = float2(id & 1, id >> 1);
    number_corner c;
    c.place = at_pixel(n.corner + part * n.size);
    c.on_paper = part * n.size / n.smaller + float2(0, n.first_row);
    c.piece = float4(0, n.first_row, n.size.x / n.smaller, n.first_row + n.size.y / n.smaller);
    c.smaller = n.smaller;
    return c;
}

/* The mean of what the pixel covers on the paper, so that small letters stay smooth and whole. */
float4 mark_number_ps(number_corner c) : SV_Target
{
    const int ACROSS = 6;
    float sum = 0;
    for (int j = 0; j < ACROSS; j++)
        for (int i = 0; i < ACROSS; i++) {
            float2 at = c.on_paper + ((float2(i, j) + 0.5) / ACROSS - 0.5) / c.smaller;
            if (any(at < c.piece.xy) || any(at >= c.piece.zw)) continue;
            uint2 on = uint2(at);
            sum += min(on.x, PAPER_WIDTH - 1) == on.x ? paper[on.y * PAPER_WIDTH + on.x] / 255.0 : 0;
        }
    return float4(NUMBER, NUMBER, NUMBER, sum / (ACROSS * ACROSS));
}
