/* disc.hlsli: places spread evenly over a disc, for whatever is softened by looking at several places around one.
 * In:     nothing
 * Out:    the places, always the same ones
 * Test:   tests/5_play/test_shadow.c */

/* Place i of so many, on a disc of radius 1. Each is turned by the golden angle (in rad) from the one before, so that no two ever lie in
 * one direction; the root gives the outer rings as many as their area asks for. */
static const float GOLDEN_ANGLE = 2.399963;
float2 on_disc(uint i, uint count)
{
    float2 way;
    sincos(i * GOLDEN_ANGLE, way.y, way.x);
    return way * sqrt((i + 0.5) / count);
}
