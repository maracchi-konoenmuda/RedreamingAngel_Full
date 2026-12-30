/* outline.hlsli: the outline round a character as formulas: her mesh again, inside out and a little larger. Both the plain floor and the ray-traced stage go by them.
 * In:     a vertex as her joints have it, and the camera; and, from whoever includes this, pose.hlsli
 * Out:    where the vertex is in the outline. Its color is in drawn.hlsli
 * Test:   tests/5_play/test_hall_face.c
 *
 * The formulas are the game's, as the earlier viewer has them. */

float3 line_normal_of(vertex v, posed p)
{
    float2 aside = v.line_normal;
    return unit(aside.x * p.tangent + aside.y * p.across + sqrt(1 - min(1, dot(aside, aside))) * p.normal);
}

/* Thin from close by, or it would be a bar; further off it grows, but less than what is seen shrinks. In m.
 * height: half of what the camera's view takes in there, in m. */
float usual_line_width(float height)
{
    float width = lerp(0.00105 * saturate(10 * height), 0.005, saturate(height - 0.1));
    return lerp(width, 0.0035, saturate(0.5 * height - 1.05));
}

/* line_width, line_back: the material's. right, up, forward: the camera's; half_height: of what its view takes in 1 m away, in m. */
float3 in_line(float3 place, float3 normal, uint4 marks, float line_width, float line_back, float3 eye, float3 right, float3 up, float3 forward, float half_height)
{
    float2 much = marks.rg / 255.0;
    float width = usual_line_width(dot(place - eye, forward) * half_height) * much.r * line_width;
    float2 way = float2(dot(normal, right), dot(normal, up));
    way /= sqrt(dot(way, way) + 1e-10);
    float3 back = unit(place - eye) * (much.g - 0.502) * line_back;
    return place + (way.x * right + way.y * up) * width + back;
}
