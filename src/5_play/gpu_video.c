/* gpu_video.c: the one picture in the card's memory that changes again and again: a frame of the rehearsal video.
 * In:     a frame, as brightness and color
 * Out:    two textures that shaders can read
 * Test:   tests/5_play/test_video.c */
#include "gpu_inside.h"
#include <string.h>

enum { BRIGHTNESS, COLOR, PARTS };
static const DXGI_FORMAT FORMATS[PARTS] = { DXGI_FORMAT_R8_UNORM, DXGI_FORMAT_R8G8_UNORM };

static ID3D12Resource *parts[PARTS];
static struct { ID3D12Resource *memory; uint8_t *place; } rooms[GPU_FRAMES];    /* its own beside gpu_for_this_picture, as a frame takes 3 MB; one for each picture under way */
static D3D12_PLACED_SUBRESOURCE_FOOTPRINT layouts[PARTS];

void gpu_video_make(int width, int height)
{
    UINT64 begins = 0;
    for (int i = 0; i < PARTS; i++) {
        parts[i] = gpu_make_picture(FORMATS[i], (UINT)(width >> i), (UINT)(height >> i), 1, 1, NULL, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        ID3D12Device_CreateShaderResourceView(gpu.device, parts[i], NULL, gpu_view_place(GPU_VIDEO_VIEW + i));
        D3D12_RESOURCE_DESC about;
        UINT64 size;
        ID3D12Resource_GetDesc(parts[i], &about);
        ID3D12Device_GetCopyableFootprints(gpu.device, &about, 0, 1, begins, &layouts[i], NULL, NULL, &size);
        begins = (layouts[i].Offset + size + D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT - 1) & ~(UINT64)(D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT - 1);
    }
    for (int i = 0; i < GPU_FRAMES; i++) {
        rooms[i].memory = gpu_make_buffer((size_t)begins, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ, D3D12_RESOURCE_FLAG_NONE);
        gpu_must(ID3D12Resource_Map(rooms[i].memory, 0, (&(D3D12_RANGE){ 0, 0 }), (void **)&rooms[i].place), "write to memory");
    }
}

void gpu_video_change(const uint8_t *frame, size_t row)
{
    for (int i = 0; i < PARTS; i++) {
        const D3D12_SUBRESOURCE_FOOTPRINT *f = &layouts[i].Footprint;
        uint8_t *to = rooms[gpu.current].place + layouts[i].Offset;
        for (UINT y = 0; y < f->Height; y++, frame += row) memcpy(to + (size_t)y * f->RowPitch, frame, (size_t)f->Width << i);
        D3D12_TEXTURE_COPY_LOCATION source = { .pResource = rooms[gpu.current].memory, .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, .PlacedFootprint = layouts[i] };
        D3D12_TEXTURE_COPY_LOCATION target = { .pResource = parts[i], .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX };
        gpu_change(gpu.list, parts[i], D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_COPY_DEST);
        ID3D12GraphicsCommandList_CopyTextureRegion(gpu.list, &target, 0, 0, 0, &source, NULL);
        gpu_change(gpu.list, parts[i], D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    }
}

void gpu_video_stop(void)
{
    if (!parts[0]) return;
    for (int i = 0; i < PARTS; i++) ID3D12Resource_Release(parts[i]);
    for (int i = 0; i < GPU_FRAMES; i++) ID3D12Resource_Release(rooms[i].memory);
}
