/* axes.c: hands the camera to axes.hlsl, which draws the axes and their letters.
 * In:     the camera, the picture's size, and how large the screen draws letters
 * Out:    the axes, drawn into the picture
 * Test:   tests/5_play/test_axes.c */
#include "axes.h"
#include "axes_vs.h"
#include "axes_ps.h"

static const float LETTER_HALF = 7;    /* pixels from a letter's middle to its top, on a screen of 96 dots per inch */
enum { LINES = 3 + 8 };                /* the axes, and the strokes of X, Y and Z */

static ID3D12PipelineState *pipeline;

void axes_start(void)
{
    pipeline = gpu_pipeline(axes_vs, sizeof axes_vs, axes_ps, sizeof axes_ps, true);
}

void axes_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, int width, int height, UINT dots_per_inch)
{
    float constants[CAMERA_CONSTANTS + 3];
    camera_constants(camera, (float)width / (float)height, constants);
    constants[CAMERA_CONSTANTS] = (float)width;
    constants[CAMERA_CONSTANTS + 1] = (float)height;
    constants[CAMERA_CONSTANTS + 2] = LETTER_HALF * (float)dots_per_inch / 96;
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, 0, _countof(constants), constants, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, LINES, 0, 0);
}

void axes_stop(void) { ID3D12PipelineState_Release(pipeline); }
