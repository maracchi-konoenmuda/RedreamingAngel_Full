/* gpu_inside.h: what the files gpu*.c share, and nobody else needs.
 * In:     nothing
 * Out:    nothing
 * Test:   tests/5_play/test_start.c */
#pragma once
#include "gpu.h"
#include "layout.h"
#include <dxgi1_4.h>

enum { GPU_FRAMES = 2 };    /* one is shown while the next is drawn */
#define GPU_FORMAT DXGI_FORMAT_R8G8B8A8_UNORM
#define GPU_ASIDE_FORMAT DXGI_FORMAT_R8_UNORM
#define GPU_DEPTH_FORMAT DXGI_FORMAT_D32_FLOAT_S8X24_UINT
#define GPU_DEPTH_BITS DXGI_FORMAT_R32G8X24_TYPELESS                    /* the same, to be drawn onto and read */
#define GPU_DEPTH_AS_READ DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS
#define GPU_GLOW_FORMAT DXGI_FORMAT_R11G11B10_FLOAT                    /* brighter than 1 too, and in fine steps where it is faint */
#define GPU_SHADOW_FORMAT DXGI_FORMAT_D32_FLOAT
#define GPU_SHADOW_BITS DXGI_FORMAT_R32_TYPELESS
#define GPU_SHADOW_AS_READ DXGI_FORMAT_R32_FLOAT
enum { GPU_DEPTH_VIEW = 128 * GPU_TEXTURES, GPU_HAIR_SHADE_VIEW, GPU_SHADOW_VIEW, GPU_STAGE_VIEW, GPU_GLOW_VIEW, GPU_VIDEO_VIEW = GPU_GLOW_VIEW + GLOW_SIZES, GPU_VIEWS = GPU_VIDEO_VIEW + 2 };    /* what the shaders may read: the sets of textures, and after them what was drawn, and the video's frame */

extern struct gpu {
    ID3D12Device *device;
    ID3D12CommandQueue *queue;
    IDXGISwapChain3 *chain;
    ID3D12GraphicsCommandList *list;    /* what the current picture is drawn with */
    UINT current;                       /* which of the frames is being drawn */
    struct gpu_size window, stage;
} gpu;

/* gpu.c */
void gpu_must(HRESULT result, const char *what);    /* or the program stops, and says that Direct3D could not do it */
void gpu_wait_for(UINT64 mark);
bool gpu_same_size(struct gpu_size a, struct gpu_size b);
void gpu_hand_over(void);                           /* in the middle of a picture: what its list asked for so far goes to the card, and the list begins anew, with nothing set but what gpu_begin sets */
UINT64 gpu_mark(void);                              /* is reached once the card has done all it was given until now */

/* gpu_memory.c */
bool gpu_gives(void);                               /* one more of the things that gpu_give_only counts */
void gpu_could_not(HRESULT how, const char *what);  /* gpu_had_all will tell it; but without the device the program stops */
D3D12_RESOURCE_DESC gpu_about_buffer(UINT64 size, D3D12_RESOURCE_FLAGS flags);
ID3D12Resource *gpu_resource_if_any(const D3D12_RESOURCE_DESC *about, D3D12_HEAP_TYPE type, D3D12_HEAP_FLAGS flags, D3D12_RESOURCE_STATES state);
void gpu_memory_start(void);
void gpu_memory_stop(void);
void gpu_memory_begin(void);
ID3D12DescriptorHeap *gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT count, D3D12_DESCRIPTOR_HEAP_FLAGS flags);
ID3D12Resource *gpu_make_buffer(size_t size, D3D12_HEAP_TYPE type, D3D12_RESOURCE_STATES state);
ID3D12Resource *gpu_make_picture(DXGI_FORMAT format, UINT wide, UINT high, UINT mips, UINT samples,
                                 const D3D12_CLEAR_VALUE *empty, D3D12_RESOURCE_STATES state);    /* empty: NULL, or it is drawn onto, and begins so */
D3D12_CPU_DESCRIPTOR_HANDLE gpu_view_place(int view);
void gpu_use_views(ID3D12GraphicsCommandList *list, enum gpu_root as, int first);
void gpu_views_again(void);                         /* in the picture's list, after others were used there */
void gpu_view_texture(int texture, D3D12_CPU_DESCRIPTOR_HANDLE at);    /* one of gpu_texture's is to be seen from there */
ID3D12GraphicsCommandList *gpu_copying_begin(void); /* for work beside the pictures */
void gpu_copying_end(void);                         /* waits until the card has done it */

/* gpu_pipeline.c */
void gpu_pipeline_start(void);
void gpu_pipeline_stop(void);
void gpu_pipeline_begin(void);

/* gpu_pictures.c */
void gpu_pictures_start(const float background[4]);
void gpu_pictures_stop(void);
void gpu_pictures_resize(struct gpu_size window, struct gpu_size stage);
void gpu_pictures_begin(void);
void gpu_pictures_end(ID3D12Resource *copy, const D3D12_PLACED_SUBRESOURCE_FOOTPRINT *layout);    /* copy: gets the window's picture; NULL if nobody wants it */
void gpu_change(ID3D12GraphicsCommandList *in, ID3D12Resource *resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after);

/* gpu_video.c */
void gpu_video_stop(void);

/* gpu_file.c */
void gpu_write_file(const wchar_t *path, const unsigned char *pixels, int wide, int high, UINT row);

 
