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

static int size_of(unsigned picture)    /* from 0, the largest */
{
    int size = 0;
    while (picture > (unsigned)GPU_GLOW << size) size++;
    return size;
}

void glow_draw(ID3D12GraphicsCommandList *list, unsigned reads, unsigned writes, int width, int height)
{
    bool from_stage = reads == GPU_STAGE, to_window = writes == GPU_WINDOW, shrinks = !from_stage && !to_window && writes > reads;
    int smallest = size_of(shrinks ? writes : from_stage ? GPU_GLOW : reads);
    if (smallest > 0 && min(width, height) >> (smallest + 1) < SMALLEST) return;
    uint32_t level = from_stage ? 0 : (uint32_t)size_of(reads);
    ID3D12GraphicsCommandList_SetPipelineState(list, from_stage ? take : to_window ? lay : shrinks ? smaller : larger);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, 1, &level, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 3, 1, 0, 0);
}

void glow_stop(void)
{
    ID3D12PipelineState_Release(take);
    ID3D12PipelineState_Release(smaller);
    ID3D12PipelineState_Release(larger);
    ID3D12PipelineState_Release(lay);
}
