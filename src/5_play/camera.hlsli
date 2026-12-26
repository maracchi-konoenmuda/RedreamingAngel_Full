/* camera.hlsli: the camera, as every shader that draws something on the stage sees it.
 * In:     what camera_constants in camera.c hands over
 * Out:    where a place on the stage lies in the picture
 * Test:   tests/5_play/test_floor.c */

cbuffer camera : register(b0)
{
    float3 eye;      float across;     /* from metres beside the middle, 1 m away, to the picture's edge at 1 */
    float3 right;    float upwards;
    float3 up;       float near_plane; /* m; nothing nearer to the eye is drawn */
    float3 forward;  float own_0;      /* own_0 to own_3: for the shader's own use */
    float own_1, own_2, own_3;
};

float4 in_picture(float3 place)
{
    float3 seen = place - eye;
    float away = dot(seen, forward);
    return float4(dot(seen, right) * across, dot(seen, up) * upwards, away - near_plane, away);
}
