/* surface.c: the finer surface of a figure on the graphics card: hands over what stays the same once, and has the card work out the rest in the pose of each picture.
 * In:     the finer surface as src/shared/finer.h has it, and what the pose does to her parts
 * Out:    vertices that stand on the stage already, and the finer triangles between them
 * Test:   tests/5_play/test_surface.c */
#include "surface.h"
#include "layout.h"
#include "report.h"
#include "spots_cs.h"
#include "points_cs.h"
#include <process.h>
#include <stdlib.h>
#include <string.h>

struct surface {
    const struct character *her;                            /* the first five: for the thread that works out the finer surface */
    const struct edge_words *words;
    const char *who;
    struct finer finer;
    HANDLE thread;
    uint32_t part_count;
    struct one { size_t triangles, points, corners, says; uint32_t point_count, spot_count, first_spot, cuts; } *parts;    /* the first four: where those of the part begin */
    ID3D12Resource *triangles, *points, *corners, *says;    /* of all parts, one after another; made once */
    ID3D12Resource *places, *placed;                        /* what the card fills for each picture: see surface.hlsl */
    UINT corners_size;
};

static ID3D12PipelineState *spots, *points;
static ID3D12Resource *stands;       /* a joint that leaves a vertex where it is */
static ID3D12Resource *no_shift;     /* the card wants a buffer even where it reads none */

void surface_start(void)
{
    static const struct joint STANDS = { { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } } };
    static const struct spot_shift NONE_AT_ALL = { 0 };
    spots = gpu_work(spots_cs, sizeof spots_cs);
    points = gpu_work(points_cs, sizeof points_cs);
    stands = gpu_buffer(&STANDS, sizeof STANDS);
    no_shift = gpu_buffer(&NONE_AT_ALL, sizeof NONE_AT_ALL);
}

void surface_stop(void)
{
    ID3D12PipelineState_Release(spots);
    ID3D12PipelineState_Release(points);
    ID3D12Resource_Release(stands);
    ID3D12Resource_Release(no_shift);
}

static unsigned __stdcall work_out(void *given)
{
    struct surface *s = given;
    finer_make(s->her, s->words, s->who, &s->finer);
    return 0;
}

struct surface *surface_create(const struct character *her, const struct edge_words *words, const char *who)
{
    struct surface *s = calloc(1, sizeof *s);
    if (!s) report_stop("There is no memory for a figure's surface.");
    s->her = her;
    s->words = words;
    s->who = who;
    s->thread = (HANDLE)_beginthreadex(NULL, 0, work_out, s, 0, NULL);
    if (!s->thread) report_stop("Windows cannot start the thread that rounds a figure.");
    return s;
}

void surface_finish(struct surface *s)
{
    const struct finer *finer = &s->finer;
    WaitForSingleObject(s->thread, INFINITE);
    CloseHandle(s->thread);
    struct one *parts = calloc((size_t)finer->part_count + 1, sizeof *parts), all = { 0 };
    if (!parts) report_stop("There is no memory for a figure's surface.");
    s->part_count = finer->part_count;
    s->parts = parts;
    for (uint32_t i = 0; i < finer->spot_count; i++) if (!parts[finer->spots[i].part].spot_count++) parts[finer->spots[i].part].first_spot = i;
    for (uint32_t i = 0; i < finer->part_count; i++) {
        const struct finer_part *p = &finer->parts[i];
        parts[i].triangles = all.triangles; parts[i].points = all.points; parts[i].corners = all.corners; parts[i].says = parts[i].first_spot;
        parts[i].point_count = p->point_count;
        parts[i].cuts = p->cuts;
        all.triangles += p->triangle_count; all.points += p->point_count; all.corners += p->corner_count;
    }
    struct round_triangle *triangles = calloc(all.triangles + 1, sizeof *triangles);
    struct round_point *of_all = calloc(all.points + 1, sizeof *of_all);
    uint32_t *corners = calloc(all.corners + 1, sizeof *corners), *says = calloc((size_t)finer->spot_count + 1, sizeof *says);
    if (!triangles || !of_all || !corners || !says) report_stop("There is no memory for a figure's surface.");
    for (uint32_t i = 0; i < finer->part_count; i++) {
        const struct finer_part *p = &finer->parts[i];
        if (!p->triangle_count) continue;
        memcpy(triangles + parts[i].triangles, p->triangles, p->triangle_count * sizeof *triangles);
        memcpy(of_all + parts[i].points, p->points, p->point_count * sizeof *of_all);
        memcpy(corners + parts[i].corners, p->corners, p->corner_count * sizeof *corners);
    }
    for (uint32_t i = 0; i < finer->spot_count; i++) says[i] = finer->spots[i].point;
    s->corners_size = (UINT)(all.corners * sizeof *corners);
    s->triangles = gpu_buffer(triangles, (all.triangles + 1) * sizeof *triangles);
    s->points = gpu_buffer(of_all, (all.points + 1) * sizeof *of_all);
    s->corners = gpu_buffer(corners, (all.corners + 1) * sizeof *corners);
    s->says = gpu_buffer(says, ((size_t)finer->spot_count + 1) * sizeof *says);
    s->places = gpu_card_buffer(((size_t)finer->spot_count + 1) * sizeof(struct vector));
    s->placed = gpu_card_buffer((all.points + 1) * sizeof(struct vertex));
    free(triangles);
    free(of_all);
    free(corners);
    free(says);
    finer_free(&s->finer);
}

void surface_free(struct surface *s)
{
    if (!s) return;
    ID3D12Resource *all[] = { s->triangles, s->points, s->corners, s->says, s->places, s->placed };
    for (int i = 0; i < _countof(all); i++) ID3D12Resource_Release(all[i]);
    free(s->parts);
    free(s);
}

static D3D12_GPU_VIRTUAL_ADDRESS in(ID3D12Resource *buffer, size_t at) { return ID3D12Resource_GetGPUVirtualAddress(buffer) + at; }

static void work_on(const struct surface *s, uint32_t part, const struct posed_part *posed, bool on_spots)
{
    const struct one *p = &s->parts[part];
    struct surface_values values = { .count = on_spots ? p->spot_count : p->point_count, .first_spot = p->first_spot };
    struct gpu_work_step step = {
        .reads = { posed->vertices, posed->joints, in(s->triangles, p->triangles * sizeof(struct round_triangle)), in(s->points, p->points * sizeof(struct round_point)),
                   in(s->says, p->says * sizeof(uint32_t)), in(no_shift, 0) },
        .writes = { in(s->places, 0), in(s->placed, p->points * sizeof(struct vertex)) },
        .groups = (values.count + SURFACE_GROUP - 1) / SURFACE_GROUP,
    };
    _Static_assert(sizeof values == sizeof step.constants, "as many as the shaders get");
    memcpy(step.constants, &values, sizeof values);
    if (step.groups) gpu_work_do(&step);
}

/* First the spots of all, then the points of all: so the card waits only once in between. */
void surfaces_shape(int count, struct surface *const *surfaces, const struct posed_part *const *parts)
{
    for (int on_spots = 1; on_spots >= 0; on_spots--) {
        gpu_work_begin(on_spots ? spots : points);
        for (int i = 0; i < count; i++)
            for (uint32_t k = 0; surfaces[i] && k < surfaces[i]->part_count; k++) if (parts[i][k].is_there) work_on(surfaces[i], k, &parts[i][k], on_spots);
        for (int i = 0; i < count; i++) if (surfaces[i]) gpu_work_written(on_spots ? surfaces[i]->places : surfaces[i]->placed, !on_spots);
    }
}

struct posed_part surface_part(const struct surface *s, uint32_t part, const struct posed_part *as_built)
{
    struct posed_part posed = *as_built;
    posed.vertices = in(s->placed, s->parts[part].points * sizeof(struct vertex));
    posed.joints = in(stands, 0);
    return posed;
}

D3D12_INDEX_BUFFER_VIEW surface_corners(const struct surface *s) { return (D3D12_INDEX_BUFFER_VIEW){ in(s->corners, 0), s->corners_size, DXGI_FORMAT_R32_UINT }; }

struct stretch surface_stretch(const struct surface *s, uint32_t part, uint32_t first, uint32_t count)
{
    const struct one *p = &s->parts[part];
    return (struct stretch){ (UINT)(p->corners + (size_t)first * p->cuts * p->cuts), count * p->cuts * p->cuts };
}
