/* figure.c: puts characters on the graphics card, and draws each as her pose has her.
 * In:     characters, the pose of each and the camera
 * Out:    the characters, drawn into the picture
 * Test:   tests/5_play/test_look.c */
#include "figure_inside.h"
#include "cleaned.h"
#include "dance_text.h"
#include "head.h"
#include "report.h"
#include "figure_vs.h"
#include "figure_ps.h"
#include "laid_over_ps.h"
#include "face_ps.h"
#include "eyes_ps.h"
#include "face_line_ps.h"
#include "hair_shade_vs.h"
#include "hair_shade_ps.h"
#include "look_ps.h"
#include "bangs_ps.h"
#include "shadow_vs.h"
#include "line_vs.h"
#include "line_ps.h"
#include <stdlib.h>
#include <string.h>

_Static_assert(MOST_DANCERS <= GPU_MOST_ASIDE, "each has a square for the shade of her hair");
_Static_assert(sizeof(struct camera_values) == 4 * GPU_CONSTANTS, "as many as the shaders get");

static ID3D12PipelineState *depth_only[2], *solid[2], *drawn[2], *laid_over[2], *faces[2], *eyes[2], *bangs[2], *see_through[2];    /* [1]: seen from both sides */
static ID3D12PipelineState *outline, *face_outline, *hair_shade, *shadow;

static bool shades_face(const struct part *part, const struct file_patch *patch)
{
    return part->shown && patch->material == SHADES_FACE && patch->count;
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

    struct vertex *all = malloc((vertex_count + 1) * sizeof *all);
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

void figure_start(void)
{
    figure_paint_start();
    outline = gpu_pipeline(line_vs, sizeof line_vs, line_ps, sizeof line_ps, GPU_OTHER_SIDE | GPU_HIDDEN | GPU_HIDES);
    face_outline = gpu_pipeline(line_vs, sizeof line_vs, face_line_ps, sizeof face_line_ps, GPU_OTHER_SIDE | GPU_HIDDEN | GPU_HIDES);
    hair_shade = gpu_pipeline(hair_shade_vs, sizeof hair_shade_vs, hair_shade_ps, sizeof hair_shade_ps, GPU_ASIDE);
    shadow = gpu_pipeline(shadow_vs, sizeof shadow_vs, NULL, 0, GPU_ON_SHADOW | GPU_HIDDEN | GPU_HIDES);
    for (int both = 0; both < 2; both++) {
        unsigned side = both ? 0 : GPU_ONE_SIDE;
        depth_only[both] = gpu_pipeline(figure_vs, sizeof figure_vs, NULL, 0, side | GPU_HIDDEN | GPU_HIDES);
        solid[both] = gpu_pipeline(figure_vs, sizeof figure_vs, figure_ps, sizeof figure_ps, side | GPU_HIDDEN);
        drawn[both] = gpu_pipeline(figure_vs, sizeof figure_vs, look_ps, sizeof look_ps, side | GPU_HIDDEN);
        laid_over[both] = gpu_pipeline(figure_vs, sizeof figure_vs, laid_over_ps, sizeof laid_over_ps, side | GPU_HIDDEN | GPU_BLENDED);
        faces[both] = gpu_pipeline(figure_vs, sizeof figure_vs, face_ps, sizeof face_ps, side | GPU_HIDDEN | GPU_MARKS);
        bangs[both] = gpu_pipeline(figure_vs, sizeof figure_vs, look_ps, sizeof look_ps, side | GPU_HIDDEN | GPU_WHERE_NOT_MARKED);
        see_through[both] = gpu_pipeline(figure_vs, sizeof figure_vs, bangs_ps, sizeof bangs_ps, side | GPU_HIDDEN | GPU_WHERE_MARKED | GPU_BLENDED);
        eyes[both] = gpu_pipeline(figure_vs, sizeof figure_vs, eyes_ps, sizeof eyes_ps, side | GPU_HIDDEN | GPU_BLENDED);
    }
}

void figure_stop(void)
{
    ID3D12PipelineState_Release(outline);
    ID3D12PipelineState_Release(face_outline);
    ID3D12PipelineState_Release(hair_shade);
    ID3D12PipelineState_Release(shadow);
    for (int both = 0; both < 2; both++) {
        ID3D12PipelineState_Release(depth_only[both]);
        ID3D12PipelineState_Release(drawn[both]);
        ID3D12PipelineState_Release(solid[both]);
        ID3D12PipelineState_Release(laid_over[both]);
        ID3D12PipelineState_Release(faces[both]);
        ID3D12PipelineState_Release(eyes[both]);
        ID3D12PipelineState_Release(bangs[both]);
        ID3D12PipelineState_Release(see_through[both]);
    }
}

struct figure *figure_create(const struct character *her, struct figure *in_default)
{
    struct figure *f = calloc(1, sizeof *f);
    if (!f) report_stop("There is no memory for a character.");
    f->her = her;
    f->in_default = in_default;
    f->parts = calloc((size_t)her->part_count + 1, sizeof *f->parts);
    f->textures = malloc(((size_t)her->texture_count + 1) * sizeof *f->textures);
    f->cleaned = malloc(((size_t)her->texture_count + 1) * sizeof *f->cleaned);
    f->texture_sets = calloc((size_t)her->material_count + 1, sizeof *f->texture_sets);
    f->clean_sets = calloc((size_t)her->material_count + 1, sizeof *f->clean_sets);
    f->worn = calloc((size_t)her->material_count + 1, sizeof *f->worn);
    if (!f->parts || !f->textures || !f->cleaned || !f->texture_sets || !f->clean_sets || !f->worn) report_stop("There is no memory for a character.");
    for (uint32_t i = 0; i < her->texture_count; i++) f->textures[i] = f->cleaned[i] = NOT_TAKEN;
    take_parts(f);
    for (uint32_t i = 0; i < her->part_count; i++) f->parts[i].has_cheeks = her->parts[i].shown && cheek_find(her, i, &f->parts[i].cheek);
    figure_take_materials(f);
    return f;
}

void figure_free(struct figure *f)
{
    if (!f) return;
    ID3D12Resource_Release(f->vertices);
    ID3D12Resource_Release(f->indices);
    free(f->parts);
    ID3D12Resource_Release(f->paints);
    free(f->textures);
    free(f->cleaned);
    free(f->texture_sets);
    free(f->clean_sets);
    free(f->worn);
    free(f);
}

/* A part that has shapes goes to the graphics card anew for each picture, and so does one that gives way while an arm presses into it. Up to nine steps of a picture draw each of them.
 * The first are few and small: faces; of the others each dancer has a few, with her chest and the clothes on it. dent: NULL if nothing of her gives way. */
static D3D12_GPU_VIRTUAL_ADDRESS place_vertices(const struct figure *f, uint32_t number, const struct pose *pose, const struct dent *dent)
{
    const struct character *her = f->her;
    const struct part *part = &her->parts[number];
    const bool gives_way = dent && dent_moves(dent, number);
    const float *shapes = pose->shapes;
    if (!f->parts[number].has_shapes && !gives_way) return ID3D12Resource_GetGPUVirtualAddress(f->vertices) + f->parts[number].first_vertex * sizeof(struct vertex);
    D3D12_GPU_VIRTUAL_ADDRESS place;
    size_t size = part->head->vertices * sizeof(struct vertex);
    if (!f->parts[number].has_shapes) {           /* large, but nothing of it is read again */
        struct vertex *there = gpu_read_often(size, &place);
        memcpy(there, part->vertices, size);
        dent_lay(dent, number, pose->places, there);
        return place;
    }
    struct vertex *shifted = malloc(size + 1);    /* the graphics card's memory is slow to read */
    if (!shifted) report_stop("There is no memory for a face.");
    memcpy(shifted, part->vertices, size);
    if (gives_way) dent_lay(dent, number, pose->places, shifted);
    for (uint32_t i = 0; i < her->shape_count; i++) {
        const struct shape *shape = &her->shapes[i];
        if (shape->head->part != number || shapes[i] == 0) continue;
        for (uint32_t k = 0; k < shape->head->shifts; k++) {
            float3 *p = &shifted[shape->shifts[k].vertex].position, by = shape->shifts[k].by;
            *p = (struct vector){ p->x + by.x * shapes[i], p->y + by.y * shapes[i], p->z + by.z * shapes[i] };
        }
    }
    float deep[SIDES];
    if (f->parts[number].has_cheeks) cheek_lay(her, number, &f->parts[number].cheek, pose->places, shifted, deep);
    memcpy(gpu_read_often(size, &place), shifted, size);
    free(shifted);
    return place;
}

static D3D12_GPU_VIRTUAL_ADDRESS place_joints(const struct part *part, const struct matrix *places)
{
    D3D12_GPU_VIRTUAL_ADDRESS place;
    struct joint *joints = gpu_for_this_picture(part->head->joints * sizeof *joints, &place);
    for (uint32_t i = 0; i < part->head->joints; i++) joints[i].to_stage = combine(&places[part->joints[i].bone], &part->joints[i].from_mesh);
    return place;
}

static D3D12_GPU_VIRTUAL_ADDRESS place_head(const struct part *part, const struct matrix *places, int number)
{
    D3D12_GPU_VIRTUAL_ADDRESS place;
    struct head_values *head = gpu_for_this_picture(sizeof *head, &place);
    struct head_values values = head_of(part, places);    /* the graphics card's memory is slow to read */
    values.number = (float)number;
    *head = values;
    return place;
}

/* What this picture takes of her. number: which of the dancers she is, from 0. */
static void place_parts(struct figure *f, int number, const struct pose *pose, const struct dent *dent)
{
    for (uint32_t i = 0; i < f->her->part_count; i++) {
        const struct part *part = &f->her->parts[i];
        bool there = false;
        for (uint32_t k = 0; k < part->head->patches; k++) there |= figure_shows(f->her, part, &part->patches[k]) || shades_face(part, &part->patches[k]);
        f->parts[i].is_there = there;
        if (!there) continue;
        f->parts[i].vertices = place_vertices(f, i, pose, dent);
        f->parts[i].joints = place_joints(part, pose->places);
        f->parts[i].head = place_head(part, pose->places, number);
    }
}

static ID3D12PipelineState *pipeline_for(enum figure_layer layer, const struct file_material *m)
{
    bool both = m->both_sides != 0, laid = m->laid_over != 0, of_face = m->look == LOOK_FACE || m->look == LOOK_EYES;
    bool fades = m->fades && m->look == LOOK_DRAWN && !laid;
    switch (layer) {
    case SHADOW_THROWN: return !laid && m->look != LOOK_EYES ? shadow : NULL;
    case DEPTH: return !laid && !fades ? depth_only[both] : NULL;
    case FACES: return m->look == LOOK_FACE ? faces[both] : NULL;
    case EYES: return m->look == LOOK_EYES ? eyes[both] : NULL;
    case BANGS_DEPTH: return fades ? depth_only[both] : NULL;
    case SOLID: return laid || of_face ? NULL : fades ? bangs[both] : m->look == LOOK_DRAWN ? drawn[both] : solid[both];
    case SEE_THROUGH: return fades ? see_through[both] : NULL;
    case OUTLINES:
        if (laid || !(m->line_width > 0)) return NULL;
        return m->look == LOOK_DRAWN ? outline : m->look == LOOK_FACE ? face_outline : NULL;
    case LAID_OVER: return laid && !of_face ? laid_over[both] : NULL;
    default: return NULL;
    }
}

/* What shades a face has no material. */
static void use_material(ID3D12GraphicsCommandList *list, const struct figure *f, uint32_t material)
{
    ID3D12GraphicsCommandList_SetGraphicsRootConstantBufferView(list, GPU_ROOT_MORE_CONSTANTS,
        ID3D12Resource_GetGPUVirtualAddress(f->paints) + material * sizeof(struct placed_paint));
    gpu_use_texture_set(list, (cleaned_shown() ? f->clean_sets : f->texture_sets)[material]);
}

/* mark: her own, other than 0. */
static void draw_layer(ID3D12GraphicsCommandList *list, const struct figure *f, enum figure_layer layer, UINT mark)
{
    const struct character *her = f->her;
    D3D12_INDEX_BUFFER_VIEW corners = { ID3D12Resource_GetGPUVirtualAddress(f->indices), f->indices_size, DXGI_FORMAT_R32_UINT };
    ID3D12GraphicsCommandList_IASetIndexBuffer(list, &corners);
    for (uint32_t i = 0; i < her->part_count; i++) {
        if (!f->parts[i].is_there) continue;
        ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_BUFFER, f->parts[i].vertices);
        ID3D12GraphicsCommandList_SetGraphicsRootShaderResourceView(list, GPU_ROOT_SECOND_BUFFER, f->parts[i].joints);
        ID3D12GraphicsCommandList_SetGraphicsRootConstantBufferView(list, GPU_ROOT_LAST_CONSTANTS, f->parts[i].head);
        for (uint32_t k = 0; k < her->parts[i].head->patches; k++) {
            const struct file_patch *patch = &her->parts[i].patches[k];
            bool seen = figure_shows(her, &her->parts[i], patch), shades = layer == HAIR_SHADE && shades_face(&her->parts[i], patch);
            ID3D12PipelineState *pipeline = shades ? hair_shade : seen ? pipeline_for(layer, &her->materials[patch->material]) : NULL;
            if (!pipeline) continue;
            ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
            if (seen) use_material(list, f, patch->material);
            /* What does not show through takes away the mark of a brow behind it. */
            ID3D12GraphicsCommandList_OMSetStencilRef(list, layer == FACES && !her->materials[patch->material].shows_through ? 0 : mark);
            ID3D12GraphicsCommandList_DrawIndexedInstanced(list, patch->count, 1, (UINT)(f->parts[i].first_index + patch->first), 0, 0);
        }
    }
}

/* It goes round with the camera, so that she is lit alike from every side. All but straight from above or below there is no side,
 * and it comes to rest. */
struct vector figures_light(const float *forward)
{
    static const struct vector FROM_THE_FRONT = { LIGHT_FROM_THE_FRONT };
    static const float STEEP = 0.08f;                 /* so little aside is as good as straight from above */
    const struct vector l = FROM_THE_FRONT;
    float x = -forward[0], z = -forward[2], round = atan2f(x, z), aside = fminf(sqrtf(x * x + z * z) / STEEP, 1);
    float c = cosf(round) * aside, s = sinf(round) * aside;
    return unit_vector((struct vector){ l.x * c + l.z * s, l.y, l.z * c - l.x * s });
}

void figures_place(int count, struct figure *const *figures, const struct pose *const *poses, const struct dent *const *dents)
{
    for (int i = 0; i < count; i++) if (figures[i]) place_parts(figures[i], i, poses[i], dents[i]);
    gpu_all_is_placed();
}

void figures_draw(ID3D12GraphicsCommandList *list, enum figure_layer layer, int count, struct figure *const *figures,
                  const struct camera *camera, struct picture_size picture)
{
    struct camera_values values = camera_values(camera, picture);
    struct vector light = figures_light(&values.forward.x);
    values.own_0 = light.x;
    values.own_1 = light.y;
    values.own_2 = light.z;
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof values / 4, &values, 0);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    for (int i = 0; i < count; i++) {
        if (!figures[i]) continue;
        if (layer == HAIR_SHADE) gpu_draw_aside(i);
        draw_layer(list, figures[i], layer, 1 + (UINT)i);
    }
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
}
