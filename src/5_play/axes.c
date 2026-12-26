/* axes.c: hands the camera to axes.hlsl, which draws the ball with the axes.
 * In:     the camera, the picture's size, and how large the screen draws letters
 * Out:    the ball, drawn into the picture
 * Test:   tests/5_play/test_axes.c */
#include "axes.h"
#include "axes_vs.h"
#include "axes_ps.h"

static ID3D12PipelineState *pipeline;

void axes_start(void)
{
    pipeline = gpu_pipeline(axes_vs, sizeof axes_vs, axes_ps, sizeof axes_ps, GPU_BLENDED);
}

void axes_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, int width, int height, UINT dots_per_inch)
{
    float constants[CAMERA_CONSTANTS + 3];
    camera_constants(camera, (float)width / (float)height, constants);
    constants[CAMERA_CONSTANTS] = (float)width;
    constants[CAMERA_CONSTANTS + 1] = (float)height;
    constants[CAMERA_CONSTANTS + 2] = (float)dots_per_inch / 96;
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, 0, _countof(constants), constants, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, 1, 0, 0);
}

void axes_stop(void) { ID3D12PipelineState_Release(pipeline); }
