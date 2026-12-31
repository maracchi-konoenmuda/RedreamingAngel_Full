/* hall_grain.h: has CUDA take the grain out of the light of the ray-traced stage, between two steps of Direct3D.
 * In:     buffers that hall_trace.hlsl writes; whether the picture goes on from the one before
 * Out:    the light without grain
 * Test:   tests/5_play/test_hall_motion.c */
#pragma once
#include "gpu_rays.h"
#include "light_asks.h"

bool hall_grain_start(char why[REASON_ROOM]);    /* gpu_rays_start came before. False: it cannot be done on this computer */
void hall_grain_stop(void);                      /* nothing may be under way */

/* Both give back false if the card could not, for want of memory as a rule, and say why. Then only hall_grain_stop may follow. */
bool hall_grain_size(UINT width, UINT height, char why[REASON_ROOM]);    /* its buffers are made anew; nothing may be under way */
D3D12_GPU_VIRTUAL_ADDRESS hall_grain_buffer(enum light_buffer which);

/* Between gpu_rays_begin and gpu_rays_end. What the picture's list asked for so far goes to the card, then CUDA has its turn there, then the list goes on: whatever was set in it has to be set again. samples: in each pixel of this picture; followed: so many of them brought grainy light. */
bool hall_grain_take_out(enum light_film film, UINT samples, UINT followed, char why[REASON_ROOM]);
