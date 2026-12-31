/* gpu_memory.c: what lies in the graphics card's memory: buffers, textures, and room for what each picture brings.
 * In:     what the parts of the stage want to have there
 * Out:    buffers and textures that shaders can read
 * Test:   tests/5_play/test_look.c */
#include "gpu_inside.h"
#include "report.h"
#include <string.h>

enum { MOST_SETS = 128 };                 /* of textures; one for each material, and one more where its colors were cleaned; the three have some 8 materials in every outfit */
enum { PICTURE_ROOM = 16 << 20 };         /* bytes; a character's face and joints take half a million of them. Of who presses an arm into herself all parts that give way come too, up to 4.4 millions if that were all of her */
_Static_assert(GPU_DEPTH_VIEW == MOST_SETS * GPU_TEXTURES, "what is drawn is read from behind the sets");

static ID3D12GraphicsCommandList *copying;    /* its own, as something may be copied while a picture is put together */
static ID3D12CommandAllocator *copying_from;
static ID3D12DescriptorHeap *view_heap;       /* what the shaders may read */
static ID3D12Resource *textures[GPU_MOST_TEXTURES];
static int texture_count, set_count;
static UINT view_step;
static struct {
    ID3D12Resource *memory;               /* what gpu_for_this_picture gives out: the computer's own, which the card reads over the bus */
    unsigned char *place;
    size_t used;
    ID3D12Resource *near_card;            /* as large, in the card's own memory: what is read many times goes over into the same place there */
    bool goes_over;                       /* whether anything does in this picture */
} rooms[GPU_FRAMES];

static int still_given = -1, still_refused;    /* gpu_give_only's; below 0 without end */
static HRESULT refused = S_OK;            /* the first thing that was not to be had, until gpu_had_all tells it */
static bool (*others_let_go)(void);

void gpu_give_only(int things, int refuses) { still_given = things; still_refused = refuses; }
bool gpu_gives(void)
{
    if (still_given > 0) still_given--;
    else if (!still_given) {
        if (still_refused > 0 && !--still_refused) still_given = -1;
        return false;
    }
    return true;
}
bool gpu_gives_turn(char why[REASON_ROOM])
{
    if (!gpu_gives()) gpu_could_not(E_OUTOFMEMORY, "ask CUDA or DLSS");
    return gpu_had_all(why);
}
void gpu_when_full(bool (*let_go)(void)) { others_let_go = let_go; }

void gpu_could_not(HRESULT how, const char *what)
{
    if (FAILED(ID3D12Device_GetDeviceRemovedReason(gpu.device))) gpu_must(how, what);    /* then nothing more can be drawn at all */
    if (SUCCEEDED(refused)) refused = how;
}

bool gpu_had_all(char why[REASON_ROOM])
{
    const HRESULT how = refused;
    refused = S_OK;
    if (SUCCEEDED(how)) return true;
    if (how == E_OUTOFMEMORY) return refuse(why, "The graphics card has not enough memory left for it. Close other programs that use the card, or make the window smaller, and try again.");
    return refuse(why, "Direct3D 12 could not make what it needs (0x%08lX).", (unsigned long)how);
}

ID3D12DescriptorHeap *gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT count, D3D12_DESCRIPTOR_HEAP_FLAGS flags)
{
    D3D12_DESCRIPTOR_HEAP_DESC about = { .Type = type, .NumDescriptors = count, .Flags = flags };
    ID3D12DescriptorHeap *heap;
    gpu_must(ID3D12Device_CreateDescriptorHeap(gpu.device, &about, &IID_ID3D12DescriptorHeap, (void **)&heap), "make a heap");
    return heap;
}

static HRESULT create(const D3D12_RESOURCE_DESC *about, D3D12_HEAP_TYPE type, D3D12_HEAP_FLAGS flags, D3D12_RESOURCE_STATES state, const D3D12_CLEAR_VALUE *empty, ID3D12Resource **made)
{
    const D3D12_HEAP_PROPERTIES heap = { .Type = type };
    return ID3D12Device_CreateCommittedResource(gpu.device, &heap, flags, about, state, empty, &IID_ID3D12Resource, (void **)made);
}

ID3D12Resource *gpu_resource_if_any(const D3D12_RESOURCE_DESC *about, D3D12_HEAP_TYPE type, D3D12_HEAP_FLAGS flags, D3D12_RESOURCE_STATES state)
{
    ID3D12Resource *made = NULL;
    if (FAILED(refused)) return NULL;
    const HRESULT how = gpu_gives() ? create(about, type, flags, state, NULL, &made) : E_OUTOFMEMORY;
    if (FAILED(how)) { gpu_could_not(how, "get memory"); return NULL; }
    return made;
}

D3D12_RESOURCE_DESC gpu_about_buffer(UINT64 size, D3D12_RESOURCE_FLAGS flags)
{
    return (D3D12_RESOURCE_DESC){
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER, .Width = size, .Height = 1, .DepthOrArraySize = 1, .MipLevels = 1,
        .SampleDesc = { 1, 0 }, .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR, .Flags = flags,
    };
}

ID3D12Resource *gpu_make_buffer(size_t size, D3D12_HEAP_TYPE type, D3D12_RESOURCE_STATES state)
{
    const D3D12_RESOURCE_DESC about = gpu_about_buffer(size, D3D12_RESOURCE_FLAG_NONE);
    ID3D12Resource *buffer;
    gpu_must(create(&about, type, D3D12_HEAP_FLAG_NONE, state, NULL, &buffer), "get memory");
    return buffer;
}

ID3D12Resource *gpu_make_picture(DXGI_FORMAT format, UINT wide, UINT high, UINT mips, UINT samples, const D3D12_CLEAR_VALUE *empty, D3D12_RESOURCE_STATES state)
{
    const D3D12_RESOURCE_DESC about = {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D, .Width = wide, .Height = high, .DepthOrArraySize = 1, .MipLevels = (UINT16)mips,
        .Format = format, .SampleDesc = { samples, 0 },
        .Flags = !empty ? 0 : format == GPU_DEPTH_BITS || format == GPU_SHADOW_BITS ? D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL : D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,
    };
    ID3D12Resource *picture = NULL;
    const bool given = gpu_gives();        /* a hidden run may only say that the card is full: then what can be let go is, and the picture is made */
    HRESULT how = given ? create(&about, D3D12_HEAP_TYPE_DEFAULT, D3D12_HEAP_FLAG_NONE, state, empty, &picture) : E_OUTOFMEMORY;
    if (how == E_OUTOFMEMORY && ((others_let_go && others_let_go()) || !given)) how = create(&about, D3D12_HEAP_TYPE_DEFAULT, D3D12_HEAP_FLAG_NONE, state, empty, &picture);
    gpu_must(how, "get memory for a picture");
    return picture;
}

void gpu_memory_start(void)
{
    view_heap = gpu_make_heap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, GPU_VIEWS, D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE);
    view_step = ID3D12Device_GetDescriptorHandleIncrementSize(gpu.device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    for (int i = 0; i < GPU_FRAMES; i++) {
        rooms[i].memory = gpu_make_buffer(PICTURE_ROOM, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ);
        gpu_must(ID3D12Resource_Map(rooms[i].memory, 0, (&(D3D12_RANGE){ 0, 0 }), (void **)&rooms[i].place), "write to memory");
        rooms[i].near_card = gpu_make_buffer(PICTURE_ROOM, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON);
    }
    gpu_must(ID3D12Device_CreateCommandAllocator(gpu.device, D3D12_COMMAND_LIST_TYPE_DIRECT, &IID_ID3D12CommandAllocator, (void **)&copying_from),
             "make room for copying");
    gpu_must(ID3D12Device_CreateCommandList(gpu.device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, copying_from, NULL,
                                            &IID_ID3D12GraphicsCommandList, (void **)&copying), "make a list for copying");
    gpu_must(ID3D12GraphicsCommandList_Close(copying), "close the list for copying");
}

void gpu_memory_stop(void)
{
    for (int i = 0; i < GPU_FRAMES; i++) { ID3D12Resource_Release(rooms[i].memory); ID3D12Resource_Release(rooms[i].near_card); }
    for (int i = 0; i < texture_count; i++) ID3D12Resource_Release(textures[i]);
    ID3D12GraphicsCommandList_Release(copying);
    ID3D12CommandAllocator_Release(copying_from);
    ID3D12DescriptorHeap_Release(view_heap);
}

void gpu_memory_begin(void)
{
    rooms[gpu.current].used = 0;
    rooms[gpu.current].goes_over = false;
    ID3D12GraphicsCommandList_SetDescriptorHeaps(gpu.list, 1, &view_heap);
}
void gpu_views_again(void)
{
    ID3D12GraphicsCommandList_SetDescriptorHeaps(gpu.list, 1, &view_heap);
    gpu_use_views(gpu.list, GPU_ROOT_DRAWN, GPU_DEPTH_VIEW);
}

ID3D12GraphicsCommandList *gpu_copying_begin(void)
{
    gpu_must(ID3D12CommandAllocator_Reset(copying_from), "begin to copy");
    gpu_must(ID3D12GraphicsCommandList_Reset(copying, copying_from, NULL), "begin to copy");
    return copying;
}

/* Waits until it is copied, so that what it was copied from can be released. */
void gpu_copying_end(void)
{
    gpu_must(ID3D12GraphicsCommandList_Close(copying), "copy");
    ID3D12CommandList *lists[] = { (ID3D12CommandList *)copying };
    ID3D12CommandQueue_ExecuteCommandLists(gpu.queue, 1, lists);
    gpu_wait_for(gpu_mark());
}

/* In the card's own memory, as it is read for every picture and the way there from the computer's is slow. Direct3D itself
 * takes a buffer from D3D12_RESOURCE_STATE_COMMON to what it is used for, and back after each list of commands. */
static ID3D12Resource *filled(ID3D12Resource *buffer, ID3D12Resource *copy, const void *data, size_t size)
{
    void *place;
    gpu_must(ID3D12Resource_Map(copy, 0, (&(D3D12_RANGE){ 0, 0 }), &place), "write to memory");
    memcpy(place, data, size);
    ID3D12Resource_Unmap(copy, 0, NULL);
    gpu_copying_begin();
    ID3D12GraphicsCommandList_CopyBufferRegion(copying, buffer, 0, copy, 0, size);
    gpu_copying_end();
    ID3D12Resource_Release(copy);
    return buffer;
}
ID3D12Resource *gpu_buffer(const void *data, size_t size)
{
    ID3D12Resource *copy = gpu_make_buffer(size, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ);
    return filled(gpu_make_buffer(size, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON), copy, data, size);
}

/* What is copied over and where to: both, or neither. */
static bool both_there(ID3D12Resource *one, ID3D12Resource *copy)
{
    if (one && copy) return true;
    if (one) ID3D12Resource_Release(one);
    if (copy) ID3D12Resource_Release(copy);
    return false;
}
ID3D12Resource *gpu_buffer_if_any(const void *data, size_t size)
{
    const D3D12_RESOURCE_DESC about = gpu_about_buffer(size, D3D12_RESOURCE_FLAG_NONE);
    ID3D12Resource *copy = gpu_resource_if_any(&about, D3D12_HEAP_TYPE_UPLOAD, D3D12_HEAP_FLAG_NONE, D3D12_RESOURCE_STATE_GENERIC_READ);
    ID3D12Resource *buffer = gpu_resource_if_any(&about, D3D12_HEAP_TYPE_DEFAULT, D3D12_HEAP_FLAG_NONE, D3D12_RESOURCE_STATE_COMMON);
    return both_there(buffer, copy) ? filled(buffer, copy, data, size) : NULL;
}

/* Memory that a texture is copied over from, all its sizes one after another. */
static UINT64 lay_out(const D3D12_RESOURCE_DESC *about, D3D12_PLACED_SUBRESOURCE_FOOTPRINT layouts[D3D12_REQ_MIP_LEVELS])
{
    UINT64 size;
    ID3D12Device_GetCopyableFootprints(gpu.device, about, 0, about->MipLevels, 0, layouts, NULL, NULL, &size);
    return size;
}

static void fill_texture(ID3D12Resource *texture, ID3D12Resource *copy, const D3D12_PLACED_SUBRESOURCE_FOOTPRINT *layouts, const void *data, UINT wide, UINT high, UINT mips, bool packed)
{
    unsigned char *place;
    gpu_must(ID3D12Resource_Map(copy, 0, (&(D3D12_RANGE){ 0, 0 }), (void **)&place), "write to memory");

    gpu_copying_begin();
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
    gpu_change(copying, texture, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    gpu_copying_end();
    ID3D12Resource_Release(copy);
}

int gpu_texture(const void *data, DXGI_FORMAT format, UINT wide, UINT high, UINT mips, bool packed)
{
    if (texture_count == GPU_MOST_TEXTURES) report_stop("There are more than %d textures.", GPU_MOST_TEXTURES);
    ID3D12Resource *texture = gpu_make_picture(format, wide, high, mips, 1, NULL, D3D12_RESOURCE_STATE_COPY_DEST);
    D3D12_RESOURCE_DESC about;
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT layouts[D3D12_REQ_MIP_LEVELS];
    ID3D12Resource_GetDesc(texture, &about);
    ID3D12Resource *copy = gpu_make_buffer((size_t)lay_out(&about, layouts), D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ);
    fill_texture(texture, copy, layouts, data, wide, high, mips, packed);
    textures[texture_count] = texture;
    return texture_count++;
}

ID3D12Resource *gpu_texture_if_any(const void *data, DXGI_FORMAT format, UINT wide, UINT high, UINT mips)
{
    const D3D12_RESOURCE_DESC about = { .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D, .Width = wide, .Height = high, .DepthOrArraySize = 1, .MipLevels = (UINT16)mips, .Format = format, .SampleDesc = { 1, 0 } };
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT layouts[D3D12_REQ_MIP_LEVELS];
    const D3D12_RESOURCE_DESC aside = gpu_about_buffer(lay_out(&about, layouts), D3D12_RESOURCE_FLAG_NONE);
    ID3D12Resource *copy = gpu_resource_if_any(&aside, D3D12_HEAP_TYPE_UPLOAD, D3D12_HEAP_FLAG_NONE, D3D12_RESOURCE_STATE_GENERIC_READ);
    ID3D12Resource *texture = gpu_resource_if_any(&about, D3D12_HEAP_TYPE_DEFAULT, D3D12_HEAP_FLAG_NONE, D3D12_RESOURCE_STATE_COPY_DEST);
    if (!both_there(texture, copy)) return NULL;
    fill_texture(texture, copy, layouts, data, wide, high, mips, false);
    return texture;
}

D3D12_CPU_DESCRIPTOR_HANDLE gpu_view_place(int view)
{
    D3D12_CPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(view_heap, &place);
    place.ptr += (SIZE_T)view * view_step;
    return place;
}

void gpu_use_views(ID3D12GraphicsCommandList *to, enum gpu_root as, int first)
{
    D3D12_GPU_DESCRIPTOR_HANDLE place;
    ID3D12DescriptorHeap_GetGPUDescriptorHandleForHeapStart(view_heap, &place);
    place.ptr += (UINT64)first * view_step;
    ID3D12GraphicsCommandList_SetGraphicsRootDescriptorTable(to, as, place);
}

bool gpu_texture_is_there(int texture) { return texture < texture_count; }
void gpu_view_texture(int texture, D3D12_CPU_DESCRIPTOR_HANDLE at) { ID3D12Device_CreateShaderResourceView(gpu.device, textures[texture], NULL, at); }

int gpu_texture_set(const int together[GPU_TEXTURES])
{
    if (set_count == MOST_SETS) report_stop("There are more than %d materials.", MOST_SETS);
    for (int i = 0; i < GPU_TEXTURES; i++)
        gpu_view_texture(together[i], gpu_view_place(set_count * GPU_TEXTURES + i));
    return set_count++;
}

void gpu_use_texture_set(ID3D12GraphicsCommandList *to, int set) { gpu_use_views(to, GPU_ROOT_TEXTURES, set * GPU_TEXTURES); }

void *gpu_for_this_picture(size_t size, D3D12_GPU_VIRTUAL_ADDRESS *place)
{
    size_t at = rooms[gpu.current].used;
    if (size > PICTURE_ROOM - at) report_stop("A picture needs more than %d bytes.", PICTURE_ROOM);
    rooms[gpu.current].used = min((at + size + GPU_PLACED_AT - 1) & ~(size_t)(GPU_PLACED_AT - 1), PICTURE_ROOM);
    *place = ID3D12Resource_GetGPUVirtualAddress(rooms[gpu.current].memory) + at;
    return rooms[gpu.current].place + at;
}

/* The card copies it before it draws anything of the picture, so by then all of it has been written. As with gpu_buffer, Direct3D itself takes the card's buffer from D3D12_RESOURCE_STATE_COMMON to being copied into. */
void *gpu_read_often(size_t size, D3D12_GPU_VIRTUAL_ADDRESS *place)
{
    unsigned char *there = gpu_for_this_picture(size, place);
    const UINT64 at = (UINT64)(there - rooms[gpu.current].place);
    ID3D12GraphicsCommandList_CopyBufferRegion(gpu.list, rooms[gpu.current].near_card, at, rooms[gpu.current].memory, at, size);
    rooms[gpu.current].goes_over = true;
    *place = ID3D12Resource_GetGPUVirtualAddress(rooms[gpu.current].near_card) + at;
    return there;
}
void gpu_all_is_placed(void)
{
    if (rooms[gpu.current].goes_over) gpu_change(gpu.list, rooms[gpu.current].near_card, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
}
