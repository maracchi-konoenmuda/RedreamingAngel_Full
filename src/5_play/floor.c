/* floor.c: hands the camera to floor.hlsl, which draws the floor and its dots.
 * In:     the camera
 * Out:    the floor, drawn into the picture
 * Test:   tests/5_play/test_floor.c */
#include "floor.h"
#include "film.h"
#include "floor_vs.h"
#include "floor_ps.h"

const float FLOOR_BACKGROUND[4] = { 0.055f, 0.055f, 0.055f, 1 };

static ID3D12PipelineState *pipeline;

void floor_start(void)
{
    pipeline = gpu_pipeline(floor_vs, sizeof floor_vs, floor_ps, sizeof floor_ps, GPU_BLENDED);
}

void floor_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, struct picture_size picture)
{
    struct camera_values values = camera_values(camera, picture);
    values.own_0 = FLOOR_BACKGROUND[0];
    const float *film = film_stage_color();
    if (film) { values.own_0 = film[0]; values.own_1 = film[1]; values.own_2 = film[2]; values.own_3 = 1; }
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof values / 4, &values, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, 1, 0, 0);
}

void floor_stop(void) { ID3D12PipelineState_Release(pipeline); }
