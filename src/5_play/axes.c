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
    pipeline = gpu_pipeline(axes_vs, sizeof axes_vs, axes_ps, sizeof axes_ps, GPU_ON_WINDOW | GPU_BLENDED);
}

void axes_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, struct window_size window)
{
    struct camera_values values = camera_values(camera, (struct picture_size){ window.width, window.height, window.height });
    values.own_0 = (float)window.width;
    values.own_1 = (float)window.height;
    values.own_2 = (float)window.dots_per_inch / USER_DEFAULT_SCREEN_DPI;
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof values / 4, &values, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, 1, 0, 0);
}

void axes_stop(void) { ID3D12PipelineState_Release(pipeline); }
