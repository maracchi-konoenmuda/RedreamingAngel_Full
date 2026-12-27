/* gpu.h: Direct3D 12: the window's pictures, one after another.
 * In:     a window, compiled shaders, and what the parts of the stage draw
 * Out:    pictures in the window; on request also as a .bmp file
 * Test:   tests/5_play/test_start.c */
#pragma once
#define COBJMACROS
#include <windows.h>
#include <d3d12.h>
#include <stdbool.h>

enum { GPU_CONSTANTS = 20 };              /* 32-bit values that each draw may hand to its shaders as b0 */
enum { GPU_TEXTURES = 10 };               /* that each draw may use */
enum { GPU_PLACED_AT = 256 };             /* bytes; every kind of buffer may begin at a multiple of this */

/* What every shader may see: b0; the buffers t0 and t1; the textures from t2 on; how far away everything is, t12; the picture aside, t13; and more constants, b1 and b2.
 * The samplers are s0, which goes on beyond a texture's edges, and s1, which stops there. */
enum gpu_root { GPU_ROOT_CONSTANTS, GPU_ROOT_BUFFER, GPU_ROOT_SECOND_BUFFER, GPU_ROOT_TEXTURES, GPU_ROOT_DRAWN, GPU_ROOT_MORE_CONSTANTS, GPU_ROOT_LAST_CONSTANTS };

enum gpu_ways {
    GPU_BLENDED = 1,     /* drawn over the picture by its alpha */
    GPU_HIDDEN = 2,      /* not drawn where something nearer hides it */
    GPU_HIDES = 4,       /* hides what is farther away */
    GPU_ONE_SIDE = 8,    /* only triangles whose corners go clockwise */
    GPU_OTHER_SIDE = 16, /* only the others, and only where they are nearer than what is there */
    GPU_ASIDE = 32,      /* onto the picture aside */
    /* Beside how far away it is, each pixel has a mark, 0 at first: the list's stencil reference. */
    GPU_MARKS = 64,             /* leaves its mark */
    GPU_WHERE_MARKED = 128,     /* only where its mark is */
    GPU_WHERE_NOT_MARKED = 256, /* only where it is not */
};

void gpu_start(HWND window, bool watched);    /* watched: with Direct3D's debug layer, and not waiting for the screen */
void gpu_finish(void);                        /* waits until nothing is being drawn, before anything drawn is released */
void gpu_stop(void);                          /* also reports what the debug layer had to say */

/* pixel: NULL if only the depth is drawn, and no colors. */
ID3D12PipelineState *gpu_pipeline(const void *vertex, size_t vertex_size, const void *pixel, size_t pixel_size, unsigned ways);
ID3D12Resource *gpu_buffer(const void *data, size_t size);    /* for what stays the same for many pictures */

/* Before the first picture. Gives back a number to use it by; textures stay until gpu_stop. packed: 16 bytes for every 4 by 4 pixels. */
int gpu_texture(const void *data, DXGI_FORMAT format, UINT width, UINT height, UINT mips, bool packed);
int gpu_texture_set(const int textures[GPU_TEXTURES]);    /* those that are used together; gives back a number to use them by */
void gpu_use_texture_set(ID3D12GraphicsCommandList *list, int set);

/* Between the two, parts of the stage draw into the list. The window must have a size. */
ID3D12GraphicsCommandList *gpu_begin(int width, int height, const float background[4]);
/* What is drawn from now on. At first both are, colors and depth. */
enum gpu_onto {
    GPU_ONTO_BOTH,
    GPU_ONTO_DEPTH,
    GPU_ONTO_COLORS,     /* shaders may read the depth meanwhile, as t12, and the picture aside, as t13 */
    GPU_ONTO_ASIDE,      /* a small square picture of one number at each pixel, 0 at first; it has no depth, and is not shown */
};
void gpu_draw_onto(enum gpu_onto onto);
void *gpu_for_this_picture(size_t size, D3D12_GPU_VIRTUAL_ADDRESS *place);    /* memory to write to, which shaders see at that place */
/* Ends the picture without showing it in the window, and hands it to take: red, green, blue and one more byte; the top row first. */
void gpu_end_unseen(void (*take)(const unsigned char *pixels, int width, int height, UINT row_bytes));
void gpu_end(const wchar_t *picture);         /* the path to save it at, or NULL */
