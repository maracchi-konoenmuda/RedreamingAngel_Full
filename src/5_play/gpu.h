/* gpu.h: Direct3D 12: the window's pictures, one after another.
 * In:     a window, compiled shaders, and what the parts of the stage draw
 * Out:    pictures in the window; on request also as a .bmp file
 * Test:   tests/5_play/test_start.c */
#pragma once
#define COBJMACROS
#include <windows.h>
#include <d3d12.h>
#include <stdbool.h>

enum { GPU_CONSTANTS = 16 };    /* 32-bit values that each draw may hand to its shaders as b0 */

void gpu_start(HWND window, bool watched);    /* watched: with Direct3D's debug layer, and not waiting for the screen */
void gpu_finish(void);                        /* waits until nothing is being drawn, before anything drawn is released */
void gpu_stop(void);                          /* also reports what the debug layer had to say */

/* Every shader sees b0 (constants) and t0 (one buffer). blended: drawn over the picture by its alpha. */
ID3D12PipelineState *gpu_pipeline(const void *vertex, size_t vertex_size, const void *pixel, size_t pixel_size, bool blended);
ID3D12Resource *gpu_buffer(const void *data, size_t size);

/* Between the two, parts of the stage draw into the list. The window must have a size. */
ID3D12GraphicsCommandList *gpu_begin(int width, int height, const float background[4]);
void gpu_end(const wchar_t *picture);         /* the path to save it at, or NULL */
