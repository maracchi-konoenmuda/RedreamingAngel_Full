/* gpu_rays.c: Direct3D 12 for drawing by rays: shapes that a ray can meet, programs that send rays, and pictures and buffers that these write.
 * In:     compiled programs, triangles, and where each shape stands
 * Out:    what a program finds under the numbers and places given here; or in plain words why this card cannot do it
 * Test:   tests/5_play/test_hall.c */
#include "gpu_rays.h"
#include "gpu_inside.h"
#include <string.h>

static ID3D12Device5 *device;              /* the same as gpu.device, as it takes what rays need. NULL: this card cannot */
static ID3D12GraphicsCommandList4 *list;   /* the same as gpu.list */
static ID3D12DescriptorHeap *views;
static UINT view_step;
static ID3D12Fence *turns;                 /* shared with CUDA */
static UINT64 last_turn;
static ID3D12RootSignature *roots;
static struct { ID3D12Resource *all, *aside; UINT64 room, aside_room; } around[GPU_FRAMES];    /* what stands in each picture; aside: what the card needs while it sorts that */

static bool has(D3D12_FEATURE feature, void *asked, UINT size) { return SUCCEEDED(ID3D12Device5_CheckFeatureSupport(device, feature, asked, size)); }

/* Windows' own way without a graphics card, gpu_start's last resort, may know rays too, but would take minutes for a picture. */
static bool is_real_card(void)
{
    IDXGIFactory4 *factory;
    IDXGIAdapter1 *card;
    DXGI_ADAPTER_DESC1 about = { 0 };
    LUID which;
    ID3D12Device5_GetAdapterLuid(device, &which);
    if (FAILED(CreateDXGIFactory2(0, &IID_IDXGIFactory4, (void **)&factory))) return false;
    bool real = SUCCEEDED(IDXGIFactory4_EnumAdapterByLuid(factory, which, &IID_IDXGIAdapter1, (void **)&card));
    if (real) {
        real = SUCCEEDED(IDXGIAdapter1_GetDesc1(card, &about)) && !(about.Flags & DXGI_ADAPTER_FLAG_SOFTWARE);
        IDXGIAdapter1_Release(card);
    }
    IDXGIFactory4_Release(factory);
    return real;
}

static bool is_able(void)
{
    D3D12_FEATURE_DATA_D3D12_OPTIONS ways = { 0 };
    D3D12_FEATURE_DATA_D3D12_OPTIONS5 rays = { 0 };
    D3D12_FEATURE_DATA_SHADER_MODEL model = { D3D_SHADER_MODEL_6_6 };
    return has(D3D12_FEATURE_D3D12_OPTIONS5, &rays, sizeof rays) && rays.RaytracingTier >= D3D12_RAYTRACING_TIER_1_1
        && has(D3D12_FEATURE_SHADER_MODEL, &model, sizeof model) && model.HighestShaderModel >= D3D_SHADER_MODEL_6_6
        && has(D3D12_FEATURE_D3D12_OPTIONS, &ways, sizeof ways) && ways.ResourceBindingTier >= D3D12_RESOURCE_BINDING_TIER_3 && ways.TypedUAVLoadAdditionalFormats;
}

bool gpu_rays_start(char why[REASON_ROOM])
{
    if (device) return true;
    if (GetEnvironmentVariableW(L"WITHOUT_CARD", NULL, 0)) return refuse(why, "The graphics card is left out, as the variable WITHOUT_CARD is set.");
    if (FAILED(ID3D12Device_QueryInterface(gpu.device, &IID_ID3D12Device5, (void **)&device))) device = NULL;
    if (device && !(is_real_card() && is_able())) { ID3D12Device5_Release(device); device = NULL; }
    if (!device) return refuse(why, "This graphics card, or its driver, cannot trace rays. It takes an NVIDIA RTX card.");
    gpu_must(ID3D12GraphicsCommandList_QueryInterface(gpu.list, &IID_ID3D12GraphicsCommandList4, (void **)&list), "trace rays in its list");
    views = gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, RAYS_VIEWS, D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE);
    view_step = ID3D12Device5_GetDescriptorHandleIncrementSize(device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    return true;
}

void gpu_rays_stop(void)
{
    if (!device) return;
    for (int i = 0; i < GPU_FRAMES; i++) {
        if (around[i].all) ID3D12Resource_Release(around[i].all);
        if (around[i].aside) ID3D12Resource_Release(around[i].aside);
    }
    if (roots) ID3D12RootSignature_Release(roots);
    if (turns) ID3D12Fence_Release(turns);
    turns = NULL;
    ID3D12DescriptorHeap_Release(views);
    ID3D12GraphicsCommandList4_Release(list);
    ID3D12Device5_Release(device);
    device = NULL;
}

ID3D12PipelineState *gpu_rays_program(const void *code, size_t size)
{
    if (!roots) gpu_must(ID3D12Device5_CreateRootSignature(device, 0, code, size, &IID_ID3D12RootSignature, (void **)&roots), "bind what rays need");
    D3D12_COMPUTE_PIPELINE_STATE_DESC about = { .pRootSignature = roots, .CS = { code, size } };
    ID3D12PipelineState *program;
    gpu_must(ID3D12Device5_CreateComputePipelineState(device, &about, &IID_ID3D12PipelineState, (void **)&program), "take a program for rays");
    return program;
}

/* ---- Pictures and buffers ---- */

static ID3D12Resource *make(const D3D12_RESOURCE_DESC *about, D3D12_HEAP_FLAGS flags, D3D12_RESOURCE_STATES state)
{
    D3D12_HEAP_PROPERTIES heap = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    ID3D12Resource *made;
    gpu_must(ID3D12Device5_CreateCommittedResource(device, &heap, flags, about, state, NULL, &IID_ID3D12Resource, (void **)&made), "get memory for rays");
    return made;
}
static ID3D12Resource *make_buffer_so(UINT64 size, D3D12_HEAP_FLAGS flags, D3D12_RESOURCE_STATES state)
{
    const D3D12_RESOURCE_DESC about = {
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER, .Width = size, .Height = 1, .DepthOrArraySize = 1, .MipLevels = 1, .SampleDesc = { 1, 0 },
        .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR, .Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
    };
    return make(&about, flags, state);
}
static ID3D12Resource *make_buffer(UINT64 size, D3D12_RESOURCE_STATES state) { return make_buffer_so(size, D3D12_HEAP_FLAG_NONE, state); }
static HANDLE handle_of(void *thing)
{
    HANDLE handle;
    gpu_must(ID3D12Device5_CreateSharedHandle(device, thing, NULL, GENERIC_ALL, NULL, &handle), "share something with CUDA");
    return handle;
}
ID3D12Resource *gpu_rays_shared_buffer(size_t size, HANDLE *handle)
{
    ID3D12Resource *buffer = make_buffer_so(size, D3D12_HEAP_FLAG_SHARED, D3D12_RESOURCE_STATE_COMMON);
    *handle = handle_of(buffer);
    return buffer;
}
/* Direct3D itself takes it from D3D12_RESOURCE_STATE_COMMON to being written, and back after each list of commands. */
ID3D12Resource *gpu_rays_buffer(size_t size) { return make_buffer(size, D3D12_RESOURCE_STATE_COMMON); }

static D3D12_CPU_DESCRIPTOR_HANDLE view_place(int number)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(views, &place);
    place.ptr += (SIZE_T)number * view_step;
    return place;
}

ID3D12Resource *gpu_rays_picture(int number, DXGI_FORMAT format, UINT width, UINT height)
{
    const D3D12_RESOURCE_DESC about = {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D, .Width = width, .Height = height, .DepthOrArraySize = 1, .MipLevels = 1, .Format = format,
        .SampleDesc = { 1, 0 }, .Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
    };
    ID3D12Resource *picture = make(&about, D3D12_HEAP_FLAG_NONE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ID3D12Device5_CreateUnorderedAccessView(device, picture, NULL, NULL, view_place(number));
    return picture;
}

void gpu_rays_texture(int number, int texture) { gpu_view_texture(texture, view_place(number)); }

/* ---- What rays meet ---- */

static void build(ID3D12GraphicsCommandList4 *in, const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS *of, ID3D12Resource *into, ID3D12Resource *aside)
{
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC asked = {
        .Inputs = *of, .DestAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(into), .ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(aside) };
    if (of->Flags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PERFORM_UPDATE) asked.SourceAccelerationStructureData = asked.DestAccelerationStructureData;
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(in, &asked, 0, NULL);
}

/* What was sorted so far can be used by what comes after. */
static void sorted(ID3D12GraphicsCommandList4 *in)
{
    D3D12_RESOURCE_BARRIER done = { .Type = D3D12_RESOURCE_BARRIER_TYPE_UAV };
    ID3D12GraphicsCommandList4_ResourceBarrier(in, 1, &done);
}

/* What Direct3D is asked for, which leads to triangles; and the memory that it takes. */
static D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS shape_of(const struct gpu_mesh *m, D3D12_RAYTRACING_GEOMETRY_DESC *triangles, D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO *takes)
{
    *triangles = (D3D12_RAYTRACING_GEOMETRY_DESC){
        .Type = D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES,
        .Flags = m->lets_through ? D3D12_RAYTRACING_GEOMETRY_FLAG_NO_DUPLICATE_ANYHIT_INVOCATION : D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE,
        .Triangles = { .IndexFormat = DXGI_FORMAT_R32_UINT, .VertexFormat = DXGI_FORMAT_R32G32B32_FLOAT, .IndexCount = m->corner_count, .VertexCount = m->vertex_count,
                       .IndexBuffer = ID3D12Resource_GetGPUVirtualAddress(m->corners) + (UINT64)m->first_corner * 4,
                       .VertexBuffer = { ID3D12Resource_GetGPUVirtualAddress(m->vertices) + (UINT64)m->first_vertex * m->vertex_size, m->vertex_size } } };
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS of = {
        .Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL,
        .Flags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE | (m->moves ? D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE : 0),
        .NumDescs = 1, .DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY, .pGeometryDescs = triangles };
    ID3D12Device5_GetRaytracingAccelerationStructurePrebuildInfo(device, &of, takes);
    return of;
}

ID3D12Resource *gpu_rays_shape(const struct gpu_mesh *m)
{
    D3D12_RAYTRACING_GEOMETRY_DESC triangles;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO takes;
    const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS of = shape_of(m, &triangles, &takes);
    ID3D12Resource *shape = make_buffer(takes.ResultDataMaxSizeInBytes, D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE), *aside = gpu_rays_buffer((size_t)takes.ScratchDataSizeInBytes);
    ID3D12GraphicsCommandList *copying = gpu_copying_begin();
    ID3D12GraphicsCommandList4 *in;
    gpu_must(ID3D12GraphicsCommandList_QueryInterface(copying, &IID_ID3D12GraphicsCommandList4, (void **)&in), "sort what rays meet");
    build(in, &of, shape, aside);
    sorted(in);
    ID3D12GraphicsCommandList4_Release(in);
    gpu_copying_end();
    ID3D12Resource_Release(aside);
    return shape;
}

/* The picture that was drawn here before is done, so what it used can go. */
static void have_room(ID3D12Resource **buffer, UINT64 *room, UINT64 needed, D3D12_RESOURCE_STATES state)
{
    if (*room >= needed) return;
    if (*buffer) ID3D12Resource_Release(*buffer);
    *buffer = make_buffer(needed, state);
    *room = needed;
}

void gpu_rays_shape_room(struct gpu_shape *s, const struct gpu_mesh *m)
{
    D3D12_RAYTRACING_GEOMETRY_DESC triangles;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO takes;
    shape_of(m, &triangles, &takes);
    have_room(&s->shape, &s->room, takes.ResultDataMaxSizeInBytes, D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE);
    have_room(&s->aside, &s->aside_room, takes.ScratchDataSizeInBytes, D3D12_RESOURCE_STATE_COMMON);
}

void gpu_rays_shape_anew(struct gpu_shape *s, const struct gpu_mesh *m, bool only_moved)
{
    D3D12_RAYTRACING_GEOMETRY_DESC triangles;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO takes;
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS of = shape_of(m, &triangles, &takes);
    if (only_moved) of.Flags |= D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PERFORM_UPDATE;
    build(list, &of, s->shape, s->aside);
}

void gpu_rays_shape_free(struct gpu_shape *s)
{
    if (s->shape) ID3D12Resource_Release(s->shape);
    if (s->aside) ID3D12Resource_Release(s->aside);
    *s = (struct gpu_shape){ 0 };
}

D3D12_GPU_VIRTUAL_ADDRESS gpu_rays_around(const struct gpu_standing *standing, UINT count, UINT most)
{
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS of = {
        .Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL, .Flags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE,
        .NumDescs = most, .DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY };
    D3D12_RAYTRACING_INSTANCE_DESC *to = gpu_for_this_picture(count * sizeof *to, &of.InstanceDescs);
    for (UINT i = 0; i < count; i++) {
        D3D12_RAYTRACING_INSTANCE_DESC one = { .InstanceID = standing[i].id, .InstanceMask = standing[i].seen_as,
            .Flags = standing[i].one_side ? 0 : D3D12_RAYTRACING_INSTANCE_FLAG_TRIANGLE_CULL_DISABLE, .AccelerationStructure = ID3D12Resource_GetGPUVirtualAddress(standing[i].shape) };
        memcpy(one.Transform, standing[i].at.row, sizeof one.Transform);
        to[i] = one;
    }
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO takes;
    ID3D12Device5_GetRaytracingAccelerationStructurePrebuildInfo(device, &of, &takes);
    of.NumDescs = count;
    have_room(&around[gpu.current].all, &around[gpu.current].room, takes.ResultDataMaxSizeInBytes, D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE);
    have_room(&around[gpu.current].aside, &around[gpu.current].aside_room, takes.ScratchDataSizeInBytes, D3D12_RESOURCE_STATE_COMMON);
    sorted(list);                          /* the shapes that stand here, all at once: the card sorts them side by side */
    build(list, &of, around[gpu.current].all, around[gpu.current].aside);
    sorted(list);
    return ID3D12Resource_GetGPUVirtualAddress(around[gpu.current].all);
}

/* ---- Programs ---- */

void gpu_rays_begin(void)
{
    ID3D12GraphicsCommandList4_SetDescriptorHeaps(list, 1, &views);
    ID3D12GraphicsCommandList4_SetComputeRootSignature(list, roots);
}

void gpu_rays_run_beside(ID3D12PipelineState *program, UINT across, UINT down)
{
    ID3D12GraphicsCommandList4_SetPipelineState(list, program);
    ID3D12GraphicsCommandList4_Dispatch(list, across, down, 1);
}

void gpu_rays_run(ID3D12PipelineState *program, UINT across, UINT down)
{
    D3D12_RESOURCE_BARRIER written = { .Type = D3D12_RESOURCE_BARRIER_TYPE_UAV };
    gpu_rays_run_beside(program, across, down);
    ID3D12GraphicsCommandList4_ResourceBarrier(list, 1, &written);
}

void gpu_rays_written(ID3D12Resource *buffer) { gpu_change(gpu.list, buffer, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE); }

void gpu_rays_end(void) { gpu_views_again(); }

/* ---- Turns with CUDA ---- */

LUID gpu_rays_card(void)
{
    LUID which;
    ID3D12Device5_GetAdapterLuid(device, &which);
    return which;
}

HANDLE gpu_rays_fence(void)
{
    if (!turns) {
        gpu_must(ID3D12Device5_CreateFence(device, 0, D3D12_FENCE_FLAG_SHARED, &IID_ID3D12Fence, (void **)&turns), "make a fence for CUDA");
        last_turn = 0;
    }
    return handle_of(turns);
}

/* CUDA's guide asks that a wait is given only once the signal that it waits for was: so Direct3D's signal comes first, then CUDA's wait and signal, and then Direct3D's wait. */
struct gpu_turn gpu_rays_give_turn(void)
{
    const struct gpu_turn turn = { last_turn + 1, last_turn + 2 };
    last_turn = turn.then;
    gpu_hand_over();
    gpu_must(ID3D12CommandQueue_Signal(gpu.queue, turns, turn.after), "give CUDA its turn");
    return turn;
}

void gpu_rays_take_turn(struct gpu_turn turn)
{
    gpu_must(ID3D12CommandQueue_Wait(gpu.queue, turns, turn.then), "wait for CUDA on the card");
    gpu_rays_begin();
}
