/* gpu.c: Direct3D 12: device, swap chain, and the round of frames.
 * In:     a window, compiled shaders, and what the parts of the stage draw
 * Out:    pictures in the window; on request also as a .bmp file
 * Test:   tests/5_play/test_start.c */
#include "gpu.h"
#include "report.h"
#include "times.h"
#include <dxgi1_4.h>
#include <stdio.h>
#include <stdlib.h>

enum { FRAMES = 2 };    /* one is shown while the next is drawn */
static const DXGI_FORMAT FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM, DEPTH_FORMAT = DXGI_FORMAT_D32_FLOAT_S8X24_UINT;
static const DXGI_FORMAT DEPTH_BITS = DXGI_FORMAT_R32G8X24_TYPELESS, DEPTH_AS_READ = DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS;
static const DXGI_FORMAT ASIDE_FORMAT = DXGI_FORMAT_R8_UNORM;
enum { ASIDE_SIDE = 1024 };               /* pixels; half a millimetre each, before a face */
enum { SMOOTHEST = 8 };                   /* samples of a texture seen from the side; more is hardly seen */
enum { MOST_TEXTURES = 256 };             /* the three have some 10 each in every outfit */
enum { MOST_SETS = 128 };                 /* of textures; one for each material, and the three have some 8 each */
enum { DEPTH_VIEW = MOST_SETS * GPU_TEXTURES, ASIDE_VIEW, VIEWS };    /* what the shaders may read: the sets, and after them what was drawn */
enum { PICTURE_ROOM = 4 << 20 };          /* bytes; a character's face and joints take a tenth of it */

static ID3D12Device *device;
static ID3D12CommandQueue *queue;
static IDXGISwapChain3 *chain;
static ID3D12DescriptorHeap *target_heap;
static ID3D12RootSignature *signature;
static ID3D12GraphicsCommandList *list, *copying;    /* copying: its own, as something may be copied while a picture is put together */
static ID3D12CommandAllocator *copying_from;
static ID3D12Fence *fence;
static ID3D12InfoQueue *messages;    /* only when watched */
static HANDLE fence_reached;
static UINT64 fence_last;
static ID3D12DescriptorHeap *depth_heap, *view_heap;
static ID3D12Resource *depth, *aside, *textures[MOST_TEXTURES];
static int texture_count, set_count;
static UINT view_step, depth_step;
static enum gpu_onto drawn_onto;
static bool depth_is_read;
static struct {
    ID3D12CommandAllocator *allocator;
    ID3D12Resource *target, *room;         /* room: what gpu_for_this_picture gives out */
    unsigned char *room_place;
    size_t room_used;
    UINT64 done;
} frames[FRAMES];
static ID3D12QueryHeap *moments;       /* when the card began and ended each picture */
static ID3D12Resource *moments_read;
static UINT64 moments_a_second;
static UINT current, target_step;
static int width, height;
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

static void must(HRESULT result, const char *what)
{
    if (SUCCEEDED(result)) return;
    if (messages) tell_messages();
    HRESULT lost = device ? ID3D12Device_GetDeviceRemovedReason(device) : S_OK;
    report_stop("Direct3D 12 could not %s (0x%08lX, device 0x%08lX).", what, (unsigned long)result, (unsigned long)lost);
}

static void wait_for(UINT64 value)
{
    if (ID3D12Fence_GetCompletedValue(fence) >= value) return;
    must(ID3D12Fence_SetEventOnCompletion(fence, value, fence_reached), "wait for the graphics card");
    double since = times_now();
    WaitForSingleObject(fence_reached, INFINITE);
    times_waited(since);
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

static ID3D12Resource *make_picture(DXGI_FORMAT format, UINT wide, UINT high, UINT mips, D3D12_RESOURCE_STATES state)
{
    D3D12_HEAP_PROPERTIES heap = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC about = {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D, .Width = wide, .Height = high, .DepthOrArraySize = 1, .MipLevels = (UINT16)mips,
        .Format = format, .SampleDesc = { 1, 0 }, .Flags = format == DEPTH_BITS ? D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL : 0,
    };
    if (format == ASIDE_FORMAT) about.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
    D3D12_CLEAR_VALUE cleared = { .Format = format == DEPTH_BITS ? DEPTH_FORMAT : format };    /* the colors: 0 */
    if (format == DEPTH_BITS) cleared.DepthStencil = (D3D12_DEPTH_STENCIL_VALUE){ 1, 0 };
    ID3D12Resource *picture;
    must(ID3D12Device_CreateCommittedResource(device, &heap, D3D12_HEAP_FLAG_NONE, &about, state, about.Flags ? &cleared : NULL,
                                              &IID_ID3D12Resource, (void **)&picture), "get memory for a picture");
    return picture;
}

static D3D12_CPU_DESCRIPTOR_HANDLE depth_place(bool only_read)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(depth_heap, &place);
    if (only_read) place.ptr += depth_step;
    return place;
}

static D3D12_CPU_DESCRIPTOR_HANDLE view_place(int view)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(view_heap, &place);
    place.ptr += (SIZE_T)view * view_step;
    return place;
}

static void make_depth(void)    /* how far away what is drawn is at each pixel, and its mark */
{
    depth = make_picture(DEPTH_BITS, (UINT)width, (UINT)height, 1, D3D12_RESOURCE_STATE_DEPTH_WRITE);
    D3D12_DEPTH_STENCIL_VIEW_DESC drawn = { .Format = DEPTH_FORMAT, .ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D };
    ID3D12Device_CreateDepthStencilView(device, depth, &drawn, depth_place(false));
    drawn.Flags = D3D12_DSV_FLAG_READ_ONLY_DEPTH;
    ID3D12Device_CreateDepthStencilView(device, depth, &drawn, depth_place(true));
    D3D12_SHADER_RESOURCE_VIEW_DESC read = {
        .Format = DEPTH_AS_READ, .ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
        .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING, .Texture2D = { .MipLevels = 1 },
    };
    ID3D12Device_CreateShaderResourceView(device, depth, &read, view_place(DEPTH_VIEW));
}

static void make_aside(void)
{
    aside = make_picture(ASIDE_FORMAT, ASIDE_SIDE, ASIDE_SIDE, 1, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    ID3D12Device_CreateRenderTargetView(device, aside, NULL, target_place(FRAMES));
    ID3D12Device_CreateShaderResourceView(device, aside, NULL, view_place(ASIDE_VIEW));
}

static void resize(int new_width, int new_height)
{
    wait_for(mark());
    for (int i = 0; i < FRAMES; i++) ID3D12Resource_Release(frames[i].target);
    ID3D12Resource_Release(depth);
    width = new_width;
    height = new_height;
    must(IDXGISwapChain3_ResizeBuffers(chain, 0, (UINT)width, (UINT)height, DXGI_FORMAT_UNKNOWN, 0), "change the pictures' size");
    take_targets();
    make_depth();
}

static void make_signature(void)
{
    D3D12_DESCRIPTOR_RANGE first = { .RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV, .NumDescriptors = GPU_TEXTURES, .BaseShaderRegister = 2 };
    D3D12_DESCRIPTOR_RANGE last = { .RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV, .NumDescriptors = VIEWS - DEPTH_VIEW, .BaseShaderRegister = 2 + GPU_TEXTURES };
    /* Each says its register, also 0: the compiler leaves a union that is not named as it finds it. */
    D3D12_ROOT_PARAMETER parameters[] = {
        [GPU_ROOT_CONSTANTS] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS, .Constants = { .Num32BitValues = GPU_CONSTANTS } },
        [GPU_ROOT_BUFFER] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV, .Descriptor = { .ShaderRegister = 0 } },
        [GPU_ROOT_SECOND_BUFFER] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV, .Descriptor = { .ShaderRegister = 1 } },
        [GPU_ROOT_TEXTURES] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE, .DescriptorTable = { 1, &first } },
        [GPU_ROOT_DRAWN] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE, .DescriptorTable = { 1, &last } },
        [GPU_ROOT_MORE_CONSTANTS] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV, .Descriptor = { .ShaderRegister = 1 } },
        [GPU_ROOT_LAST_CONSTANTS] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV, .Descriptor = { .ShaderRegister = 2 } },
    };
    /* Sharp also where a surface is seen from the side. */
    D3D12_STATIC_SAMPLER_DESC samplers[2] = { {
        .Filter = D3D12_FILTER_ANISOTROPIC, .MaxAnisotropy = SMOOTHEST, .MaxLOD = D3D12_FLOAT32_MAX, .ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER,
        .AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP, .AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP, .AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
    } };
    samplers[1] = samplers[0];
    samplers[1].ShaderRegister = 1;
    samplers[1].AddressU = samplers[1].AddressV = samplers[1].AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    D3D12_ROOT_SIGNATURE_DESC about = { .NumParameters = _countof(parameters), .pParameters = parameters,
                                        .NumStaticSamplers = _countof(samplers), .pStaticSamplers = samplers };
    ID3DBlob *bytes = NULL;
    must(D3D12SerializeRootSignature(&about, D3D_ROOT_SIGNATURE_VERSION_1, &bytes, NULL), "describe the shaders' inputs");
    must(ID3D12Device_CreateRootSignature(device, 0, ID3D10Blob_GetBufferPointer(bytes), ID3D10Blob_GetBufferSize(bytes),
                                          &IID_ID3D12RootSignature, (void **)&signature), "set up the shaders' inputs");
    ID3D10Blob_Release(bytes);
}

static ID3D12DescriptorHeap *make_heap(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT count, D3D12_DESCRIPTOR_HEAP_FLAGS flags)
{
    D3D12_DESCRIPTOR_HEAP_DESC about = { .Type = type, .NumDescriptors = count, .Flags = flags };
    ID3D12DescriptorHeap *heap;
    must(ID3D12Device_CreateDescriptorHeap(device, &about, &IID_ID3D12DescriptorHeap, (void **)&heap), "make a heap");
    return heap;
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

static void make_moments(void)
{
    D3D12_QUERY_HEAP_DESC about = { .Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP, .Count = 2 * FRAMES };
    must(ID3D12Device_CreateQueryHeap(device, &about, &IID_ID3D12QueryHeap, (void **)&moments), "time its pictures");
    must(ID3D12CommandQueue_GetTimestampFrequency(queue, &moments_a_second), "time its pictures");
    moments_read = make_buffer(2 * FRAMES * sizeof(UINT64), D3D12_HEAP_TYPE_READBACK, D3D12_RESOURCE_STATE_COPY_DEST);
}

static void read_moments(void)    /* of the last picture in this frame, which is done */
{
    const UINT64 *read;
    must(ID3D12Resource_Map(moments_read, 0, NULL, (void **)&read), "read the times back");
    times_card((double)(read[2 * current + 1] - read[2 * current]) / (double)moments_a_second);
    ID3D12Resource_Unmap(moments_read, 0, (&(D3D12_RANGE){ 0, 0 }));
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

    target_heap = make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, FRAMES + 1, D3D12_DESCRIPTOR_HEAP_FLAG_NONE);
    depth_heap = make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 2, D3D12_DESCRIPTOR_HEAP_FLAG_NONE);
    view_heap = make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, VIEWS, D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE);
    view_step = ID3D12Device_GetDescriptorHandleIncrementSize(device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    depth_step = ID3D12Device_GetDescriptorHandleIncrementSize(device, D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
    target_step = ID3D12Device_GetDescriptorHandleIncrementSize(device, D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    take_targets();
    make_depth();
    make_aside();

    for (int i = 0; i < FRAMES; i++) {
        frames[i].room = make_buffer(PICTURE_ROOM, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ);
        must(ID3D12Resource_Map(frames[i].room, 0, (&(D3D12_RANGE){ 0, 0 }), (void **)&frames[i].room_place), "write to memory");
        must(ID3D12Device_CreateCommandAllocator(device, D3D12_COMMAND_LIST_TYPE_DIRECT, &IID_ID3D12CommandAllocator,
                                                 (void **)&frames[i].allocator), "make room for commands");
    }
    must(ID3D12Device_CreateCommandList(device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, frames[0].allocator, NULL,
                                        &IID_ID3D12GraphicsCommandList, (void **)&list), "make a list of commands");
    must(ID3D12GraphicsCommandList_Close(list), "close the list of commands");
    must(ID3D12Device_CreateCommandAllocator(device, D3D12_COMMAND_LIST_TYPE_DIRECT, &IID_ID3D12CommandAllocator, (void **)&copying_from),
         "make room for copying");
    must(ID3D12Device_CreateCommandList(device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, copying_from, NULL,
                                        &IID_ID3D12GraphicsCommandList, (void **)&copying), "make a list for copying");
    must(ID3D12GraphicsCommandList_Close(copying), "close the list for copying");
    make_signature();
    make_moments();
}

void gpu_finish(void) { wait_for(mark()); }

void gpu_stop(void)
{
    gpu_finish();
    for (int i = 0; i < FRAMES; i++) {
        ID3D12Resource_Release(frames[i].target);
        ID3D12Resource_Release(frames[i].room);
        ID3D12CommandAllocator_Release(frames[i].allocator);
    }
    ID3D12GraphicsCommandList_Release(list);
    ID3D12GraphicsCommandList_Release(copying);
    ID3D12CommandAllocator_Release(copying_from);
    ID3D12RootSignature_Release(signature);
    ID3D12QueryHeap_Release(moments);
    ID3D12Resource_Release(moments_read);
    for (int i = 0; i < texture_count; i++) ID3D12Resource_Release(textures[i]);
    ID3D12Resource_Release(depth);
    ID3D12Resource_Release(aside);
    ID3D12DescriptorHeap_Release(target_heap);
    ID3D12DescriptorHeap_Release(depth_heap);
    ID3D12DescriptorHeap_Release(view_heap);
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

ID3D12PipelineState *gpu_pipeline(const void *vertex, size_t vertex_size, const void *pixel, size_t pixel_size, unsigned ways)
{
    D3D12_DEPTH_STENCILOP_DESC marks = {
        .StencilFailOp = D3D12_STENCIL_OP_KEEP, .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilPassOp = ways & GPU_MARKS ? D3D12_STENCIL_OP_REPLACE : D3D12_STENCIL_OP_KEEP,
        .StencilFunc = ways & GPU_WHERE_MARKED ? D3D12_COMPARISON_FUNC_EQUAL :
                       ways & GPU_WHERE_NOT_MARKED ? D3D12_COMPARISON_FUNC_NOT_EQUAL : D3D12_COMPARISON_FUNC_ALWAYS,
    };
    D3D12_GRAPHICS_PIPELINE_STATE_DESC about = {
        .pRootSignature = signature,
        .VS = { vertex, vertex_size },
        .PS = { pixel, pixel_size },
        .BlendState.RenderTarget[0] = {
            .BlendEnable = (ways & GPU_BLENDED) != 0,
            .SrcBlend = D3D12_BLEND_SRC_ALPHA, .DestBlend = D3D12_BLEND_INV_SRC_ALPHA, .BlendOp = D3D12_BLEND_OP_ADD,
            .SrcBlendAlpha = D3D12_BLEND_ZERO, .DestBlendAlpha = D3D12_BLEND_ONE, .BlendOpAlpha = D3D12_BLEND_OP_ADD,
            .LogicOp = D3D12_LOGIC_OP_NOOP,
            .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL,
        },
        .SampleMask = UINT_MAX,
        .RasterizerState = { .FillMode = D3D12_FILL_MODE_SOLID, .DepthClipEnable = TRUE,
                             .CullMode = ways & GPU_ONE_SIDE ? D3D12_CULL_MODE_BACK : ways & GPU_OTHER_SIDE ? D3D12_CULL_MODE_FRONT : D3D12_CULL_MODE_NONE },
        .DepthStencilState = {
            .DepthEnable = (ways & (GPU_HIDDEN | GPU_HIDES)) != 0,
            .DepthWriteMask = ways & GPU_HIDES ? D3D12_DEPTH_WRITE_MASK_ALL : D3D12_DEPTH_WRITE_MASK_ZERO,
            .StencilEnable = (ways & (GPU_MARKS | GPU_WHERE_MARKED | GPU_WHERE_NOT_MARKED)) != 0,
            .StencilReadMask = 0xFF, .StencilWriteMask = ways & GPU_MARKS ? 0xFF : 0,
            .FrontFace = marks, .BackFace = marks,
            .DepthFunc = ways & GPU_OTHER_SIDE ? D3D12_COMPARISON_FUNC_LESS : ways & GPU_HIDDEN ? D3D12_COMPARISON_FUNC_LESS_EQUAL : D3D12_COMPARISON_FUNC_ALWAYS,
        },
        .DSVFormat = ways & GPU_ASIDE ? DXGI_FORMAT_UNKNOWN : DEPTH_FORMAT,
        .PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE,
        .NumRenderTargets = pixel ? 1 : 0,
        .RTVFormats = { !pixel ? DXGI_FORMAT_UNKNOWN : ways & GPU_ASIDE ? ASIDE_FORMAT : FORMAT },
        .SampleDesc = { 1, 0 },
    };
    ID3D12PipelineState *pipeline;
    must(ID3D12Device_CreateGraphicsPipelineState(device, &about, &IID_ID3D12PipelineState, (void **)&pipeline), "set up a shader");
    return pipeline;
}

static void begin_to_copy(void)
{
    must(ID3D12CommandAllocator_Reset(copying_from), "begin to copy");
    must(ID3D12GraphicsCommandList_Reset(copying, copying_from, NULL), "begin to copy");
}

/* Waits until it is copied, so that what it was copied from can be released. */
static void copy_now(void)
{
    must(ID3D12GraphicsCommandList_Close(copying), "copy");
    ID3D12CommandList *lists[] = { (ID3D12CommandList *)copying };
    ID3D12CommandQueue_ExecuteCommandLists(queue, 1, lists);
    wait_for(mark());
}

/* In the card's own memory, as it is read for every picture and the way there from the computer's is slow. Direct3D itself
 * takes a buffer from D3D12_RESOURCE_STATE_COMMON to what it is used for, and back after each list of commands. */
ID3D12Resource *gpu_buffer(const void *data, size_t size)
{
    ID3D12Resource *copy = make_buffer(size, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ);
    ID3D12Resource *buffer = make_buffer(size, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON);
    void *place;
    must(ID3D12Resource_Map(copy, 0, (&(D3D12_RANGE){ 0, 0 }), &place), "write to memory");
    memcpy(place, data, size);
    ID3D12Resource_Unmap(copy, 0, NULL);
    begin_to_copy();
    ID3D12GraphicsCommandList_CopyBufferRegion(copying, buffer, 0, copy, 0, size);
    copy_now();
    ID3D12Resource_Release(copy);
    return buffer;
}

static void change_piece(ID3D12GraphicsCommandList *in, ID3D12Resource *resource, UINT piece, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    D3D12_RESOURCE_BARRIER barrier = {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Transition = { resource, piece, before, after },
    };
    ID3D12GraphicsCommandList_ResourceBarrier(in, 1, &barrier);
}

static void change(ID3D12GraphicsCommandList *in, ID3D12Resource *resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    change_piece(in, resource, D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, before, after);
}

int gpu_texture(const void *data, DXGI_FORMAT format, UINT wide, UINT high, UINT mips, bool packed)
{
    if (texture_count == MOST_TEXTURES) report_stop("There are more than %d textures.", MOST_TEXTURES);
    ID3D12Resource *texture = make_picture(format, wide, high, mips, D3D12_RESOURCE_STATE_COPY_DEST);
    D3D12_RESOURCE_DESC about;
    ID3D12Resource_GetDesc(texture, &about);
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT layouts[D3D12_REQ_MIP_LEVELS];
    UINT64 size;
    ID3D12Device_GetCopyableFootprints(device, &about, 0, mips, 0, layouts, NULL, NULL, &size);
    ID3D12Resource *copy = make_buffer((size_t)size, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ);
    unsigned char *place;
    must(ID3D12Resource_Map(copy, 0, (&(D3D12_RANGE){ 0, 0 }), (void **)&place), "write to memory");

    begin_to_copy();
    const unsigned char *from = data;
    for (UINT mip = 0; mip < mips; mip++) {
        UINT across = max(wide >> mip, 1), rows = max(high >> mip, 1);
        size_t row = packed ? (size_t)(across + 3) / 4 * 16 : (size_t)across * 4;
        if (packed) rows = (rows + 3) / 4;
        for (UINT y = 0; y < rows; y++, from += row) memcpy(place + layouts[mip].Offset + (size_t)y * layouts[mip].Footprint.RowPitch, from, row);
        D3D12_TEXTURE_COPY_LOCATION source = { .pResource = copy, .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, .PlacedFootprint = layouts[mip] };
        D3D12_TEXTURE_COPY_LOCATION target = { .pResource = texture, .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX, .SubresourceIndex = mip };
        ID3D12GraphicsCommandList_CopyTextureRegion(copying, &target, 0, 0, 0, &source, NULL);
    }
    ID3D12Resource_Unmap(copy, 0, NULL);
    change(copying, texture, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    copy_now();
    ID3D12Resource_Release(copy);

    textures[texture_count] = texture;
    return texture_count++;
}

int gpu_texture_set(const int together[GPU_TEXTURES])
{
    if (set_count == MOST_SETS) report_stop("There are more than %d materials.", MOST_SETS);
    for (int i = 0; i < GPU_TEXTURES; i++)
        ID3D12Device_CreateShaderResourceView(device, textures[together[i]], NULL, view_place(set_count * GPU_TEXTURES + i));
    return set_count++;
}

static void use_views(ID3D12GraphicsCommandList *to, enum gpu_root as, int first)
{
    D3D12_GPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetGPUDescriptorHandleForHeapStart(view_heap, &place);
    place.ptr += (UINT64)first * view_step;
    ID3D12GraphicsCommandList_SetGraphicsRootDescriptorTable(to, as, place);
}

void gpu_use_texture_set(ID3D12GraphicsCommandList *to, int set) { use_views(to, GPU_ROOT_TEXTURES, set * GPU_TEXTURES); }

static void cover(int wide, int high)
{
    D3D12_VIEWPORT view = { 0, 0, (float)wide, (float)high, 0, 1 };
    D3D12_RECT all = { 0, 0, wide, high };
    ID3D12GraphicsCommandList_RSSetViewports(list, 1, &view);
    ID3D12GraphicsCommandList_RSSetScissorRects(list, 1, &all);
}

static void draw_aside(void)
{
    static const float NOTHING[4] = { 0 };
    D3D12_CPU_DESCRIPTOR_HANDLE target = target_place(FRAMES);
    change(list, aside, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    ID3D12GraphicsCommandList_ClearRenderTargetView(list, target, NOTHING, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(list, 1, &target, FALSE, NULL);
    cover(ASIDE_SIDE, ASIDE_SIDE);
}

void gpu_draw_onto(enum gpu_onto onto)
{
    const D3D12_RESOURCE_STATES read = D3D12_RESOURCE_STATE_DEPTH_READ | D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    if (drawn_onto == GPU_ONTO_ASIDE) {
        change(list, aside, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        cover(width, height);
    }
    drawn_onto = onto;
    if (onto == GPU_ONTO_ASIDE) {
        draw_aside();
        return;
    }
    bool reads = onto == GPU_ONTO_COLORS;
    /* The marks, which are the second piece, stay as they are: faces leave them while the depth is read. */
    if (reads != depth_is_read)
        change_piece(list, depth, 0, reads ? D3D12_RESOURCE_STATE_DEPTH_WRITE : read, reads ? read : D3D12_RESOURCE_STATE_DEPTH_WRITE);
    depth_is_read = reads;
    D3D12_CPU_DESCRIPTOR_HANDLE target = target_place(current), farthest = depth_place(reads);
    ID3D12GraphicsCommandList_OMSetRenderTargets(list, onto != GPU_ONTO_DEPTH, &target, FALSE, &farthest);
    if (reads) use_views(list, GPU_ROOT_DRAWN, DEPTH_VIEW);
}

void *gpu_for_this_picture(size_t size, D3D12_GPU_VIRTUAL_ADDRESS *place)
{
    size_t at = frames[current].room_used;
    if (size > PICTURE_ROOM - at) report_stop("A picture needs more than %d bytes.", PICTURE_ROOM);
    frames[current].room_used = min((at + size + GPU_PLACED_AT - 1) & ~(size_t)(GPU_PLACED_AT - 1), PICTURE_ROOM);
    *place = ID3D12Resource_GetGPUVirtualAddress(frames[current].room) + at;
    return frames[current].room_place + at;
}

ID3D12GraphicsCommandList *gpu_begin(int new_width, int new_height, const float background[4])
{
    if (new_width != width || new_height != height) resize(new_width, new_height);
    wait_for(frames[current].done);
    if (frames[current].done) read_moments();
    frames[current].room_used = 0;
    must(ID3D12CommandAllocator_Reset(frames[current].allocator), "begin a picture");
    must(ID3D12GraphicsCommandList_Reset(list, frames[current].allocator, NULL), "begin a picture");
    ID3D12GraphicsCommandList_EndQuery(list, moments, D3D12_QUERY_TYPE_TIMESTAMP, 2 * current);
    change(list, frames[current].target, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);

    D3D12_CPU_DESCRIPTOR_HANDLE target = target_place(current);
    D3D12_CPU_DESCRIPTOR_HANDLE farthest = depth_place(false);
    gpu_draw_onto(GPU_ONTO_BOTH);
    ID3D12GraphicsCommandList_ClearDepthStencilView(list, farthest, D3D12_CLEAR_FLAG_DEPTH | D3D12_CLEAR_FLAG_STENCIL, 1, 0, 0, NULL);
    ID3D12GraphicsCommandList_ClearRenderTargetView(list, target, background, 0, NULL);
    cover(width, height);
    ID3D12GraphicsCommandList_SetDescriptorHeaps(list, 1, &view_heap);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(list, signature);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    return list;
}

static const wchar_t *save_at;    /* the file that gpu_end was asked for */

static void save(const unsigned char *pixels, int wide, int high, UINT row)
{
    const wchar_t *path = save_at;
    DWORD line = ((DWORD)wide * 3 + 3) & ~3u;    /* a .bmp's rows end on 4 bytes */
    BITMAPINFOHEADER info = { .biSize = sizeof info, .biWidth = wide, .biHeight = high, .biPlanes = 1, .biBitCount = 24 };
    BITMAPFILEHEADER start = { .bfType = 0x4D42, .bfOffBits = sizeof start + sizeof info };
    start.bfSize = start.bfOffBits + line * (DWORD)high;

    unsigned char *bytes = calloc(line, 1);
    FILE *file = _wfopen(path, L"wb");
    if (!file || !bytes) report_stop("Cannot write the picture %ls.", path);
    bool written = fwrite(&start, sizeof start, 1, file) == 1 && fwrite(&info, sizeof info, 1, file) == 1;
    for (int y = high - 1; y >= 0; y--) {       /* the bottom row comes first */
        const unsigned char *from = pixels + (size_t)y * row;
        for (int x = 0; x < wide; x++)
            for (int color = 0; color < 3; color++) bytes[x * 3 + color] = from[x * 4 + 2 - color];
        written = written && fwrite(bytes, line, 1, file) == 1;
    }
    if (fclose(file) || !written) report_stop("Cannot write the picture %ls.", path);
    free(bytes);
}

/* take: gets the pixels; NULL if nobody wants them. */
static void end(bool shown, void (*take)(const unsigned char *pixels, int width, int height, UINT row_bytes))
{
    ID3D12Resource *target = frames[current].target, *copy = NULL;
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT layout = { 0 };
    D3D12_RESOURCE_STATES state = D3D12_RESOURCE_STATE_RENDER_TARGET;
    if (take) {
        layout.Footprint = (D3D12_SUBRESOURCE_FOOTPRINT){
            FORMAT, (UINT)width, (UINT)height, 1,
            ((UINT)width * 4 + D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1) & ~(D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1u) };
        copy = make_buffer((size_t)layout.Footprint.RowPitch * height, D3D12_HEAP_TYPE_READBACK, D3D12_RESOURCE_STATE_COPY_DEST);
        change(list, target, state, D3D12_RESOURCE_STATE_COPY_SOURCE);
        state = D3D12_RESOURCE_STATE_COPY_SOURCE;
        D3D12_TEXTURE_COPY_LOCATION from = { .pResource = target, .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX };
        D3D12_TEXTURE_COPY_LOCATION to = { .pResource = copy, .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, .PlacedFootprint = layout };
        ID3D12GraphicsCommandList_CopyTextureRegion(list, &to, 0, 0, 0, &from, NULL);
    }
    change(list, target, state, D3D12_RESOURCE_STATE_PRESENT);
    ID3D12GraphicsCommandList_EndQuery(list, moments, D3D12_QUERY_TYPE_TIMESTAMP, 2 * current + 1);
    ID3D12GraphicsCommandList_ResolveQueryData(list, moments, D3D12_QUERY_TYPE_TIMESTAMP, 2 * current, 2, moments_read, 2 * current * sizeof(UINT64));
    must(ID3D12GraphicsCommandList_Close(list), "finish a picture");
    ID3D12CommandList *lists[] = { (ID3D12CommandList *)list };
    ID3D12CommandQueue_ExecuteCommandLists(queue, 1, lists);
    if (shown) {
        double since = times_now();
        must(IDXGISwapChain3_Present(chain, screen_paced, 0), "show a picture");
        times_waited(since);
    }
    frames[current].done = mark();
    if (copy) {
        wait_for(frames[current].done);
        const unsigned char *pixels;
        must(ID3D12Resource_Map(copy, 0, NULL, (void **)&pixels), "read the picture back");
        take(pixels, width, height, layout.Footprint.RowPitch);
        ID3D12Resource_Unmap(copy, 0, (&(D3D12_RANGE){ 0, 0 }));
        ID3D12Resource_Release(copy);
    }
    current = IDXGISwapChain3_GetCurrentBackBufferIndex(chain);
}

void gpu_end_unseen(void (*take)(const unsigned char *pixels, int width, int height, UINT row_bytes)) { end(false, take); }

void gpu_end(const wchar_t *picture)
{
    save_at = picture;
    end(true, picture ? save : NULL);
}
