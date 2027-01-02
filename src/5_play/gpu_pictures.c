/* gpu_pictures.c: the pictures that are drawn onto, the window's among them, and what each is while it is drawn onto or read.
 * In:     the sizes of the window and of the stage's picture, and for each step of a picture what it reads and what it writes
 * Out:    pictures that can be drawn onto, and then read
 * Test:   tests/5_play/test_smooth.c */
#include "gpu_inside.h"
#include "report.h"

enum { WINDOW, STAGE, DEPTH, MARKS, HAIR_ROUGH, HAIR_SHADE, SHADOW, GLOW, PICTURES = GLOW + GLOW_SIZES };    /* the places of enum gpu_picture's bits */
static_assert(GPU_WINDOW == 1 << WINDOW && GPU_STAGE == 1 << STAGE && GPU_DEPTH == 1 << DEPTH && GPU_LEFT_MARKS == 1 << MARKS && GPU_HAIR_ROUGH == 1 << HAIR_ROUGH &&
              GPU_HAIR_SHADE == 1 << HAIR_SHADE && GPU_SHADOW == 1 << SHADOW && GPU_GLOW == 1 << GLOW, "gpu.h names the same pictures, in the same order");
enum { HAIR_SIDE = 1024 };                /* pixels; half a millimetre each, before a face */
/* From the light the stage is 8.0 by 5.9 m (shadow.hlsli works it out): less than 2 mm for each pixel. The edge of a shadow on a dancer is 10 mm wide,
 * five of them, so its steps are not seen. */
enum { SHADOW_WIDE = 4096, SHADOW_HIGH = 3072 };

#define READ_BY_SHADERS D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE

/* The marks lie in the same memory as the depth. They are only compared and never read by a shader, so nothing changes for them. */
static const struct kind {
    DXGI_FORMAT format, drawn_as, read_as;    /* 0: it is not */
    UINT samples;
    int wide, high;                           /* pixels; 0: as the stage */
    D3D12_RESOURCE_STATES written, read;
    int view;                                 /* where shaders find it; 0: they do not read it */
    int halved;                               /* so many times, from the stage's size */
} KINDS[PICTURES] = {
    [WINDOW] = { .drawn_as = GPU_FORMAT, .samples = 1, .written = D3D12_RESOURCE_STATE_RENDER_TARGET },
    [STAGE] = { GPU_FORMAT, GPU_FORMAT, GPU_FORMAT, STAGE_SAMPLES, 0, 0, D3D12_RESOURCE_STATE_RENDER_TARGET, READ_BY_SHADERS, GPU_STAGE_VIEW },
    [DEPTH] = { GPU_DEPTH_BITS, GPU_DEPTH_FORMAT, GPU_DEPTH_AS_READ, STAGE_SAMPLES, 0, 0,
                D3D12_RESOURCE_STATE_DEPTH_WRITE, D3D12_RESOURCE_STATE_DEPTH_READ | READ_BY_SHADERS, GPU_DEPTH_VIEW },
    [HAIR_ROUGH] = { GPU_ASIDE_FORMAT, GPU_ASIDE_FORMAT, 0, STAGE_SAMPLES, HAIR_SIDE, HAIR_SIDE * GPU_MOST_ASIDE,
                     D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_RESOLVE_SOURCE, 0 },
    [HAIR_SHADE] = { GPU_ASIDE_FORMAT, 0, GPU_ASIDE_FORMAT, 1, HAIR_SIDE, HAIR_SIDE * GPU_MOST_ASIDE,
                     D3D12_RESOURCE_STATE_RESOLVE_DEST, READ_BY_SHADERS, GPU_HAIR_SHADE_VIEW },
    [SHADOW] = { GPU_SHADOW_BITS, GPU_SHADOW_FORMAT, GPU_SHADOW_AS_READ, 1, SHADOW_WIDE, SHADOW_HIGH,
                 D3D12_RESOURCE_STATE_DEPTH_WRITE, READ_BY_SHADERS, GPU_SHADOW_VIEW },
#define GLOW_OF_SIZE(n) [GLOW + n] = { GPU_GLOW_FORMAT, GPU_GLOW_FORMAT, GPU_GLOW_FORMAT, 1, 0, 0, \
                                       D3D12_RESOURCE_STATE_RENDER_TARGET, READ_BY_SHADERS, GPU_GLOW_VIEW + n, 1 + n }
    GLOW_OF_SIZE(0), GLOW_OF_SIZE(1), GLOW_OF_SIZE(2), GLOW_OF_SIZE(3), GLOW_OF_SIZE(4), GLOW_OF_SIZE(5), GLOW_OF_SIZE(6),
};
static_assert(GLOW_SIZES == 7, "each size of the glow has its line in KINDS");

static ID3D12DescriptorHeap *target_heap, *depth_heap;    /* a place for each picture, and in the first a second one for the window */
static ID3D12Resource *pictures[PICTURES], *window_pictures[GPU_FRAMES];
static D3D12_RESOURCE_STATES now[PICTURES];               /* what each is ready for */
static unsigned drawn;                                    /* those that something was drawn onto in this picture */
static float background[4];

static D3D12_CPU_DESCRIPTOR_HANDLE place_in(ID3D12DescriptorHeap *heap, D3D12_DESCRIPTOR_HEAP_TYPE type, UINT number)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(heap, &place);
    place.ptr += (SIZE_T)number * ID3D12Device_GetDescriptorHandleIncrementSize(gpu.device, type);
    return place;
}

static D3D12_CPU_DESCRIPTOR_HANDLE target_place(int picture)
{
    return place_in(target_heap, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, picture == WINDOW ? PICTURES + gpu.current : (UINT)picture);
}

enum depth_place { DRAWN_DEPTH, ONLY_READ_DEPTH, SHADOW_DEPTH, DEPTH_PLACES };
static D3D12_CPU_DESCRIPTOR_HANDLE depth_place(enum depth_place which) { return place_in(depth_heap, D3D12_DESCRIPTOR_HEAP_TYPE_DSV, which); }
static bool has_no_colors(int picture) { return picture == DEPTH || picture == MARKS || picture == SHADOW; }

static struct gpu_size size_of(int picture)
{
    const struct kind *k = &KINDS[picture];
    if (picture == WINDOW) return gpu.window;
    return k->wide ? (struct gpu_size){ k->wide, k->high } : (struct gpu_size){ max(1, gpu.stage.width >> k->halved), max(1, gpu.stage.height >> k->halved) };
}

static void take_window(void)
{
    for (UINT i = 0; i < GPU_FRAMES; i++) {
        gpu_must(IDXGISwapChain3_GetBuffer(gpu.chain, i, &IID_ID3D12Resource, (void **)&window_pictures[i]), "get the window's pictures");
        ID3D12Device_CreateRenderTargetView(gpu.device, window_pictures[i], NULL, place_in(target_heap, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, PICTURES + i));
    }
    gpu.current = IDXGISwapChain3_GetCurrentBackBufferIndex(gpu.chain);
}

static void make_depth_places(void)
{
    D3D12_DEPTH_STENCIL_VIEW_DESC about = { .Format = GPU_DEPTH_FORMAT, .ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2DMS };
    ID3D12Device_CreateDepthStencilView(gpu.device, pictures[DEPTH], &about, depth_place(DRAWN_DEPTH));
    about.Flags = D3D12_DSV_FLAG_READ_ONLY_DEPTH;
    ID3D12Device_CreateDepthStencilView(gpu.device, pictures[DEPTH], &about, depth_place(ONLY_READ_DEPTH));
}

static void make_shadow_place(void)
{
    D3D12_DEPTH_STENCIL_VIEW_DESC about = { .Format = GPU_SHADOW_FORMAT, .ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D };
    ID3D12Device_CreateDepthStencilView(gpu.device, pictures[SHADOW], &about, depth_place(SHADOW_DEPTH));
}

static void make(int picture)
{
    const struct kind *k = &KINDS[picture];
    D3D12_CLEAR_VALUE empty = { .Format = k->drawn_as };
    if (has_no_colors(picture)) empty.DepthStencil = (D3D12_DEPTH_STENCIL_VALUE){ 1, 0 };
    if (picture == STAGE) for (int i = 0; i < 4; i++) empty.Color[i] = background[i];
    pictures[picture] = gpu_make_picture(k->format, (UINT)size_of(picture).width, (UINT)size_of(picture).height, 1, k->samples, k->drawn_as ? &empty : NULL, k->written);
    now[picture] = k->written;
    if (picture == DEPTH) make_depth_places();
    else if (picture == SHADOW) make_shadow_place();
    else if (k->drawn_as) ID3D12Device_CreateRenderTargetView(gpu.device, pictures[picture], NULL, target_place(picture));
    if (!k->view) return;
    D3D12_SHADER_RESOURCE_VIEW_DESC read = {
        .Format = k->read_as, .ViewDimension = k->samples > 1 ? D3D12_SRV_DIMENSION_TEXTURE2DMS : D3D12_SRV_DIMENSION_TEXTURE2D,
        .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
    };
    if (k->samples == 1) read.Texture2D.MipLevels = 1;
    ID3D12Device_CreateShaderResourceView(gpu.device, pictures[picture], &read, gpu_view_place(k->view));
}

static bool has_stage_size(int picture) { return !KINDS[picture].wide; }

/* fixed: also those whose size never changes. */
static void make_all(bool fixed)
{
    for (int i = 0; i < PICTURES; i++) if (KINDS[i].format && (fixed || has_stage_size(i))) make(i);
}

static void release_window(void) { for (int i = 0; i < GPU_FRAMES; i++) ID3D12Resource_Release(window_pictures[i]); }

static void release_all(bool fixed)
{
    for (int i = 0; i < PICTURES; i++) if (KINDS[i].format && (fixed || has_stage_size(i))) ID3D12Resource_Release(pictures[i]);
}

/* Any card for Direct3D 12 should be able to; one that is not says so here, and not by a wrong picture. */
static void ask_for_samples(void)
{
    for (int i = 0; i < PICTURES; i++) {
        if (KINDS[i].samples < 2) continue;
        D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS asked = { .Format = KINDS[i].drawn_as, .SampleCount = KINDS[i].samples };
        if (FAILED(ID3D12Device_CheckFeatureSupport(gpu.device, D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS, &asked, sizeof asked)) || !asked.NumQualityLevels)
            report_stop("This graphics card cannot smooth edges: it does not take %u samples for each pixel (format %d).", KINDS[i].samples, KINDS[i].drawn_as);
    }
}

void gpu_pictures_start(const float around[4])
{
    for (int i = 0; i < 4; i++) background[i] = around[i];
    ask_for_samples();
    target_heap = gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, PICTURES + GPU_FRAMES, D3D12_DESCRIPTOR_HEAP_FLAG_NONE);
    depth_heap = gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, DEPTH_PLACES, D3D12_DESCRIPTOR_HEAP_FLAG_NONE);
    take_window();
    make_all(true);
}

void gpu_pictures_stop(void)
{
    release_window();
    release_all(true);
    ID3D12DescriptorHeap_Release(target_heap);
    ID3D12DescriptorHeap_Release(depth_heap);
}

void gpu_pictures_resize(struct gpu_size window, struct gpu_size stage)
{
    gpu_finish();
    release_all(false);
    if (!gpu_same_size(window, gpu.window)) {
        release_window();
        gpu_must(IDXGISwapChain3_ResizeBuffers(gpu.chain, 0, (UINT)window.width, (UINT)window.height, DXGI_FORMAT_UNKNOWN, 0), "change the pictures' size");
        gpu.window = window;
        take_window();
    }
    gpu.stage = stage;
    make_all(false);
}

/* The memory of the stage's picture is made for being emptied to one color, so it is made anew. */
void gpu_ground(const float around[4])
{
    if (!memcmp(background, around, sizeof background)) return;
    memcpy(background, around, sizeof background);
    gpu_pictures_resize(gpu.window, gpu.stage);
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

static void make_ready(int picture, D3D12_RESOURCE_STATES state)
{
    if (picture == MARKS || now[picture] == state) return;
    /* The depth is the first piece of its memory. */
    change_piece(gpu.list, pictures[picture], picture == DEPTH ? 0 : D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, now[picture], state);
    now[picture] = state;
}

void gpu_draw_into(int left, int top, int across, int down)
{
    D3D12_VIEWPORT view = { (float)left, (float)top, (float)across, (float)down, 0, 1 };
    D3D12_RECT all = { left, top, left + across, top + down };
    ID3D12GraphicsCommandList_RSSetViewports(gpu.list, 1, &view);
    ID3D12GraphicsCommandList_RSSetScissorRects(gpu.list, 1, &all);
}

/* Nobody wants what the last picture left there. */
static void empty(int picture)
{
    static const float NOTHING[4] = { 0 };
    if (picture == DEPTH)
        ID3D12GraphicsCommandList_ClearDepthStencilView(gpu.list, depth_place(DRAWN_DEPTH), D3D12_CLEAR_FLAG_DEPTH | D3D12_CLEAR_FLAG_STENCIL, 1, 0, 0, NULL);
    else if (picture == SHADOW) ID3D12GraphicsCommandList_ClearDepthStencilView(gpu.list, depth_place(SHADOW_DEPTH), D3D12_CLEAR_FLAG_DEPTH, 1, 0, 0, NULL);
    else if (picture != MARKS)
        ID3D12GraphicsCommandList_ClearRenderTargetView(gpu.list, target_place(picture), picture == STAGE || picture == WINDOW ? background : NOTHING, 0, NULL);
}

void gpu_step(unsigned reads, unsigned writes)
{
    int onto = -1, as_large_as = 0;    /* the one with colors, if any */
    for (int i = 0; i < PICTURES; i++) {
        if (writes & 1u << i) make_ready(i, KINDS[i].written);
        else if (reads & 1u << i) make_ready(i, KINDS[i].read);
        if (writes & 1u << i) as_large_as = i;
        if (writes & 1u << i && !has_no_colors(i)) onto = i;
    }
    bool with_depth = onto == STAGE || writes & (GPU_DEPTH | GPU_SHADOW);
    D3D12_CPU_DESCRIPTOR_HANDLE target = target_place(max(onto, 0)), farthest = depth_place(
        writes & GPU_SHADOW ? SHADOW_DEPTH : now[DEPTH] == KINDS[DEPTH].written ? DRAWN_DEPTH : ONLY_READ_DEPTH);
    ID3D12GraphicsCommandList_OMSetRenderTargets(gpu.list, onto >= 0, onto >= 0 ? &target : NULL, FALSE, with_depth ? &farthest : NULL);
    for (int i = 0; i < PICTURES; i++) if (writes & ~drawn & 1u << i) empty(i);
    drawn |= writes;
    gpu_draw_into(0, 0, size_of(as_large_as).width, size_of(as_large_as).height);
}

void gpu_smooth(enum gpu_picture from, enum gpu_picture to, int left, int top)
{
    int rough = 0, smooth = 0;
    while (!(from & 1u << rough)) rough++;
    while (!(to & 1u << smooth)) smooth++;
    bool fills = gpu_same_size(size_of(rough), size_of(smooth));
    if (!fills && !(drawn & to)) {
        make_ready(smooth, KINDS[smooth].written);
        empty(smooth);
    }
    drawn |= to;
    make_ready(rough, D3D12_RESOURCE_STATE_RESOLVE_SOURCE);
    make_ready(smooth, D3D12_RESOURCE_STATE_RESOLVE_DEST);
    if (fills) { ID3D12GraphicsCommandList_ResolveSubresource(gpu.list, pictures[smooth], 0, pictures[rough], 0, KINDS[rough].format); return; }
    ID3D12GraphicsCommandList1 *list;
    gpu_must(ID3D12GraphicsCommandList_QueryInterface(gpu.list, &IID_ID3D12GraphicsCommandList1, (void **)&list), "smooth into a part of a picture");
    ID3D12GraphicsCommandList1_ResolveSubresourceRegion(list, pictures[smooth], 0, (UINT)left, (UINT)top, pictures[rough], 0, NULL, KINDS[rough].format, D3D12_RESOLVE_MODE_AVERAGE);
    ID3D12GraphicsCommandList1_Release(list);
}

void gpu_copy_into_window(ID3D12Resource *from, int left, int top)
{
    if (!(drawn & GPU_WINDOW)) {
        make_ready(WINDOW, KINDS[WINDOW].written);
        empty(WINDOW);
    }
    drawn |= GPU_WINDOW;
    make_ready(WINDOW, D3D12_RESOURCE_STATE_COPY_DEST);
    gpu_change(gpu.list, from, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE);
    D3D12_TEXTURE_COPY_LOCATION to = { .pResource = pictures[WINDOW] }, of = { .pResource = from };
    ID3D12GraphicsCommandList_CopyTextureRegion(gpu.list, &to, (UINT)left, (UINT)top, 0, &of, NULL);
    gpu_change(gpu.list, from, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
}

void gpu_draw_aside(int which) { gpu_draw_into(0, which * HAIR_SIDE, HAIR_SIDE, HAIR_SIDE); }

void gpu_pictures_begin(void)
{
    pictures[WINDOW] = window_pictures[gpu.current];
    now[WINDOW] = D3D12_RESOURCE_STATE_PRESENT;
    drawn = 0;
    gpu_use_views(gpu.list, GPU_ROOT_DRAWN, GPU_DEPTH_VIEW);
}

void gpu_pictures_end(ID3D12Resource *copy, const D3D12_PLACED_SUBRESOURCE_FOOTPRINT *layout)
{
    if (copy) {
        make_ready(WINDOW, D3D12_RESOURCE_STATE_COPY_SOURCE);
        D3D12_TEXTURE_COPY_LOCATION from = { .pResource = pictures[WINDOW], .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX };
        D3D12_TEXTURE_COPY_LOCATION to = { .pResource = copy, .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, .PlacedFootprint = *layout };
        ID3D12GraphicsCommandList_CopyTextureRegion(gpu.list, &to, 0, 0, 0, &from, NULL);
    }
    /* The depth and the marks begin each list of commands in one state: when they do not, the debug layer now and then mixes them up. */
    make_ready(DEPTH, KINDS[DEPTH].written);
    make_ready(WINDOW, D3D12_RESOURCE_STATE_PRESENT);
}
