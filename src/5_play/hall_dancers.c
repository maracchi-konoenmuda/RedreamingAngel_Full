/* hall_dancers.c: puts the dancers on the ray-traced stage: the same joints and vertices as on the plain floor, as shapes that a ray can meet.
 * In:     the figures of all of them in every outfit, and how each who is there stands in this picture
 * Out:    what stands there, and what the shaders read of them
 * Test:   tests/5_play/test_hall_dancers.c
 *
 * One program finishes the vertices of all parts that are shown, for one picture, and the card sorts them anew. Until somebody moves they stay as they are. */
#include "hall_dancers.h"
#include "cleaned.h"
#include "figure_inside.h"
#include "hall_layout.h"
#include "report.h"
#include "place_cs.h"
#include <stdlib.h>
#include <string.h>

_Static_assert(HALL_DANCERS_TEXTURES + GPU_MOST_TEXTURES <= RAYS_VIEWS, "each texture has a number");

/* The order of HALL_DANCERS_ROOTS in hall_dancers_layout.h, and of what is asked of one part before them. */
enum { ROOT_DANCING, ROOT_PLACED, ROOT_CORNERS, ROOT_MATERIALS_OF, ROOT_PAINTED, ROOT_VERTICES, ROOT_JOINTS, ROOT_TO_PLACE };
enum { ROOT_PLACING = 1 };                 /* among HALL_ROOTS */
enum { PLACED_AT_ONCE = 64 };              /* vertices: numthreads in hall_place.hlsl */

struct run { UINT first, count; };         /* triangles */
static struct { const struct figure *figure; struct run triangles[HERS_ALL]; } outfits[HALL_MOST_DANCERS][OUTFITS_WORN];
static struct { UINT first_vertex, most_vertices; struct gpu_shape shapes[HERS_ALL]; } hers[HALL_MOST_DANCERS];
static const struct figure *placed_now[HALL_MOST_DANCERS];    /* NULL: she is not there */
static struct { ID3D12Resource *placed[2], *corners, *materials_of, *painted; } made;
static int latest;                         /* which of the two was placed last: the other one is how they stood before */
static bool just_placed;                   /* in this picture; if not, nobody moved since the one before */
static ID3D12PipelineState *place;
static uint64_t seen_last, worn_last;      /* sums of all that says how they looked, and of what they wore */

/* ---- What no pose changes ---- */

struct gathered { uint *corners, *materials_of; struct hall_painted *painted; UINT triangles, materials; };

/* What lies over her comes with what glows, and the eyes with the faces: then they get a number beside HERS_ONE_SIDE. NONE: a ray does not meet it. */
enum { NONE = -1 };
static int side_of(const struct file_material *m) { return m->laid_over || m->look == LOOK_EYES ? NONE : m->both_sides ? HERS_BOTH_SIDES : HERS_ONE_SIDE; }

static UINT vertices_of(const struct character *her)
{
    UINT count = 0;
    for (uint32_t i = 0; i < her->part_count; i++) count += her->parts[i].head->vertices;
    return count;
}

static void gather_painted(const struct figure *f, struct gathered *g)
{
    for (uint32_t i = 0; i < f->her->material_count; i++) {
        const struct worn_paint *w = &f->worn[i];
        struct hall_painted *to = &g->painted[g->materials + i];
        *to = (struct hall_painted){ .paint = w->paint, .cleaned_colors = HALL_DANCERS_TEXTURES + w->cleaned_colors, .look = f->her->materials[i].look };
        for (int k = 0; k < TEXTURES_OF_MATERIAL; k++) to->textures[k] = HALL_DANCERS_TEXTURES + w->textures[k];
    }
}

static struct run gather_triangles(const struct figure *f, int side, struct gathered *g)
{
    const struct character *her = f->her;
    struct run run = { g->triangles, 0 };
    for (uint32_t i = 0; i < her->part_count; i++) {
        const struct part *part = &her->parts[i];
        for (uint32_t k = 0; k < part->head->patches; k++) {
            const struct file_patch *patch = &part->patches[k];
            if (!figure_shows(her, part, patch) || side_of(&her->materials[patch->material]) != side) continue;
            for (uint32_t t = 0; t < patch->count / 3; t++, g->triangles++) {
                for (int c = 0; c < 3; c++) g->corners[3 * g->triangles + c] = (uint)f->parts[i].first_vertex + part->indices[patch->first + 3 * t + c];
                g->materials_of[g->triangles] = g->materials + patch->material;
            }
        }
    }
    run.count = g->triangles - run.first;
    return run;
}

static struct gathered room_for(struct figure *const (*figures)[OUTFITS_WORN], int count)
{
    size_t corners = 0, materials = 0;
    for (int d = 0; d < count; d++) for (int o = 0; o < OUTFITS_WORN; o++) {
        const struct character *her = figures[d][o] ? figures[d][o]->her : NULL;
        for (uint32_t i = 0; her && i < her->part_count; i++) for (uint32_t k = 0; k < her->parts[i].head->patches; k++) corners += her->parts[i].patches[k].count;
        materials += her ? her->material_count : 0;
    }
    struct gathered g = { malloc((corners + 1) * sizeof(uint)), malloc((corners / 3 + 1) * sizeof(uint)), calloc(materials + 1, sizeof(struct hall_painted)), 0, 0 };
    if (!g.corners || !g.materials_of || !g.painted) report_stop("There is no memory for the dancers on the ray-traced stage.");
    return g;
}

static struct gpu_mesh mesh_of(int d, struct run triangles)
{
    return (struct gpu_mesh){ made.placed[latest], made.corners, hers[d].most_vertices, sizeof(struct hall_placed), 3 * triangles.first, 3 * triangles.count, hers[d].first_vertex };
}

void hall_dancers_take(struct figure *const (*figures)[OUTFITS_WORN], int count)
{
    UINT vertices = 0;
    struct gathered g = room_for(figures, count);
    for (int d = 0; d < count; d++) {
        hers[d].first_vertex = vertices;
        for (int o = 0; o < OUTFITS_WORN; o++) {
            const struct figure *f = outfits[d][o].figure = figures[d][o];
            if (!f) continue;
            hers[d].most_vertices = max(hers[d].most_vertices, vertices_of(f->her));
            gather_painted(f, &g);
            for (int side = 0; side < HERS_ALL; side++) outfits[d][o].triangles[side] = gather_triangles(f, side, &g);
            g.materials += f->her->material_count;
        }
        vertices += hers[d].most_vertices;
    }
    for (int i = 0; i < GPU_MOST_TEXTURES && gpu_texture_is_there(i); i++) gpu_rays_texture(HALL_DANCERS_TEXTURES + i, i);
    made.corners = gpu_buffer(g.corners, (3 * (size_t)g.triangles + 1) * sizeof(uint));
    made.materials_of = gpu_buffer(g.materials_of, ((size_t)g.triangles + 1) * sizeof(uint));
    made.painted = gpu_buffer(g.painted, ((size_t)g.materials + 1) * sizeof(struct hall_painted));
    for (int i = 0; i < 2; i++) made.placed[i] = gpu_rays_buffer(((size_t)vertices + 1) * sizeof(struct hall_placed));
    for (int d = 0; d < count; d++) for (int o = 0; o < OUTFITS_WORN; o++) for (int side = 0; side < HERS_ALL; side++) {
        const struct gpu_mesh mesh = mesh_of(d, outfits[d][o].triangles[side]);
        if (mesh.corner_count) gpu_rays_shape_room(&hers[d].shapes[side], &mesh);
    }
    place = gpu_rays_program(place_cs, sizeof place_cs);
    seen_last = worn_last = 0;
    free(g.corners);
    free(g.materials_of);
    free(g.painted);
}

void hall_dancers_free(void)
{
    ID3D12Resource *const buffers[] = { made.placed[0], made.placed[1], made.corners, made.materials_of, made.painted };
    for (int i = 0; i < _countof(buffers); i++) if (buffers[i]) ID3D12Resource_Release(buffers[i]);
    if (place) ID3D12PipelineState_Release(place);
    for (int d = 0; d < HALL_MOST_DANCERS; d++) for (int side = 0; side < HERS_ALL; side++) gpu_rays_shape_free(&hers[d].shapes[side]);
    memset(&made, 0, sizeof made);
    place = NULL;
}

/* ---- One picture ---- */

/* FNV-1a, but 8 bytes at a time: two pictures that differ have the same sum about once in 2 to the 64. */
static uint64_t summed(uint64_t sum, const void *of, size_t size)
{
    static const uint64_t PRIME = 0x100000001b3;
    const uint8_t *bytes = of;
    for (; size; ) {
        uint64_t next = 0;
        const size_t taken = min(size, sizeof next);
        memcpy(&next, bytes, taken);
        sum = (sum ^ next) * PRIME;
        sum ^= sum >> 32;                  /* or what differs in the upper bits alone would stay there */
        bytes += taken;
        size -= taken;
    }
    return sum;
}

enum hall_dancers_since hall_dancers_since_last(const struct hall_who *who)
{
    static const uint64_t BEGINS = 0xcbf29ce484222325;
    const bool cleaned = cleaned_shown();
    uint64_t sum = summed(BEGINS, &cleaned, sizeof cleaned);
    for (int d = 0; d < who->count; d++) {
        const struct figure *f = who->figures[d];
        sum = summed(sum, &f, sizeof f);
        if (!f) continue;
        sum = summed(sum, who->poses[d]->places, f->her->bone_count * sizeof *who->poses[d]->places);
        sum = summed(sum, who->poses[d]->shapes, f->her->shape_count * sizeof *who->poses[d]->shapes);
        if (!who->dents[d]) continue;
        const struct dent_moment moment = dent_moment(who->dents[d]);
        sum = summed(sum, &moment.seconds, sizeof moment.seconds);
        sum = summed(sum, &moment.share, sizeof moment.share);
    }
    uint64_t worn = summed(BEGINS, &cleaned, sizeof cleaned);
    worn = summed(worn, who->figures, who->count * sizeof *who->figures);
    const enum hall_dancers_since since = worn != worn_last ? DANCERS_CHANGED : sum != seen_last ? DANCERS_MOVED : DANCERS_THE_SAME;
    seen_last = sum;
    worn_last = worn;
    return since;
}

static const struct run *triangles_of(int d)
{
    for (int o = 0; o < OUTFITS_WORN; o++) if (outfits[d][o].figure && outfits[d][o].figure == placed_now[d]) return outfits[d][o].triangles;
    return NULL;
}

static void place_part(ID3D12GraphicsCommandList *list, int first_root, const struct figure *f, uint32_t part, UINT first_vertex)
{
    const struct hall_placing asked = { first_vertex + (uint)f->parts[part].first_vertex, f->her->parts[part].head->vertices };
    ID3D12GraphicsCommandList_SetComputeRoot32BitConstants(list, ROOT_PLACING, sizeof asked / 4, &asked, 0);
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, first_root + ROOT_VERTICES, f->parts[part].vertices);
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, first_root + ROOT_JOINTS, f->parts[part].joints);
    gpu_rays_run(place, (asked.count + PLACED_AT_ONCE - 1) / PLACED_AT_ONCE, 1);
}

void hall_dancers_place(ID3D12GraphicsCommandList *list, int first_root, const struct hall_who *who)
{
    latest = !latest;
    just_placed = true;
    figures_place(who->count, who->figures, who->poses, who->dents);
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(list, first_root + ROOT_TO_PLACE, ID3D12Resource_GetGPUVirtualAddress(made.placed[latest]));
    bool any = false;
    for (int d = 0; d < who->count; d++) {
        const struct figure *f = placed_now[d] = who->figures[d];
        for (uint32_t i = 0; f && i < f->her->part_count; i++) if (f->parts[i].is_there) { place_part(list, first_root, f, i, hers[d].first_vertex); any = true; }
    }
    if (!any) return;
    gpu_rays_written(made.placed[latest]);
    for (int d = 0; d < who->count; d++) {
        const struct run *triangles = triangles_of(d);
        for (int side = 0; triangles && side < HERS_ALL; side++) {
            const struct gpu_mesh mesh = mesh_of(d, triangles[side]);
            if (mesh.corner_count) gpu_rays_shape_anew(&hers[d].shapes[side], &mesh);
        }
    }
}

int hall_dancers_standing(struct gpu_standing *to)
{
    static const struct matrix WHERE_THEY_ARE = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } };    /* placed says it */
    int count = 0;
    for (int d = 0; d < HALL_MOST_DANCERS; d++) {
        const struct run *triangles = triangles_of(d);
        for (int side = 0; triangles && side < HERS_ALL; side++) if (triangles[side].count)
            to[count++] = (struct gpu_standing){ hers[d].shapes[side].shape, WHERE_THEY_ARE, (UINT)(HALL_DANCERS + d * HERS_ALL + side), SEES_DANCER << d, side == HERS_ONE_SIDE };
    }
    return count;
}

D3D12_GPU_VIRTUAL_ADDRESS hall_dancers_before(void)
{
    ID3D12Resource *before = made.placed[just_placed ? !latest : latest];
    just_placed = false;
    return ID3D12Resource_GetGPUVirtualAddress(before);
}

void hall_dancers_hand_over(ID3D12GraphicsCommandList *list, int first_root, const float *forward)
{
    struct hall_dancing now = { .to_light = figures_light(forward), .cleaned = cleaned_shown() };
    for (int d = 0; d < HALL_MOST_DANCERS; d++) {
        const struct run *triangles = triangles_of(d);
        for (int side = 0; triangles && side < HERS_ALL; side++) now.hers[d * HERS_ALL + side] = (struct hall_hers){ .first_triangle = triangles[side].first, .first_vertex = hers[d].first_vertex };
    }
    D3D12_GPU_VIRTUAL_ADDRESS at;
    memcpy(gpu_for_this_picture(sizeof now, &at), &now, sizeof now);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(list, first_root + ROOT_DANCING, at);
    const struct { int root; ID3D12Resource *buffer; } reads[] = { { ROOT_PLACED, made.placed[latest] }, { ROOT_CORNERS, made.corners }, { ROOT_MATERIALS_OF, made.materials_of }, { ROOT_PAINTED, made.painted } };
    for (int i = 0; i < _countof(reads); i++) ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, first_root + reads[i].root, ID3D12Resource_GetGPUVirtualAddress(reads[i].buffer));
}
