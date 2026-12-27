/* glow.c: spreads the light of what glows, from one size to the next.
 * In:     the stage, drawn
 * Out:    the light around what glows, in the window
 * Test:   tests/5_play/test_glow.c */
#include "glow.h"
#include "layout.h"
#include "glow_vs.h"
#include "glow_take_ps.h"
#include "glow_smaller_ps.h"
#include "glow_larger_ps.h"
#include "glow_lay_ps.h"

enum { SMALLEST = 16 };    /* pixels, of the shorter side. Smaller sizes stay dark: so the light reaches as far in a small window, for its size, as in a large one */

static ID3D12PipelineState *take, *smaller, *larger, *lay;

void glow_start(void)
{
    take = gpu_pipeline(glow_vs, sizeof glow_vs, glow_take_ps, sizeof glow_take_ps, GPU_ON_GLOW);
    smaller = gpu_pipeline(glow_vs, sizeof glow_vs, glow_smaller_ps, sizeof glow_smaller_ps, GPU_ON_GLOW);
    larger = gpu_pipeline(glow_vs, sizeof glow_vs, glow_larger_ps, sizeof glow_larger_ps, GPU_ON_GLOW | GPU_ADDED);
    lay = gpu_pipeline(glow_vs, sizeof glow_vs, glow_lay_ps, sizeof glow_lay_ps, GPU_ON_WINDOW | GPU_LIGHTENS);
}

void glow_draw(ID3D12GraphicsCommandList *list, struct glow_step step, int width, int height)
{
    ID3D12PipelineState *const ways[] = { [GLOW_TAKEN] = take, [GLOW_SMALLER] = smaller, [GLOW_LARGER] = larger, [GLOW_LAID] = lay };
    int smallest = step.reads + (step.way == GLOW_SMALLER);
    if (smallest > 0 && min(width, height) >> (smallest + 1) < SMALLEST) return;
    ID3D12GraphicsCommandList_SetPipelineState(list, ways[step.way]);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, 1, &step.reads, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 3, 1, 0, 0);
}

void glow_stop(void)
{
    ID3D12PipelineState_Release(take);
    ID3D12PipelineState_Release(smaller);
    ID3D12PipelineState_Release(larger);
    ID3D12PipelineState_Release(lay);
}
