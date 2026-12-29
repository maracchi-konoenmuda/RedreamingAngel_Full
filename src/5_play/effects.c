/* effects.c: beams of light behind the dancers, and dust and petals in the air. Only a film has them.
 * In:     the camera, the moment of the song, and what film.c keeps
 * Out:    light over the stage
 * Test:   tests/5_play/test_film.c */
#include "effects.h"
#include "film.h"
#include "song.h"
#include "beam_vs.h"
#include "beam_ps.h"
#include "mote_vs.h"
#include "mote_ps.h"

enum { MOTES = 600 };    /* as in effects.hlsl: dust, and petals of two bursts */

static ID3D12PipelineState *beams, *motes;

void effects_start(void)
{
    beams = gpu_pipeline(beam_vs, sizeof beam_vs, beam_ps, sizeof beam_ps, GPU_LIGHTENS);
    motes = gpu_pipeline(mote_vs, sizeof mote_vs, mote_ps, sizeof mote_ps, GPU_BLENDED | GPU_HIDDEN);
}

static void draw(ID3D12GraphicsCommandList *list, ID3D12PipelineState *pipeline, const struct camera *camera, struct picture_size picture, int count)
{
    const struct film_look *look = film_now();
    if (look->strength <= 0) return;
    struct camera_values values = camera_values(camera, picture);
    values.own_0 = (float)song_at();
    values.own_1 = look->strength;
    values.own_2 = look->aperture;
    values.own_3 = look->focus;
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof values / 4, &values, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 4, count, 0, 0);
}

void effects_beams(ID3D12GraphicsCommandList *list, const struct camera *camera, struct picture_size picture) { draw(list, beams, camera, picture, 1); }
void effects_motes(ID3D12GraphicsCommandList *list, const struct camera *camera, struct picture_size picture) { draw(list, motes, camera, picture, MOTES); }

void effects_stop(void)
{
    ID3D12PipelineState_Release(beams);
    ID3D12PipelineState_Release(motes);
}
