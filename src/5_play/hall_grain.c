/* hall_grain.c: has CUDA take the grain out of the light of the ray-traced stage, between two steps of Direct3D.
 * In:     buffers that hall_trace.hlsl writes; whether the picture goes on from the one before
 * Out:    the light without grain
 * Test:   tests/5_play/test_hall_motion.c */
#include "hall_grain.h"
#include "card.h"
#include "layout.h"
#include "report.h"

static const struct card_asks *asks;       /* NULL: it was not started */
static ID3D12Resource *buffers[LIGHT_BUFFERS];

static void must(bool did) { if (!did) report_stop("The graphics card could not take the grain out of the ray-traced stage: %s.", asks->went_wrong()); }

bool hall_grain_start(char why[REASON_ROOM])
{
    if (asks) return true;
    const struct card_asks *there = card();
    if (!there) return refuse(why, "It needs NVIDIA's CUDA: card.dll is not beside the program, or it cannot be used here.");
    const LUID luid = gpu_rays_card();
    HANDLE fence = gpu_rays_fence();
    const bool began = there->light_begin(&luid, fence);
    CloseHandle(fence);
    if (!began) return refuse(why, "CUDA cannot use the graphics card that draws it: %s.", there->went_wrong());
    asks = there;
    return true;
}

static void release(void)
{
    for (int i = 0; i < LIGHT_BUFFERS; i++) if (buffers[i]) { ID3D12Resource_Release(buffers[i]); buffers[i] = NULL; }
}

void hall_grain_stop(void)
{
    if (!asks) return;
    asks->light_end();
    release();
    asks = NULL;
}

void hall_grain_size(UINT width, UINT height)
{
    ID3D12Resource *old[LIGHT_BUFFERS];
    HANDLE handles[LIGHT_BUFFERS];
    memcpy(old, buffers, sizeof old);
    for (int i = 0; i < LIGHT_BUFFERS; i++) buffers[i] = gpu_rays_shared_buffer((size_t)width * height * sizeof(float4), &handles[i]);
    must(asks->light_room((int)width, (int)height, handles));    /* from here on CUDA has let go of the old ones */
    for (int i = 0; i < LIGHT_BUFFERS; i++) {
        CloseHandle(handles[i]);
        if (old[i]) ID3D12Resource_Release(old[i]);
    }
}

D3D12_GPU_VIRTUAL_ADDRESS hall_grain_buffer(enum light_buffer which) { return ID3D12Resource_GetGPUVirtualAddress(buffers[which]); }

void hall_grain_take_out(enum light_film film, UINT samples, UINT followed)
{
    const struct gpu_turn turn = gpu_rays_give_turn();
    must(asks->light_clean(&(struct light_asked){ film, (int)samples, (int)followed, turn.after, turn.then }));
    gpu_rays_take_turn(turn);
}
