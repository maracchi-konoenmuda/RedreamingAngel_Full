/* gpu.h: Direct3D 12: the window's pictures, one after another.
 * In:     a window, compiled shaders, and what the parts of the stage draw
 * Out:    pictures in the window; on request also as a .bmp file
 * Test:   tests/5_play/test_start.c */
#pragma once
#define COBJMACROS
#include "reason.h"
#include <windows.h>
#include <d3d12.h>
#include <stdbool.h>
#include <stdint.h>

enum { GPU_CONSTANTS = 20 };              /* 32-bit values that each draw may hand to its shaders as b0 */
enum { GPU_TEXTURES = 10 };               /* that each draw may use */
enum { GPU_MOST_TEXTURES = 256 };         /* of gpu_texture; the three have some 10 each in every outfit */
enum { GPU_PLACED_AT = 256 };             /* bytes; every kind of buffer may begin at a multiple of this */

/* What every shader may see: b0; the buffers t0 and t1; the textures from t2 on; how far away everything is, t12; GPU_HAIR_SHADE, t13; GPU_SHADOW, t14; GPU_STAGE, t15; the sizes of GPU_GLOW, from t16 on; the video's brightness, t23, and its color, t24; and more constants, b1 and b2.
 * The samplers are s0, which goes on beyond a texture's edges, and s1, which stops there; and s2, which compares: 1 where what is given is the nearer one. */
enum gpu_root { GPU_ROOT_CONSTANTS, GPU_ROOT_BUFFER, GPU_ROOT_SECOND_BUFFER, GPU_ROOT_TEXTURES, GPU_ROOT_DRAWN, GPU_ROOT_MORE_CONSTANTS, GPU_ROOT_LAST_CONSTANTS };

enum gpu_ways {
    GPU_BLENDED = 1,     /* drawn over the picture by its alpha */
    GPU_HIDDEN = 2,      /* not drawn where something nearer hides it */
    GPU_HIDES = 4,       /* hides what is farther away */
    GPU_ONE_SIDE = 8,    /* only triangles whose corners go clockwise */
    GPU_OTHER_SIDE = 16, /* only the others, and only where they are nearer than what is there */
    GPU_ASIDE = 32,      /* onto GPU_HAIR_ROUGH */
    /* Beside how far away it is, each pixel has a mark, 0 at first: the list's stencil reference. */
    GPU_MARKS = 64,             /* leaves its mark */
    GPU_WHERE_MARKED = 128,     /* only where its mark is */
    GPU_WHERE_NOT_MARKED = 256, /* only where it is not */
    GPU_ON_WINDOW = 512,        /* onto GPU_WINDOW. */
    GPU_ON_SHADOW = 1024,       /* onto GPU_SHADOW, without colors */
    GPU_ON_GLOW = 2048,         /* onto any size of GPU_GLOW. All that are for none of these are for GPU_STAGE and GPU_DEPTH */
    GPU_ADDED = 4096,           /* added to what is there */
    GPU_LIGHTENS = 8192,        /* the same, but the less, the brighter it is there: so nothing turns into a white patch */
};

/* watched: with Direct3D's debug layer, and not waiting for the screen. background: the color where nothing is on the stage. */
void gpu_start(HWND window, bool watched, const float background[4]);
void gpu_ground(const float background[4]);    /* another such color, from the next picture on */
void gpu_finish(void);                        /* waits until nothing is being drawn, before anything drawn is released */
void gpu_stop(void);                          /* also reports what the debug layer had to say */

/* pixel: NULL if only the depth is drawn, and no colors. */
ID3D12PipelineState *gpu_pipeline(const void *vertex, size_t vertex_size, const void *pixel, size_t pixel_size, unsigned ways);
ID3D12Resource *gpu_buffer(const void *data, size_t size);    /* for what stays the same for many pictures */

/* Waits until the card has it. Gives back a number to use it by; textures stay until gpu_stop. packed: 16 bytes for every 4 by 4 pixels. */
int gpu_texture(const void *data, DXGI_FORMAT format, UINT width, UINT height, UINT mips, bool packed);
/* A hidden run can have the card refuse, as if its memory were full: it gives so many more things that the ray-traced stage asks for, and then refuses so many, or all if refuses is below 0; with things below 0 it refuses none. */
void gpu_give_only(int things, int refuses);

/* For what the viewer can do without: NULL if the card does not have it. Then so is all else that is asked for like this, until gpu_had_all: so many things can be asked for one after another, and looked at together. */
ID3D12Resource *gpu_buffer_if_any(const void *data, size_t size);
ID3D12Resource *gpu_texture_if_any(const void *data, DXGI_FORMAT format, UINT width, UINT height, UINT mips);    /* the caller's own, 4 bytes for each pixel */
bool gpu_gives_turn(char why[REASON_ROOM]);               /* before each thing that CUDA or DLSS is asked for: false only if gpu_give_only says so */
bool gpu_had_all(char why[REASON_ROOM]);                  /* false: not all of it was to be had, and why. That is told once */
uint64_t gpu_holds(void);                                 /* bytes of the card's memory that this program has, CUDA's too; 0 if Windows does not say */
void gpu_when_full(bool (*let_go)(void));                 /* is asked when there is no memory for a picture of the window's size, and no picture is under way: whether it could let something go */

bool gpu_texture_is_there(int texture);                   /* whether so many were made */
int gpu_texture_set(const int textures[GPU_TEXTURES]);    /* those that are used together; gives back a number to use them by */
void gpu_use_texture_set(ID3D12GraphicsCommandList *list, int set);

/* A frame of a video: a byte of brightness for each pixel, and behind all of them two of color for every 2 by 2; row: bytes, of each row of both. */
void gpu_video_make(int width, int height);                  /* before the first picture; it stays until gpu_stop */
void gpu_video_change(const uint8_t *frame, size_t row);     /* for what is drawn from now on */

/* Between the two, parts of the stage draw into the list. The window must have a size, and so must the stage's picture, which goes into the window or a part of it. */
struct gpu_size { int width, height; };
void gpu_fit(struct gpu_size window, struct gpu_size stage);    /* makes these pictures, if they have another size so far. gpu_begin does it too */
ID3D12GraphicsCommandList *gpu_begin(struct gpu_size window, struct gpu_size stage);
/* What a picture is put together from. Each is empty when a picture begins, the window and the stage in the background's color, and the first step that writes it finds it so. */
enum gpu_picture {
    GPU_WINDOW = 1,         /* what is shown */
    GPU_STAGE = 2,          /* stage and dancers, with four samples for each pixel. The fourth of its colors says how much there does not glow */
    GPU_DEPTH = 4,          /* how far away all is that hides what is behind it, with as many samples */
    GPU_LEFT_MARKS = 8,     /* the marks that GPU_MARKS leaves, beside it */
    GPU_HAIR_ROUGH = 16,    /* one number at each pixel: a square for each dancer, one below the other. With four samples */
    GPU_HAIR_SHADE = 32,    /* the same, smooth */
    GPU_SHADOW = 64,        /* how far away all is, seen from the light */
    GPU_GLOW = 128,         /* what glows, at half the stage's size. The next bits are the smaller sizes, GLOW_SIZES in all, each half of the one before */
};
enum { GPU_MOST_ASIDE = 8 };                             /* squares */
void gpu_step(unsigned reads, unsigned writes);          /* what is drawn from now on reads and writes these; at most one of them with colors is written */
void gpu_smooth(enum gpu_picture from, enum gpu_picture to, int left, int top);    /* each pixel gets the mean of its samples. left, top: where it comes to lie, in a larger picture */
void gpu_copy_into_window(ID3D12Resource *from, int left, int top);    /* a picture that gpu_rays_picture made, as it is */
void gpu_draw_into(int left, int top, int width, int height);    /* from now on into this part, in pixels, and as if it were the whole */
void gpu_draw_aside(int which);                          /* from now on into this square, counted from 0 */
void *gpu_for_this_picture(size_t size, D3D12_GPU_VIRTUAL_ADDRESS *place);    /* memory to write to, which shaders see at that place */
void *gpu_read_often(size_t size, D3D12_GPU_VIRTUAL_ADDRESS *place);          /* the same for what several steps of the picture read, in vertex shaders: it goes over into the card's own memory once, or the card would fetch it anew in each step. All of it before gpu_all_is_placed */
void gpu_all_is_placed(void);                            /* once for each picture, before anything is drawn from it */
void gpu_part_ends(const char *what);                    /* times.h counts how long the card takes from the one before to here, under this name. It has to stay; a few for each picture */
/* Ends the picture without showing it in the window, and hands it to take: red, green, blue and one more byte; the top row first. */
void gpu_end_unseen(void (*take)(const unsigned char *pixels, int width, int height, UINT row_bytes));
void gpu_end(const wchar_t *picture);         /* the path to save it at, or NULL */
