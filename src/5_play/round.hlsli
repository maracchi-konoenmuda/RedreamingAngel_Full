/* round.hlsli: where a point of the finer surface is, said once more for the graphics card: the formulas of src/shared/round.h, which explains them, word for word.
 * In:     where the three corners are in the pose, and which way each edge leaves them
 * Out:    the place of any point of the patch
 * Test:   tests/5_play/test_surface.c */
#define EDGE_ROUND 0
#define EDGE_LINE 1
#define EDGE_STRAIGHT 2

struct edge_end { float3 way; uint kind; };
struct round_triangle { uint3 corner; edge_end end[6]; };
struct round_point { uint triangle_of; float2 share; uint spot; };

static const float ROUND_MOST = 0.2;

float3 round_pull(float3 from, float3 to, float3 way, uint kind)
{
    float3 along = to - from, leaves = kind == EDGE_ROUND ? along - way * dot(along, way) : way, bends = 0;
    float size = length(along), leaves_long = length(leaves);
    if (kind != EDGE_STRAIGHT && size > 1e-9 && leaves_long > 1e-3 * (kind == EDGE_ROUND ? size : 1)) {
        float straight = max(dot(leaves, along) / (leaves_long * size), 0);
        bends = leaves * (size * (2.0 / 3) / ((1 + straight) * leaves_long)) - along / 3;
    }
    float off = length(bends);
    if (off > ROUND_MOST * size) bends *= ROUND_MOST * size / off;
    return from * (2.0 / 3) + to * (1.0 / 3) + bends;
}

float3 round_place(float3 at[3], float3 way[6], uint kind[6], float u, float v)
{
    float w = 1 - u - v;
    float3 ab = round_pull(at[0], at[1], way[0], kind[0]), ac = round_pull(at[0], at[2], way[1], kind[1]);
    float3 bc = round_pull(at[1], at[2], way[2], kind[2]), ba = round_pull(at[1], at[0], way[3], kind[3]);
    float3 ca = round_pull(at[2], at[0], way[4], kind[4]), cb = round_pull(at[2], at[1], way[5], kind[5]);
    float3 middle = (ab + ac + bc + ba + ca + cb) / 6 * 1.5 - (at[0] + at[1] + at[2]) / 3 * 0.5;
    return at[0] * (u * u * u) + at[1] * (v * v * v) + at[2] * (w * w * w)
         + ab * (3 * u * u * v) + ba * (3 * u * v * v) + bc * (3 * v * v * w) + cb * (3 * v * w * w) + ac * (3 * u * u * w) + ca * (3 * u * w * w)
         + middle * (6 * u * v * w);
}
