/* figure.c: puts characters on the graphics card, and draws each as her pose has her.
 * In:     characters, the pose of each and the camera
 * Out:    the characters, drawn into the picture
 * Test:   tests/5_play/test_dance.c */
#include "figure.h"
#include "report.h"
#include "figure_vs.h"
#include "figure_ps.h"
#include "figure_eyes_ps.h"
#include <stdlib.h>
#include <string.h>

enum { NOT_TAKEN = -1 };                      /* a texture that is not on the graphics card yet */

/* What figure.hlsl takes for each patch, as b1. */
struct paint { float color[4], piece[4]; UINT has_back; };
_Static_assert(sizeof(struct paint) == 4 * GPU_MORE_CONSTANTS, "as many as the shaders get");

struct figure {
    const struct character *her;
    ID3D12Resource *vertices, *indices;       /* of all parts, one after the other */
    UINT indices_size;
    struct { size_t first_vertex, first_index; bool has_shapes; } *parts;
    int *textures;                            /* of each of her textures, where the shaders find it */
};

static int white;
static ID3D12PipelineState *solid[2], *laid_over[2], *eyes[2];    /* [1]: seen from both sides */

static bool is_seen(const struct character *her, const struct part *part, const struct file_patch *patch)
{
    return part->head->shown == PART_SHOWN && patch->material < her->material_count && patch->count;
}

static void take_parts(struct figure *f)
{
    const struct character *her = f->her;
    size_t vertex_count = 0, index_count = 0;
    for (uint32_t i = 0; i < her->part_count; i++) {
        f->parts[i].first_vertex = vertex_count;
        f->parts[i].first_index = index_count;
        vertex_count += her->parts[i].head->vertices;
        index_count += her->parts[i].head->indices;
    }
    for (uint32_t i = 0; i < her->shape_count; i++) f->parts[her->shapes[i].head->part].has_shapes = true;

    struct file_vertex *all = malloc((vertex_count + 1) * sizeof *all);
    uint32_t *corners = malloc((index_count + 1) * sizeof *corners);
    if (!all || !corners) report_stop("There is no memory for a character.");
    for (uint32_t i = 0; i < her->part_count; i++) {
        const struct part *part = &her->parts[i];
        memcpy(all + f->parts[i].first_vertex, part->vertices, part->head->vertices * sizeof *all);
        memcpy(corners + f->parts[i].first_index, part->indices, part->head->indices * sizeof *corners);
    }
    f->vertices = gpu_buffer(all, (vertex_count + 1) * sizeof *all);
    f->indices_size = (UINT)(index_count * sizeof *corners);
    f->indices = gpu_buffer(corners, f->indices_size + sizeof *corners);
    free(all);
    free(corners);
}

static int take_texture(struct figure *f, int32_t number)
{
    if (number < 0) return white;
    if (f->textures[number] == NOT_TAKEN) {
        const struct texture *texture = &f->her->textures[number];
        const struct file_texture *t = texture->head;
        f->textures[number] = gpu_texture(texture->bytes, (DXGI_FORMAT)t->format, t->width, t->height, t->mips, texture_is_packed(t->format));
    }
    return f->textures[number];
}

void figure_start(void)
{
    static const uint8_t ONE_WHITE_PIXEL[4] = { 255, 255, 255, 255 };
    white = gpu_texture(ONE_WHITE_PIXEL, DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, 1, false);
    for (int both = 0; both < 2; both++) {
        unsigned side = both ? 0 : GPU_ONE_SIDE;
        solid[both] = gpu_pipeline(figure_vs, sizeof figure_vs, figure_ps, sizeof figure_ps, side | GPU_HIDDEN | GPU_HIDES);
        laid_over[both] = gpu_pipeline(figure_vs, sizeof figure_vs, figure_ps, sizeof figure_ps, side | GPU_HIDDEN | GPU_BLENDED);
        eyes[both] = gpu_pipeline(figure_vs, sizeof figure_vs, figure_eyes_ps, sizeof figure_eyes_ps, side | GPU_HIDDEN | GPU_BLENDED);
    }
}

void figure_stop(void)
{
    for (int both = 0; both < 2; both++) {
        ID3D12PipelineState_Release(solid[both]);
        ID3D12PipelineState_Release(laid_over[both]);
        ID3D12PipelineState_Release(eyes[both]);
    }
}

struct figure *figure_create(const struct character *her)
{
    struct figure *f = calloc(1, sizeof *f);
    if (!f) report_stop("There is no memory for a character.");
    f->her = her;
    f->parts = calloc((size_t)her->part_count + 1, sizeof *f->parts);
    f->textures = malloc(((size_t)her->texture_count + 1) * sizeof *f->textures);
    if (!f->parts || !f->textures) report_stop("There is no memory for a character.");
    for (uint32_t i = 0; i < her->texture_count; i++) f->textures[i] = NOT_TAKEN;
    take_parts(f);
    for (uint32_t i = 0; i < her->part_count; i++)
        for (uint32_t k = 0; k < her->parts[i].head->patches; k++) {
            const struct file_patch *patch = &her->parts[i].patches[k];
            if (!is_seen(her, &her->parts[i], patch)) continue;
            const struct file_material *m = &her->materials[patch->material];
            take_texture(f, m->texture);
            if (m->look == LOOK_EYES) take_texture(f, m->eye_colors);
        }
    return f;
}

void figure_free(struct figure *f)
{
    if (!f) return;
    ID3D12Resource_Release(f->vertices);
    ID3D12Resource_Release(f->indices);
    free(f->parts);
    free(f->textures);
    free(f);
}

/* A part that has shapes goes to the graphics card anew for each picture. They are few and small: faces. */
static D3D12_GPU_VIRTUAL_ADDRESS place_vertices(const struct figure *f, uint32_t number, const float *shapes)
{
    const struct character *her = f->her;
    const struct part *part = &her->parts[number];
    if (!f->parts[number].has_shapes) return ID3D12Resource_GetGPUVirtualAddress(f->vertices) + f->parts[number].first_vertex * sizeof(struct file_vertex);
    D3D12_GPU_VIRTUAL_ADDRESS place;
    size_t size = part->head->vertices * sizeof(struct file_vertex);
    struct file_vertex *shifted = malloc(size + 1);    /* the graphics card's memory is slow to read */
    if (!shifted) report_stop("There is no memory for a face.");
    memcpy(shifted, part->vertices, size);
    for (uint32_t i = 0; i < her->shape_count; i++) {
        const struct shape *shape = &her->shapes[i];
        if (shape->head->part != number || shapes[i] == 0) continue;
        for (uint32_t k = 0; k < shape->head->shifts; k++) {
            struct vector *p = &shifted[shape->shifts[k].vertex].position, by = shape->shifts[k].by;
            *p = (struct vector){ p->x + by.x * shapes[i], p->y + by.y * shapes[i], p->z + by.z * shapes[i] };
        }
    }
    memcpy(gpu_for_this_picture(size, &place), shifted, size);
    free(shifted);
    return place;
}

static D3D12_GPU_VIRTUAL_ADDRESS place_joints(const struct part *part, const struct matrix *places)
{
    D3D12_GPU_VIRTUAL_ADDRESS place;
    struct matrix *joints = gpu_for_this_picture(part->head->joints * sizeof *joints, &place);
    for (uint32_t i = 0; i < part->head->joints; i++) joints[i] = combine(&places[part->joints[i].bone], &part->joints[i].from_mesh);
    return place;
}

static void draw_patch(ID3D12GraphicsCommandList *list, struct figure *f, uint32_t part, const struct file_patch *patch)
{
    const struct file_material *m = &f->her->materials[patch->material];
    struct paint paint = { .has_back = m->look < LOOK_FACE };    /* faces and eyes keep other things there */
    memcpy(paint.color, m->color, sizeof paint.color);
    memcpy(paint.piece, m->piece, sizeof paint.piece);
    bool both = m->both_sides != 0;
    ID3D12GraphicsCommandList_SetPipelineState(list, !m->laid_over ? solid[both] : m->look == LOOK_EYES ? eyes[both] : laid_over[both]);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_MORE_CONSTANTS, GPU_MORE_CONSTANTS, &paint, 0);
    gpu_use_texture(list, GPU_ROOT_TEXTURE, take_texture(f, m->texture));
    gpu_use_texture(list, GPU_ROOT_SECOND_TEXTURE, m->look == LOOK_EYES ? take_texture(f, m->eye_colors) : white);
    ID3D12GraphicsCommandList_DrawIndexedInstanced(list, patch->count, 1, (UINT)(f->parts[part].first_index + patch->first), 0, 0);
}

void figure_draw(ID3D12GraphicsCommandList *list, struct figure *f, const struct pose *pose, const struct camera *camera, float width_by_height)
{
    const struct character *her = f->her;
    float constants[CAMERA_CONSTANTS];
    camera_constants(camera, width_by_height, constants);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, _countof(constants), constants, 0);
    D3D12_INDEX_BUFFER_VIEW corners = { ID3D12Resource_GetGPUVirtualAddress(f->indices), f->indices_size, DXGI_FORMAT_R32_UINT };
    ID3D12GraphicsCommandList_IASetIndexBuffer(list, &corners);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    /* What lies over something comes last, or there would be nothing yet for it to lie over. */
    for (uint32_t over = 0; over < 2; over++)
        for (uint32_t i = 0; i < her->part_count; i++) {
            const struct part *part = &her->parts[i];
            bool placed = false;
            for (uint32_t k = 0; k < part->head->patches; k++) {
                const struct file_patch *patch = &part->patches[k];
                if (!is_seen(her, part, patch) || (her->materials[patch->material].laid_over != 0) != (over != 0)) continue;
                if (!placed) {
                    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_BUFFER, place_vertices(f, i, pose->shapes));
                    ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_SECOND_BUFFER, place_joints(part, pose->places));
                    placed = true;
                }
                draw_patch(list, f, i, patch);
            }
        }
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
}
