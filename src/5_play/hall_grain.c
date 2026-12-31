/* hall_grain.c: has CUDA take the grain out of the light of the ray-traced stage, between two steps of Direct3D.
 * In:     buffers that hall_trace.hlsl writes; whether the picture goes on from the one before
 * Out:    the light without grain
 * Test:   tests/5_play/test_hall_motion.c */
#include "hall_grain.h"
#include "card.h"
#include "layout.h"

static const struct card_asks *asks;       /* NULL: it was not started */
static ID3D12Resource *buffers[LIGHT_BUFFERS];

/* did: what CUDA said. It fails most often for want of memory, and that may be free again later. */
static bool or_say(bool did, char why[REASON_ROOM])
{
    return did || refuse(why, "CUDA could not take the grain out of its light: %s. The graphics card may have too little memory left: close other programs that use it, or make the window smaller, and press F8 again.", asks->went_wrong());
}

bool hall_grain_start(char why[REASON_ROOM])
{
    if (asks) return true;
    const struct card_asks *there = card();
    if (!there) return refuse(why, "It needs NVIDIA's CUDA: card.dll is not beside the program, or it cannot be used here.");
    const LUID luid = gpu_rays_card();
    HANDLE fence = gpu_rays_fence();
    if (!gpu_had_all(why)) return false;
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

bool hall_grain_size(UINT width, UINT height, char why[REASON_ROOM])
{
    ID3D12Resource *old[LIGHT_BUFFERS];
    HANDLE handles[LIGHT_BUFFERS];
    memcpy(old, buffers, sizeof old);
    for (int i = 0; i < LIGHT_BUFFERS; i++) buffers[i] = gpu_rays_shared_buffer((size_t)width * height * sizeof(float4), &handles[i]);
    const bool did = gpu_had_all(why) && gpu_gives_turn(why) && or_say(asks->light_room((int)width, (int)height, handles), why);    /* from here on CUDA has let go of the old ones; or hall_grain_stop has it do so */
    for (int i = 0; i < LIGHT_BUFFERS; i++) {
        if (handles[i]) CloseHandle(handles[i]);
        if (old[i]) ID3D12Resource_Release(old[i]);
    }
    return did;
}

D3D12_GPU_VIRTUAL_ADDRESS hall_grain_buffer(enum light_buffer which) { return ID3D12Resource_GetGPUVirtualAddress(buffers[which]); }

bool hall_grain_take_out(enum light_film film, UINT samples, UINT followed, char why[REASON_ROOM])
{
    const struct gpu_turn turn = gpu_rays_give_turn();
    if (!gpu_gives_turn(why) || !or_say(asks->light_clean(&(struct light_asked){ film, (int)samples, (int)followed, turn.after, turn.then }), why)) return false;    /* the fence never comes to turn.then, so nobody may wait for it */
    gpu_rays_take_turn(turn);
    return true;
}
