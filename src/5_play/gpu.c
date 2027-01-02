/* gpu.c: Direct3D 12: the device, the window's swap chain, and the round of frames.
 * In:     a window, compiled shaders, and what the parts of the stage draw
 * Out:    pictures in the window; on request also as a .bmp file
 * Test:   tests/5_play/test_start.c */
#include "gpu_inside.h"
#include "report.h"
#include "times.h"
#include <stdlib.h>

struct gpu gpu;
static ID3D12Fence *fence;
static ID3D12InfoQueue *messages;    /* only when watched */
static HANDLE fence_reached;
static UINT64 fence_last;
static struct { ID3D12CommandAllocator *allocator; UINT64 done; } frames[GPU_FRAMES];
static ID3D12QueryHeap *moments;       /* when the card began each picture, came to the end of each part that was named, and ended it */
enum { MOMENTS = TIMES_MOST_PARTS + 2 };
static struct parts { const char *names[TIMES_MOST_PARTS]; int count; } parts[GPU_FRAMES];
#define FIRST_MOMENT (MOMENTS * gpu.current)
static ID3D12Resource *moments_read;
static UINT64 moments_a_second;
static bool screen_paced;             /* a hidden run does not wait for the screen */

static void tell_messages(void)
{
    UINT64 count = ID3D12InfoQueue_GetNumStoredMessages(messages);
    for (UINT64 i = 0; i < count; i++) {
        SIZE_T size = 0;
        ID3D12InfoQueue_GetMessage(messages, i, NULL, &size);
        D3D12_MESSAGE *message = malloc(size);
        if (message && SUCCEEDED(ID3D12InfoQueue_GetMessage(messages, i, message, &size)))
            report_line("direct3d says: %s", message->pDescription);
        free(message);
    }
    report_line("direct3d messages %llu", count);
}

void gpu_must(HRESULT result, const char *what)
{
    if (SUCCEEDED(result)) return;
    if (messages) tell_messages();
    HRESULT lost = gpu.device ? ID3D12Device_GetDeviceRemovedReason(gpu.device) : S_OK;
    report_stop("Direct3D 12 could not %s (0x%08lX, device 0x%08lX).", what, (unsigned long)result, (unsigned long)lost);
}

void gpu_wait_for(UINT64 value)
{
    if (ID3D12Fence_GetCompletedValue(fence) >= value) return;
    gpu_must(ID3D12Fence_SetEventOnCompletion(fence, value, fence_reached), "wait for the graphics card");
    double since = times_now();
    WaitForSingleObject(fence_reached, INFINITE);
    times_waited(since);
}

UINT64 gpu_mark(void)
{
    gpu_must(ID3D12CommandQueue_Signal(gpu.queue, fence, ++fence_last), "mark the end of a picture");
    return fence_last;
}

static void make_moments(void)
{
    D3D12_QUERY_HEAP_DESC about = { .Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP, .Count = MOMENTS * GPU_FRAMES };
    gpu_must(ID3D12Device_CreateQueryHeap(gpu.device, &about, &IID_ID3D12QueryHeap, (void **)&moments), "time its pictures");
    gpu_must(ID3D12CommandQueue_GetTimestampFrequency(gpu.queue, &moments_a_second), "time its pictures");
    moments_read = gpu_make_buffer(MOMENTS * GPU_FRAMES * sizeof(UINT64), D3D12_HEAP_TYPE_READBACK, D3D12_RESOURCE_STATE_COPY_DEST);
}

static void read_moments(void)    /* of the last picture in this frame, which is done */
{
    const UINT64 *read;
    gpu_must(ID3D12Resource_Map(moments_read, 0, NULL, (void **)&read), "read the times back");
    const UINT64 *of = read + FIRST_MOMENT;
    const struct parts *p = &parts[gpu.current];
    times_card((double)(of[p->count + 1] - of[0]) / (double)moments_a_second);
    for (int i = 0; i < p->count; i++) times_part(p->names[i], (double)(of[i + 1] - of[i]) / (double)moments_a_second);
    ID3D12Resource_Unmap(moments_read, 0, (&(D3D12_RANGE){ 0, 0 }));
}

void gpu_start(HWND window, bool watched, const float background[4])
{
    if (watched) {
        ID3D12Debug *debug;
        if (SUCCEEDED(D3D12GetDebugInterface(&IID_ID3D12Debug, (void **)&debug))) {
            ID3D12Debug_EnableDebugLayer(debug);
            ID3D12Debug_Release(debug);
        }
    }
    IDXGIFactory4 *factory;
    gpu_must(CreateDXGIFactory2(0, &IID_IDXGIFactory4, (void **)&factory), "start");
    if (FAILED(D3D12CreateDevice(NULL, D3D_FEATURE_LEVEL_11_0, &IID_ID3D12Device, (void **)&gpu.device))) {
        IDXGIAdapter *software;    /* Windows' own, slow, for a computer without a fitting graphics card */
        gpu_must(IDXGIFactory4_EnumWarpAdapter(factory, &IID_IDXGIAdapter, (void **)&software), "find a graphics card");
        gpu_must(D3D12CreateDevice((IUnknown *)software, D3D_FEATURE_LEVEL_11_0, &IID_ID3D12Device, (void **)&gpu.device), "use any graphics card");
        IDXGIAdapter_Release(software);
    }
    if (watched) {
        bool on = SUCCEEDED(ID3D12Device_QueryInterface(gpu.device, &IID_ID3D12InfoQueue, (void **)&messages));
        report_line("debug layer %s", on ? "on" : "missing: switch on Windows' optional feature Graphics Tools");
    }

    D3D12_COMMAND_QUEUE_DESC queue_about = { .Type = D3D12_COMMAND_LIST_TYPE_DIRECT };
    gpu_must(ID3D12Device_CreateCommandQueue(gpu.device, &queue_about, &IID_ID3D12CommandQueue, (void **)&gpu.queue), "make a queue");
    gpu_must(ID3D12Device_CreateFence(gpu.device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence), "make a fence");
    fence_reached = CreateEventW(NULL, FALSE, FALSE, NULL);

    RECT inside;
    GetClientRect(window, &inside);
    gpu.window = gpu.stage = (struct gpu_size){ inside.right, inside.bottom };
    DXGI_SWAP_CHAIN_DESC1 chain_about = {
        .Width = (UINT)gpu.window.width, .Height = (UINT)gpu.window.height, .Format = GPU_FORMAT, .SampleDesc = { 1, 0 },
        .BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT, .BufferCount = GPU_FRAMES,
        .Scaling = DXGI_SCALING_NONE, .SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD,
    };
    IDXGISwapChain1 *first;
    gpu_must(IDXGIFactory4_CreateSwapChainForHwnd(factory, (IUnknown *)gpu.queue, window, &chain_about, NULL, NULL, &first), "draw into the window");
    gpu_must(IDXGISwapChain1_QueryInterface(first, &IID_IDXGISwapChain3, (void **)&gpu.chain), "draw into the window");
    IDXGISwapChain1_Release(first);
    IDXGIFactory4_MakeWindowAssociation(factory, window, DXGI_MWA_NO_ALT_ENTER);
    IDXGIFactory4_Release(factory);
    screen_paced = !watched;

    for (int i = 0; i < GPU_FRAMES; i++) {
        gpu_must(ID3D12Device_CreateCommandAllocator(gpu.device, D3D12_COMMAND_LIST_TYPE_DIRECT, &IID_ID3D12CommandAllocator,
                                                     (void **)&frames[i].allocator), "make room for commands");
    }
    gpu_must(ID3D12Device_CreateCommandList(gpu.device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, frames[0].allocator, NULL,
                                            &IID_ID3D12GraphicsCommandList, (void **)&gpu.list), "make a list of commands");
    gpu_must(ID3D12GraphicsCommandList_Close(gpu.list), "close the list of commands");
    gpu_memory_start();
    gpu_pipeline_start();
    gpu_pictures_start(background);
    make_moments();
}

uint64_t gpu_holds(void)
{
    DXGI_QUERY_VIDEO_MEMORY_INFO now = { 0 };
    IDXGIFactory4 *factory;
    IDXGIAdapter3 *card;
    LUID which;
    ID3D12Device_GetAdapterLuid(gpu.device, &which);
    if (FAILED(CreateDXGIFactory2(0, &IID_IDXGIFactory4, (void **)&factory))) return 0;
    if (SUCCEEDED(IDXGIFactory4_EnumAdapterByLuid(factory, which, &IID_IDXGIAdapter3, (void **)&card))) {
        if (FAILED(IDXGIAdapter3_QueryVideoMemoryInfo(card, 0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &now))) now.CurrentUsage = 0;
        IDXGIAdapter3_Release(card);
    }
    IDXGIFactory4_Release(factory);
    return now.CurrentUsage;
}

void gpu_finish(void) { gpu_wait_for(gpu_mark()); }

void gpu_stop(void)
{
    gpu_finish();
    gpu_video_stop();
    gpu_pictures_stop();
    gpu_pipeline_stop();
    gpu_memory_stop();
    for (int i = 0; i < GPU_FRAMES; i++) ID3D12CommandAllocator_Release(frames[i].allocator);
    ID3D12GraphicsCommandList_Release(gpu.list);
    ID3D12QueryHeap_Release(moments);
    ID3D12Resource_Release(moments_read);
    IDXGISwapChain3_Release(gpu.chain);
    ID3D12Fence_Release(fence);
    CloseHandle(fence_reached);
    ID3D12CommandQueue_Release(gpu.queue);
    if (messages) {
        tell_messages();
        ID3D12InfoQueue_Release(messages);
    }
    ID3D12Device_Release(gpu.device);
}

bool gpu_same_size(struct gpu_size a, struct gpu_size b) { return a.width == b.width && a.height == b.height; }

static void execute(void)
{
    gpu_must(ID3D12GraphicsCommandList_Close(gpu.list), "finish a picture");
    ID3D12CommandList *lists[] = { (ID3D12CommandList *)gpu.list };
    ID3D12CommandQueue_ExecuteCommandLists(gpu.queue, 1, lists);
}

static void begin_list(void)    /* in the memory of this frame, behind what it holds already */
{
    gpu_must(ID3D12GraphicsCommandList_Reset(gpu.list, frames[gpu.current].allocator, NULL), "begin a picture");
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(gpu.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    gpu_pipeline_begin();
}

void gpu_hand_over(void)
{
    execute();
    begin_list();
    gpu_views_again();
}

/* ---- How long the parts of a picture take on the card ---- */

void gpu_part_ends(const char *what)
{
    struct parts *p = &parts[gpu.current];
    if (p->count == TIMES_MOST_PARTS) return;
    p->names[p->count++] = what;
    ID3D12GraphicsCommandList_EndQuery(gpu.list, moments, D3D12_QUERY_TYPE_TIMESTAMP, FIRST_MOMENT + p->count);
}

void gpu_fit(struct gpu_size window, struct gpu_size stage)
{
    if (!gpu_same_size(window, gpu.window) || !gpu_same_size(stage, gpu.stage)) gpu_pictures_resize(window, stage);
}

ID3D12GraphicsCommandList *gpu_begin(struct gpu_size window, struct gpu_size stage)
{
    gpu_fit(window, stage);
    gpu_wait_for(frames[gpu.current].done);
    if (frames[gpu.current].done) read_moments();
    gpu_must(ID3D12CommandAllocator_Reset(frames[gpu.current].allocator), "begin a picture");
    begin_list();
    parts[gpu.current].count = 0;
    ID3D12GraphicsCommandList_EndQuery(gpu.list, moments, D3D12_QUERY_TYPE_TIMESTAMP, FIRST_MOMENT);
    gpu_memory_begin();
    gpu_pictures_begin();
    return gpu.list;
}

static const wchar_t *save_at;    /* the file that gpu_end was asked for */

static void save(const unsigned char *pixels, int wide, int high, UINT row) { gpu_write_file(save_at, pixels, wide, high, row); }

/* take: gets the pixels; NULL if nobody wants them. */
static void end(bool shown, void (*take)(const unsigned char *pixels, int width, int height, UINT row_bytes))
{
    ID3D12Resource *copy = NULL;
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT layout = { 0 };
    if (take) {
        layout.Footprint = (D3D12_SUBRESOURCE_FOOTPRINT){
            GPU_FORMAT, (UINT)gpu.window.width, (UINT)gpu.window.height, 1,
            ((UINT)gpu.window.width * 4 + D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1) & ~(D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1u) };
        copy = gpu_make_buffer((size_t)layout.Footprint.RowPitch * gpu.window.height, D3D12_HEAP_TYPE_READBACK, D3D12_RESOURCE_STATE_COPY_DEST);
    }
    gpu_pictures_end(copy, &layout);
    const UINT count = (UINT)parts[gpu.current].count;
    ID3D12GraphicsCommandList_EndQuery(gpu.list, moments, D3D12_QUERY_TYPE_TIMESTAMP, FIRST_MOMENT + count + 1);
    ID3D12GraphicsCommandList_ResolveQueryData(gpu.list, moments, D3D12_QUERY_TYPE_TIMESTAMP, FIRST_MOMENT, count + 2, moments_read, FIRST_MOMENT * sizeof(UINT64));
    execute();
    if (shown) {
        double since = times_now();
        gpu_must(IDXGISwapChain3_Present(gpu.chain, screen_paced, 0), "show a picture");
        times_waited(since);
    }
    frames[gpu.current].done = gpu_mark();
    if (copy) {
        gpu_wait_for(frames[gpu.current].done);
        const unsigned char *pixels;
        gpu_must(ID3D12Resource_Map(copy, 0, NULL, (void **)&pixels), "read the picture back");
        take(pixels, gpu.window.width, gpu.window.height, layout.Footprint.RowPitch);
        ID3D12Resource_Unmap(copy, 0, (&(D3D12_RANGE){ 0, 0 }));
        ID3D12Resource_Release(copy);
    }
    gpu.current = IDXGISwapChain3_GetCurrentBackBufferIndex(gpu.chain);
}

void gpu_end_unseen(void (*take)(const unsigned char *pixels, int width, int height, UINT row_bytes)) { end(false, take); }

void gpu_end(const wchar_t *picture)
{
    save_at = picture;
    end(true, picture ? save : NULL);
}
