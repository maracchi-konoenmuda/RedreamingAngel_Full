/* floor.c: hands the camera to floor.hlsl, which draws the floor and its dots.
 * In:     the camera
 * Out:    the floor, drawn into the picture
 * Test:   tests/5_play/test_floor.c */
#include "floor.h"
#include "floor_vs.h"
#include "floor_ps.h"

static const float NEAR_PLANE = 0.05f;    /* m; nearer than the camera ever comes to what it looks at */
const float FLOOR_BACKGROUND[4] = { 0.055f, 0.055f, 0.055f, 1 };

static ID3D12PipelineState *pipeline;

void floor_start(void)
{
    pipeline = gpu_pipeline(floor_vs, sizeof floor_vs, floor_ps, sizeof floor_ps, false);
}

void floor_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, float width_by_height)
{
    struct camera_view v = camera_look(camera);
    float upwards = 1 / camera_half_height();
    float constants[GPU_CONSTANTS] = {
        v.eye[0], v.eye[1], v.eye[2], upwards / width_by_height,
        v.right[0], v.right[1], v.right[2], upwards,
        v.up[0], v.up[1], v.up[2], NEAR_PLANE,
        v.forward[0], v.forward[1], v.forward[2], FLOOR_BACKGROUND[0],
    };
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, 0, GPU_CONSTANTS, constants, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, 1, 0, 0);
}

void floor_stop(void) { ID3D12PipelineState_Release(pipeline); }
