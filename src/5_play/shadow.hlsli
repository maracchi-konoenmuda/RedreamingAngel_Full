/* shadow.hlsli: the stage as its light sees it, and where the light does not reach.
 * In:     how far from the light all is that it reaches, as shadow.hlsl leaves it
 * Out:    how much of the light a place on the stage gets
 * Test:   tests/5_play/test_shadow.c
 *
 * All of it hangs on the light and the stage alone, never on the camera: so a shadow stays where it is while the camera moves.
 * That is also why its softness is taken from places that are always the same, and not from ones that change from pixel to pixel. */
#include "layout.h"
#include "disc.hlsli"

Texture2D<float> from_light : register(t14);
SamplerComparisonState nearer : register(s2);                         /* 1 where what is compared is nearer to the light, or beyond the picture */

/* To the light, and how it sees the stage: this is to its right, and this up. */
static const float3 STAGE_LIGHT = normalize(float3(LIGHT_FROM_THE_FRONT));
static const float3 LIGHTS_RIGHT = normalize(cross(float3(0, 1, 0), STAGE_LIGHT)), LIGHTS_UP = cross(STAGE_LIGHT, LIGHTS_RIGHT);

/* It sees the whole stage and no more: a box, of which it is told here how far it goes across, up and towards the light. */
static const float3 STAGE_MIDDLE = float3(0, STAGE_TOP, STAGE_FRONT + STAGE_WALL) / 2, STAGE_SIZE = float3(2 * STAGE_SIDE, STAGE_TOP, STAGE_FRONT - STAGE_WALL);
static const float2 LIGHT_SEES = float2(dot(abs(LIGHTS_RIGHT), STAGE_SIZE), dot(abs(LIGHTS_UP), STAGE_SIZE));    /* m: 8.0 and 5.9 */
static const float LIGHT_REACHES = dot(abs(STAGE_LIGHT), STAGE_SIZE);                                            /* m: 8.1 */

/* On her: narrow, as the sun's. */
static const float SOFT_ON_HER = 0.005;            /* m to either side */
static const float OFF_SURFACE = 0.005;            /* m; what is so close does not shade itself */
/* On the floor: the softer, the higher above it what throws the shadow. */
static const float SOFT_ON_FLOOR = 0.012, SOFTER_BY_METRE = 0.11, SOFTEST = 0.16;      /* m to either side */
/* So many places are looked at. On her they lie 2.6 mm apart, about as far as the light's pixels. On the floor each is a step of grey, and with 48
 * a step is 2 % of the light. How far away what throws the shadow is, is only a mean, and needs fewer. */
static const uint LOOKS_ON_HER = 12, LOOKS_FOR_WHAT_THROWS = 32, LOOKS_ON_FLOOR = 48;
static const float FULLY_TURNED_TO_LIGHT = 0.25;   /* the cosine; between a right angle to the light and this, 14 degrees on, its shadows fade in */

/* Across and down from 0 to 1, and how far from the light. */
float3 in_light(float3 place)
{
    place -= STAGE_MIDDLE;
    return 0.5 + float3(dot(place, LIGHTS_RIGHT) / LIGHT_SEES.x, -dot(place, LIGHTS_UP) / LIGHT_SEES.y, -dot(place, STAGE_LIGHT) / LIGHT_REACHES);
}

/* 1: all of the light, 0: none. normal: the way that the seen side faces. */
float reached_on_her(float3 place, float3 normal)
{
    float3 at = in_light(place + (normal + STAGE_LIGHT) * OFF_SURFACE);
    float reached = 0;
    [unroll] for (uint i = 0; i < LOOKS_ON_HER; i++)
        reached += from_light.SampleCmpLevelZero(nearer, at.xy + on_disc(i, LOOKS_ON_HER) * SOFT_ON_HER / LIGHT_SEES, saturate(at.z));
    /* The drawn light goes round with the camera, and this one does not. Where she faces away from this one, only the drawn light counts. */
    return lerp(1, reached / LOOKS_ON_HER, smoothstep(0, FULLY_TURNED_TO_LIGHT, dot(normal, STAGE_LIGHT)));
}

/* How far away what throws a shadow there is, on average; 0: nothing does. at: as in_light gives it. */
float throws_from(float3 at)
{
    uint wide, high;
    from_light.GetDimensions(wide, high);
    float2 last = float2(wide, high) - 1;
    float away = 0, throwing = 0;
    for (uint i = 0; i < LOOKS_FOR_WHAT_THROWS; i++) {
        float2 there = at.xy + on_disc(i, LOOKS_FOR_WHAT_THROWS) * SOFTEST / LIGHT_SEES;
        float metres = (at.z - from_light.Load(int3(clamp(there * (last + 1), 0, last), 0))) * LIGHT_REACHES;
        if (metres > 0) { away += metres; throwing++; }
    }
    return away / max(throwing, 1);
}

/* 0: all of the light, 1: none. */
float shadow_on_floor(float3 place)
{
    float3 at = in_light(place);
    float shadow = 0, away = 0;
    if (all(abs(at.xy - 0.5) < 0.5)) away = throws_from(at);
    if (away > 0) {
        float2 soft = min(SOFT_ON_FLOOR + SOFTER_BY_METRE * away, SOFTEST) / LIGHT_SEES;
        for (uint i = 0; i < LOOKS_ON_FLOOR; i++) shadow += 1 - from_light.SampleCmpLevelZero(nearer, at.xy + on_disc(i, LOOKS_ON_FLOOR) * soft, saturate(at.z));
    }
    return shadow / LOOKS_ON_FLOOR;
}
