/* camera.hlsli: the camera, as every shader that draws something on the stage sees it.
 * In:     what camera_values in camera.c hands over
 * Out:    where a place on the stage lies in the picture
 * Test:   tests/5_play/test_floor.c */
#include "layout.h"

ConstantBuffer<camera_values> camera : register(b0);

static const float3 eye = camera.eye, right = camera.right, up = camera.up, forward = camera.forward;
static const float near_plane = camera.near_plane;
static const float own_0 = camera.own_0, own_1 = camera.own_1, own_2 = camera.own_2, own_3 = camera.own_3;

float4 in_picture(float3 place)
{
    float3 seen = place - eye;
    float away = dot(seen, forward);
    return float4(dot(seen, right) * camera.across, dot(seen, up) * camera.upwards, away - near_plane, away);
}

/* How far before the camera something lies, by its depth in the picture. */
float metres_away(float depth) { return near_plane / max(1 - depth, 1e-6); }
