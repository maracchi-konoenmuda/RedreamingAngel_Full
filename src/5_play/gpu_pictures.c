/* gpu_pictures.c: the pictures that are drawn onto: the window's, how far away all is, and the one aside.
 * In:     the window's size, and onto what is drawn next
 * Out:    pictures that can be drawn onto, and then read
 * Test:   tests/5_play/test_start.c */
#include "gpu_inside.h"

enum { ASIDE_SIDE = 1024 };               /* pixels; half a millimetre each, before a face */

static ID3D12DescriptorHeap *target_heap, *depth_heap;
static UINT target_step, depth_step;
static ID3D12Resource *targets[GPU_FRAMES], *depth, *aside;
static enum gpu_onto drawn_onto;
static bool depth_is_read;

static D3D12_CPU_DESCRIPTOR_HANDLE target_place(UINT frame)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(target_heap, &place);
    place.ptr += (SIZE_T)frame * target_step;
    return place;
}

static void take_targets(void)
{
    for (UINT i = 0; i < GPU_FRAMES; i++) {
        gpu_must(IDXGISwapChain3_GetBuffer(gpu.chain, i, &IID_ID3D12Resource, (void **)&targets[i]), "get the window's pictures");
        ID3D12Device_CreateRenderTargetView(gpu.device, targets[i], NULL, target_place(i));
    }
    gpu.current = IDXGISwapChain3_GetCurrentBackBufferIndex(gpu.chain);
}

static D3D12_CPU_DESCRIPTOR_HANDLE depth_place(bool only_read)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(depth_heap, &place);
    if (only_read) place.ptr += depth_step;
    return place;
}

static void make_depth(void)    /* how far away what is drawn is at each pixel, and its mark */
{
    depth = gpu_make_picture(GPU_DEPTH_BITS, (UINT)gpu.width, (UINT)gpu.height, 1, D3D12_RESOURCE_STATE_DEPTH_WRITE);
    D3D12_DEPTH_STENCIL_VIEW_DESC drawn = { .Format = GPU_DEPTH_FORMAT, .ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D };
    ID3D12Device_CreateDepthStencilView(gpu.device, depth, &drawn, depth_place(false));
    drawn.Flags = D3D12_DSV_FLAG_READ_ONLY_DEPTH;
    ID3D12Device_CreateDepthStencilView(gpu.device, depth, &drawn, depth_place(true));
    D3D12_SHADER_RESOURCE_VIEW_DESC read = {
        .Format = GPU_DEPTH_AS_READ, .ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
        .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING, .Texture2D = { .MipLevels = 1 },
    };
    ID3D12Device_CreateShaderResourceView(gpu.device, depth, &read, gpu_view_place(GPU_DEPTH_VIEW));
}

static void make_aside(void)
{
    aside = gpu_make_picture(GPU_ASIDE_FORMAT, ASIDE_SIDE, ASIDE_SIDE, 1, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    ID3D12Device_CreateRenderTargetView(gpu.device, aside, NULL, target_place(GPU_FRAMES));
    ID3D12Device_CreateShaderResourceView(gpu.device, aside, NULL, gpu_view_place(GPU_ASIDE_VIEW));
}

void gpu_pictures_start(void)
{
    target_heap = gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, GPU_FRAMES + 1, D3D12_DESCRIPTOR_HEAP_FLAG_NONE);
    depth_heap = gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 2, D3D12_DESCRIPTOR_HEAP_FLAG_NONE);
    target_step = ID3D12Device_GetDescriptorHandleIncrementSize(gpu.device, D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    depth_step = ID3D12Device_GetDescriptorHandleIncrementSize(gpu.device, D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
    take_targets();
    make_depth();
    make_aside();
}

void gpu_pictures_stop(void)
{
    for (int i = 0; i < GPU_FRAMES; i++) ID3D12Resource_Release(targets[i]);
    ID3D12Resource_Release(depth);
    ID3D12Resource_Release(aside);
    ID3D12DescriptorHeap_Release(target_heap);
    ID3D12DescriptorHeap_Release(depth_heap);
}

void gpu_pictures_resize(int width, int height)
{
    gpu_finish();
    for (int i = 0; i < GPU_FRAMES; i++) ID3D12Resource_Release(targets[i]);
    ID3D12Resource_Release(depth);
    gpu.width = width;
    gpu.height = height;
    gpu_must(IDXGISwapChain3_ResizeBuffers(gpu.chain, 0, (UINT)width, (UINT)height, DXGI_FORMAT_UNKNOWN, 0), "change the pictures' size");
    take_targets();
    make_depth();
}

static void change_piece(ID3D12GraphicsCommandList *in, ID3D12Resource *resource, UINT piece, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    D3D12_RESOURCE_BARRIER barrier = {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Transition = { resource, piece, before, after },
    };
    ID3D12GraphicsCommandList_ResourceBarrier(in, 1, &barrier);
}

void gpu_change(ID3D12GraphicsCommandList *in, ID3D12Resource *resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    change_piece(in, resource, D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, before, after);
}

static void cover(int wide, int high)
{
    D3D12_VIEWPORT view = { 0, 0, (float)wide, (float)high, 0, 1 };
    D3D12_RECT all = { 0, 0, wide, high };
    ID3D12GraphicsCommandList_RSSetViewports(gpu.list, 1, &view);
    ID3D12GraphicsCommandList_RSSetScissorRects(gpu.list, 1, &all);
}

static void draw_aside(void)
{
    static const float NOTHING[4] = { 0 };
    D3D12_CPU_DESCRIPTOR_HANDLE target = target_place(GPU_FRAMES);
    gpu_change(gpu.list, aside, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    ID3D12GraphicsCommandList_ClearRenderTargetView(gpu.list, target, NOTHING, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(gpu.list, 1, &target, FALSE, NULL);
    cover(ASIDE_SIDE, ASIDE_SIDE);
}

void gpu_draw_onto(enum gpu_onto onto)
{
    const D3D12_RESOURCE_STATES read = D3D12_RESOURCE_STATE_DEPTH_READ | D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    if (drawn_onto == GPU_ONTO_ASIDE) {
        gpu_change(gpu.list, aside, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        cover(gpu.width, gpu.height);
    }
    drawn_onto = onto;
    if (onto == GPU_ONTO_ASIDE) {
        draw_aside();
        return;
    }
    bool reads = onto == GPU_ONTO_COLORS;
    /* The marks, which are the second piece, stay as they are: faces leave them while the depth is read. */
    if (reads != depth_is_read)
        change_piece(gpu.list, depth, 0, reads ? D3D12_RESOURCE_STATE_DEPTH_WRITE : read, reads ? read : D3D12_RESOURCE_STATE_DEPTH_WRITE);
    depth_is_read = reads;
    D3D12_CPU_DESCRIPTOR_HANDLE target = target_place(gpu.current), farthest = depth_place(reads);
    ID3D12GraphicsCommandList_OMSetRenderTargets(gpu.list, onto != GPU_ONTO_DEPTH, &target, FALSE, &farthest);
    if (reads) gpu_use_views(gpu.list, GPU_ROOT_DRAWN, GPU_DEPTH_VIEW);
}

void gpu_pictures_begin(const float background[4])
{
    gpu_change(gpu.list, targets[gpu.current], D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
    gpu_draw_onto(GPU_ONTO_BOTH);
    ID3D12GraphicsCommandList_ClearDepthStencilView(gpu.list, depth_place(false), D3D12_CLEAR_FLAG_DEPTH | D3D12_CLEAR_FLAG_STENCIL, 1, 0, 0, NULL);
    ID3D12GraphicsCommandList_ClearRenderTargetView(gpu.list, target_place(gpu.current), background, 0, NULL);
    cover(gpu.width, gpu.height);
}

void gpu_pictures_end(ID3D12Resource *copy, const D3D12_PLACED_SUBRESOURCE_FOOTPRINT *layout)
{
    ID3D12Resource *target = targets[gpu.current];
    D3D12_RESOURCE_STATES state = D3D12_RESOURCE_STATE_RENDER_TARGET;
    if (copy) {
        gpu_change(gpu.list, target, state, D3D12_RESOURCE_STATE_COPY_SOURCE);
        state = D3D12_RESOURCE_STATE_COPY_SOURCE;
        D3D12_TEXTURE_COPY_LOCATION from = { .pResource = target, .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX };
        D3D12_TEXTURE_COPY_LOCATION to = { .pResource = copy, .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, .PlacedFootprint = *layout };
        ID3D12GraphicsCommandList_CopyTextureRegion(gpu.list, &to, 0, 0, 0, &from, NULL);
    }
    gpu_change(gpu.list, target, state, D3D12_RESOURCE_STATE_PRESENT);
}
