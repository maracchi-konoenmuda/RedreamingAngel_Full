/* gpu.c: Direct3D 12: device, swap chain, and the round of frames.
 * In:     a window, compiled shaders, and what the parts of the stage draw
 * Out:    pictures in the window; on request also as a .bmp file
 * Test:   tests/5_play/test_start.c */
#include "gpu.h"
#include "report.h"
#include <dxgi1_4.h>
#include <stdio.h>
#include <stdlib.h>

enum { FRAMES = 2 };    /* one is shown while the next is drawn */
static const DXGI_FORMAT FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM;

static ID3D12Device *device;
static ID3D12CommandQueue *queue;
static IDXGISwapChain3 *chain;
static ID3D12DescriptorHeap *target_heap;
static ID3D12RootSignature *signature;
static ID3D12GraphicsCommandList *list;
static ID3D12Fence *fence;
static ID3D12InfoQueue *messages;    /* only when watched */
static HANDLE fence_reached;
static UINT64 fence_last;
static struct { ID3D12CommandAllocator *allocator; ID3D12Resource *target; UINT64 done; } frames[FRAMES];
static UINT current, target_step;
static int width, height;
static bool screen_paced;             /* a hidden run does not wait for the screen */

static void must(HRESULT result, const char *what)
{
    if (SUCCEEDED(result)) return;
    HRESULT lost = device ? ID3D12Device_GetDeviceRemovedReason(device) : S_OK;
    report_stop("Direct3D 12 could not %s (0x%08lX, device 0x%08lX).", what, (unsigned long)result, (unsigned long)lost);
}

static void wait_for(UINT64 value)
{
    if (ID3D12Fence_GetCompletedValue(fence) >= value) return;
    must(ID3D12Fence_SetEventOnCompletion(fence, value, fence_reached), "wait for the graphics card");
    WaitForSingleObject(fence_reached, INFINITE);
}

static UINT64 mark(void)
{
    must(ID3D12CommandQueue_Signal(queue, fence, ++fence_last), "mark the end of a picture");
    return fence_last;
}

static D3D12_CPU_DESCRIPTOR_HANDLE target_place(UINT frame)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(target_heap, &place);
    place.ptr += (SIZE_T)frame * target_step;
    return place;
}

static void take_targets(void)
{
    for (UINT i = 0; i < FRAMES; i++) {
        must(IDXGISwapChain3_GetBuffer(chain, i, &IID_ID3D12Resource, (void **)&frames[i].target), "get the window's pictures");
        ID3D12Device_CreateRenderTargetView(device, frames[i].target, NULL, target_place(i));
    }
    current = IDXGISwapChain3_GetCurrentBackBufferIndex(chain);
}

static void resize(int new_width, int new_height)
{
    wait_for(mark());
    for (int i = 0; i < FRAMES; i++) ID3D12Resource_Release(frames[i].target);
    width = new_width;
    height = new_height;
    must(IDXGISwapChain3_ResizeBuffers(chain, 0, (UINT)width, (UINT)height, DXGI_FORMAT_UNKNOWN, 0), "change the pictures' size");
    take_targets();
}

static void make_signature(void)
{
    D3D12_ROOT_PARAMETER parameters[] = {
        { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS, .Constants = { .Num32BitValues = GPU_CONSTANTS } },
        { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV },
    };
    D3D12_ROOT_SIGNATURE_DESC about = { .NumParameters = _countof(parameters), .pParameters = parameters };
    ID3DBlob *bytes = NULL;
    must(D3D12SerializeRootSignature(&about, D3D_ROOT_SIGNATURE_VERSION_1, &bytes, NULL), "describe the shaders' inputs");
    must(ID3D12Device_CreateRootSignature(device, 0, ID3D10Blob_GetBufferPointer(bytes), ID3D10Blob_GetBufferSize(bytes),
                                          &IID_ID3D12RootSignature, (void **)&signature), "set up the shaders' inputs");
    ID3D10Blob_Release(bytes);
}

void gpu_start(HWND window, bool watched)
{
    if (watched) {
        ID3D12Debug *debug;
        if (SUCCEEDED(D3D12GetDebugInterface(&IID_ID3D12Debug, (void **)&debug))) {
            ID3D12Debug_EnableDebugLayer(debug);
            ID3D12Debug_Release(debug);
        }
    }
    IDXGIFactory4 *factory;
    must(CreateDXGIFactory2(0, &IID_IDXGIFactory4, (void **)&factory), "start");
    if (FAILED(D3D12CreateDevice(NULL, D3D_FEATURE_LEVEL_11_0, &IID_ID3D12Device, (void **)&device))) {
        IDXGIAdapter *software;    /* Windows' own, slow, for a computer without a fitting graphics card */
        must(IDXGIFactory4_EnumWarpAdapter(factory, &IID_IDXGIAdapter, (void **)&software), "find a graphics card");
        must(D3D12CreateDevice((IUnknown *)software, D3D_FEATURE_LEVEL_11_0, &IID_ID3D12Device, (void **)&device), "use any graphics card");
        IDXGIAdapter_Release(software);
    }
    if (watched) {
        bool on = SUCCEEDED(ID3D12Device_QueryInterface(device, &IID_ID3D12InfoQueue, (void **)&messages));
        report_line("debug layer %s", on ? "on" : "missing: switch on Windows' optional feature Graphics Tools");
    }

    D3D12_COMMAND_QUEUE_DESC queue_about = { .Type = D3D12_COMMAND_LIST_TYPE_DIRECT };
    must(ID3D12Device_CreateCommandQueue(device, &queue_about, &IID_ID3D12CommandQueue, (void **)&queue), "make a queue");
    must(ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence), "make a fence");
    fence_reached = CreateEventW(NULL, FALSE, FALSE, NULL);

    RECT inside;
    GetClientRect(window, &inside);
    width = inside.right;
    height = inside.bottom;
    DXGI_SWAP_CHAIN_DESC1 chain_about = {
        .Width = (UINT)width, .Height = (UINT)height, .Format = FORMAT, .SampleDesc = { 1, 0 },
        .BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT, .BufferCount = FRAMES,
        .Scaling = DXGI_SCALING_NONE, .SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD,
    };
    IDXGISwapChain1 *first;
    must(IDXGIFactory4_CreateSwapChainForHwnd(factory, (IUnknown *)queue, window, &chain_about, NULL, NULL, &first), "draw into the window");
    must(IDXGISwapChain1_QueryInterface(first, &IID_IDXGISwapChain3, (void **)&chain), "draw into the window");
    IDXGISwapChain1_Release(first);
    IDXGIFactory4_MakeWindowAssociation(factory, window, DXGI_MWA_NO_ALT_ENTER);
    IDXGIFactory4_Release(factory);
    screen_paced = !watched;

    D3D12_DESCRIPTOR_HEAP_DESC heap_about = { .Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV, .NumDescriptors = FRAMES };
    must(ID3D12Device_CreateDescriptorHeap(device, &heap_about, &IID_ID3D12DescriptorHeap, (void **)&target_heap), "make a heap");
    target_step = ID3D12Device_GetDescriptorHandleIncrementSize(device, D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    take_targets();

    for (int i = 0; i < FRAMES; i++)
        must(ID3D12Device_CreateCommandAllocator(device, D3D12_COMMAND_LIST_TYPE_DIRECT, &IID_ID3D12CommandAllocator,
                                                 (void **)&frames[i].allocator), "make room for commands");
    must(ID3D12Device_CreateCommandList(device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, frames[0].allocator, NULL,
                                        &IID_ID3D12GraphicsCommandList, (void **)&list), "make a list of commands");
    must(ID3D12GraphicsCommandList_Close(list), "close the list of commands");
    make_signature();
}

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

void gpu_finish(void) { wait_for(mark()); }

void gpu_stop(void)
{
    gpu_finish();
    for (int i = 0; i < FRAMES; i++) {
        ID3D12Resource_Release(frames[i].target);
        ID3D12CommandAllocator_Release(frames[i].allocator);
    }
    ID3D12GraphicsCommandList_Release(list);
    ID3D12RootSignature_Release(signature);
    ID3D12DescriptorHeap_Release(target_heap);
    IDXGISwapChain3_Release(chain);
    ID3D12Fence_Release(fence);
    CloseHandle(fence_reached);
    ID3D12CommandQueue_Release(queue);
    if (messages) {
        tell_messages();
        ID3D12InfoQueue_Release(messages);
    }
    ID3D12Device_Release(device);
}

ID3D12PipelineState *gpu_pipeline(const void *vertex, size_t vertex_size, const void *pixel, size_t pixel_size, bool blended)
{
    D3D12_GRAPHICS_PIPELINE_STATE_DESC about = {
        .pRootSignature = signature,
        .VS = { vertex, vertex_size },
        .PS = { pixel, pixel_size },
        .BlendState.RenderTarget[0] = {
            .BlendEnable = blended,
            .SrcBlend = D3D12_BLEND_SRC_ALPHA, .DestBlend = D3D12_BLEND_INV_SRC_ALPHA, .BlendOp = D3D12_BLEND_OP_ADD,
            .SrcBlendAlpha = D3D12_BLEND_ZERO, .DestBlendAlpha = D3D12_BLEND_ONE, .BlendOpAlpha = D3D12_BLEND_OP_ADD,
            .LogicOp = D3D12_LOGIC_OP_NOOP,
            .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL,
        },
        .SampleMask = UINT_MAX,
        .RasterizerState = { .FillMode = D3D12_FILL_MODE_SOLID, .CullMode = D3D12_CULL_MODE_NONE, .DepthClipEnable = TRUE },
        .PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE,
        .NumRenderTargets = 1,
        .RTVFormats = { FORMAT },
        .SampleDesc = { 1, 0 },
    };
    ID3D12PipelineState *pipeline;
    must(ID3D12Device_CreateGraphicsPipelineState(device, &about, &IID_ID3D12PipelineState, (void **)&pipeline), "set up a shader");
    return pipeline;
}

static ID3D12Resource *make_buffer(size_t size, D3D12_HEAP_TYPE type, D3D12_RESOURCE_STATES state)
{
    D3D12_HEAP_PROPERTIES heap = { .Type = type };
    D3D12_RESOURCE_DESC about = {
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER, .Width = size, .Height = 1, .DepthOrArraySize = 1, .MipLevels = 1,
        .SampleDesc = { 1, 0 }, .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
    };
    ID3D12Resource *buffer;
    must(ID3D12Device_CreateCommittedResource(device, &heap, D3D12_HEAP_FLAG_NONE, &about, state, NULL,
                                              &IID_ID3D12Resource, (void **)&buffer), "get memory");
    return buffer;
}

ID3D12Resource *gpu_buffer(const void *data, size_t size)
{
    ID3D12Resource *buffer = make_buffer(size, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ);
    void *place;
    must(ID3D12Resource_Map(buffer, 0, (&(D3D12_RANGE){ 0, 0 }), &place), "write to memory");
    memcpy(place, data, size);
    ID3D12Resource_Unmap(buffer, 0, NULL);
    return buffer;
}

static void change(ID3D12Resource *resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    D3D12_RESOURCE_BARRIER barrier = {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Transition = { resource, D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, before, after },
    };
    ID3D12GraphicsCommandList_ResourceBarrier(list, 1, &barrier);
}

ID3D12GraphicsCommandList *gpu_begin(int new_width, int new_height, const float background[4])
{
    if (new_width != width || new_height != height) resize(new_width, new_height);
    wait_for(frames[current].done);
    must(ID3D12CommandAllocator_Reset(frames[current].allocator), "begin a picture");
    must(ID3D12GraphicsCommandList_Reset(list, frames[current].allocator, NULL), "begin a picture");
    change(frames[current].target, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);

    D3D12_CPU_DESCRIPTOR_HANDLE target = target_place(current);
    D3D12_VIEWPORT view = { 0, 0, (float)width, (float)height, 0, 1 };
    D3D12_RECT all = { 0, 0, width, height };
    ID3D12GraphicsCommandList_OMSetRenderTargets(list, 1, &target, FALSE, NULL);
    ID3D12GraphicsCommandList_ClearRenderTargetView(list, target, background, 0, NULL);
    ID3D12GraphicsCommandList_RSSetViewports(list, 1, &view);
    ID3D12GraphicsCommandList_RSSetScissorRects(list, 1, &all);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(list, signature);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    return list;
}

static void save(ID3D12Resource *copy, UINT row, const wchar_t *path)
{
    const unsigned char *pixels;
    must(ID3D12Resource_Map(copy, 0, NULL, (void **)&pixels), "read the picture back");
    DWORD line = ((DWORD)width * 3 + 3) & ~3u;    /* a .bmp's rows end on 4 bytes */
    BITMAPINFOHEADER info = { .biSize = sizeof info, .biWidth = width, .biHeight = height, .biPlanes = 1, .biBitCount = 24 };
    BITMAPFILEHEADER start = { .bfType = 0x4D42, .bfOffBits = sizeof start + sizeof info };
    start.bfSize = start.bfOffBits + line * (DWORD)height;

    unsigned char *bytes = calloc(line, 1);
    FILE *file = _wfopen(path, L"wb");
    if (!file || !bytes) report_stop("Cannot write the picture %ls.", path);
    bool written = fwrite(&start, sizeof start, 1, file) == 1 && fwrite(&info, sizeof info, 1, file) == 1;
    for (int y = height - 1; y >= 0; y--) {       /* the bottom row comes first */
        const unsigned char *from = pixels + (size_t)y * row;
        for (int x = 0; x < width; x++)
            for (int color = 0; color < 3; color++) bytes[x * 3 + color] = from[x * 4 + 2 - color];
        written = written && fwrite(bytes, line, 1, file) == 1;
    }
    if (fclose(file) || !written) report_stop("Cannot write the picture %ls.", path);
    free(bytes);
    ID3D12Resource_Unmap(copy, 0, (&(D3D12_RANGE){ 0, 0 }));
}

void gpu_end(const wchar_t *picture)
{
    ID3D12Resource *target = frames[current].target, *copy = NULL;
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT layout = { 0 };
    D3D12_RESOURCE_STATES state = D3D12_RESOURCE_STATE_RENDER_TARGET;
    if (picture) {
        layout.Footprint = (D3D12_SUBRESOURCE_FOOTPRINT){
            FORMAT, (UINT)width, (UINT)height, 1,
            ((UINT)width * 4 + D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1) & ~(D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1u) };
        copy = make_buffer((size_t)layout.Footprint.RowPitch * height, D3D12_HEAP_TYPE_READBACK, D3D12_RESOURCE_STATE_COPY_DEST);
        change(target, state, D3D12_RESOURCE_STATE_COPY_SOURCE);
        state = D3D12_RESOURCE_STATE_COPY_SOURCE;
        D3D12_TEXTURE_COPY_LOCATION from = { .pResource = target, .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX };
        D3D12_TEXTURE_COPY_LOCATION to = { .pResource = copy, .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, .PlacedFootprint = layout };
        ID3D12GraphicsCommandList_CopyTextureRegion(list, &to, 0, 0, 0, &from, NULL);
    }
    change(target, state, D3D12_RESOURCE_STATE_PRESENT);
    must(ID3D12GraphicsCommandList_Close(list), "finish a picture");
    ID3D12CommandList *lists[] = { (ID3D12CommandList *)list };
    ID3D12CommandQueue_ExecuteCommandLists(queue, 1, lists);
    must(IDXGISwapChain3_Present(chain, screen_paced, 0), "show a picture");
    frames[current].done = mark();
    if (copy) {
        wait_for(frames[current].done);
        save(copy, layout.Footprint.RowPitch, picture);
        ID3D12Resource_Release(copy);
    }
    current = IDXGISwapChain3_GetCurrentBackBufferIndex(chain);
}
