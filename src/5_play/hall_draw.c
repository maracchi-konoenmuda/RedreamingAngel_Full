/* hall_draw.c: has the graphics card draw the hall by rays. While nothing changes, each picture adds samples to those before it, and so it becomes clean.
 * In:     the hall as hall_set.c read it, the dancers, the camera, and how far the song has come
 * Out:    its picture in the window
 * Test:   tests/5_play/test_hall.c */
#include "hall_draw.h"
#include "gpu_rays.h"
#include "report.h"
#include "trace_cs.h"
#include "take_cs.h"
#include "smaller_cs.h"
#include "larger_cs.h"
#include "lay_cs.h"
#include <string.h>

/* The accepted look of the air: dark, with a haze that shows the beams. */
static const float3 SKY = { 0.006f, 0.004f, 0.015f };
static const float HAZE_DENSITY = 0.0028f;    /* of the light, in a metre */
static const float HAZE_FORWARD = 0.35f;
static const float3 HAZE_FROM = { -50, -4, -49 }, HAZE_TO = { 50, 32, 41 };    /* m */

enum { SAMPLES_A_PICTURE = 4 };            /* as many as the accepted design has while it plays */
enum { MOST_SAMPLES = 4096 };              /* then the picture is as clean as the eye can see, and the card may rest */
enum { GLOW_PICTURES = 6 };                /* each half as large as the one before, the first half as large as the hall's picture */
enum { GROUP = 8 };                        /* pixels, each way, that a program works on at once: numthreads in the shaders */

/* The numbers under which the programs find them. */
enum { GLOW_NUMBER, SHOWN_NUMBER = GLOW_NUMBER + GLOW_PICTURES, TEXTURE_NUMBER };
/* The order of HALL_ROOTS in hall_layout.h. */
enum { ROOT_FRAME, ROOT_FINISH, ROOT_AROUND, ROOT_FIRST_TRIANGLES, ROOT_CORNERS, ROOT_MATERIALS_OF, ROOT_VERTICES, ROOT_MATERIALS, ROOT_LAMPS, ROOT_GATHERED, ROOT_DANCERS };

static struct { ID3D12PipelineState *trace, *take, *smaller, *larger, *lay; } programs;
static struct { ID3D12Resource *first_triangles, *corners, *materials_of, *vertices, *materials, *lamps, *shapes[HALL_KINDS]; } hall;
static UINT lamp_count;
static struct hall_list people;            /* of struct hall_person */
static struct gpu_standing *standing;      /* all that stands in the hall: first what stays where it is, then the crowd, and then the dancers */
enum { STAY = 2 };
static size_t textures_taken;

static struct { ID3D12Resource *gathered, *glow[GLOW_PICTURES], *shown; UINT width, height; } made;    /* as large as the picture */
static struct hall_frame last;             /* what was seen, for as long as samples are added */
static UINT samples, seed;

/* ---- Taking the hall over ---- */

static void take_programs(void)
{
    programs.trace = gpu_rays_program(trace_cs, sizeof trace_cs);
    programs.take = gpu_rays_program(take_cs, sizeof take_cs);
    programs.smaller = gpu_rays_program(smaller_cs, sizeof smaller_cs);
    programs.larger = gpu_rays_program(larger_cs, sizeof larger_cs);
    programs.lay = gpu_rays_program(lay_cs, sizeof lay_cs);
}

static void take_texture(struct hall_texture *t)
{
    const int number = TEXTURE_NUMBER + (int)textures_taken;
    if (number >= HALL_DANCERS_TEXTURES) report_stop("The ray-traced stage has more than %d textures.", HALL_DANCERS_TEXTURES - TEXTURE_NUMBER);
    gpu_rays_texture(number, gpu_texture(t->pixels, t->colors ? DXGI_FORMAT_R8G8B8A8_UNORM_SRGB : DXGI_FORMAT_R8G8B8A8_UNORM, t->wide, t->high, t->sizes, false));
    free(t->pixels);
    t->pixels = NULL;
    textures_taken++;
}

static int as_numbered(int texture) { return texture == NO_TEXTURE ? NO_TEXTURE : TEXTURE_NUMBER + texture; }

static void take_shapes(struct hall_set *s)
{
    struct hall_material *m = s->materials.at;
    for (size_t i = 0; i < s->materials.count; i++) {
        m[i].colors = as_numbered(m[i].colors);
        m[i].made_of = as_numbered(m[i].made_of);
        m[i].normals = as_numbered(m[i].normals);
        m[i].screen = as_numbered(m[i].screen);
    }
    hall.first_triangles = gpu_buffer(s->first_triangles, sizeof s->first_triangles);
    hall.corners = gpu_buffer(s->corners.at, s->corners.count * sizeof(uint));
    hall.materials_of = gpu_buffer(s->materials_of.at, s->materials_of.count * sizeof(uint));
    hall.vertices = gpu_buffer(s->vertices.at, s->vertices.count * sizeof(struct hall_vertex));
    hall.materials = gpu_buffer(s->materials.at, s->materials.count * sizeof(struct hall_material));
    hall.lamps = gpu_buffer(s->lamps.at, s->lamps.count * sizeof(struct hall_lamp));
    lamp_count = (UINT)s->lamps.count;
    for (int i = 0; i < HALL_KINDS; i++)
        hall.shapes[i] = gpu_rays_shape(&(struct gpu_mesh){ hall.vertices, hall.corners, (UINT)s->vertices.count, sizeof(struct hall_vertex), 3 * s->first_triangles[i], 3 * s->triangles[i] });
    people = s->people;                    /* taken over, and not to be freed with the rest */
    s->people = (struct hall_list){ 0 };
    static const struct matrix WHERE_IT_IS = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } };
    standing = room_for(STAY + STAND_FOR_EACH * people.count + HALL_MOST_DANCERS * HERS_ALL, sizeof *standing);
    standing[0] = (struct gpu_standing){ hall.shapes[HALL_SET], WHERE_IT_IS, HALL_SET, SEES_SET };
    standing[1] = (struct gpu_standing){ hall.shapes[HALL_DARK], WHERE_IT_IS, HALL_DARK, SEES_DARK };
}

bool hall_draw_take(struct hall_set *s, struct figure *const (*figures)[OUTFITS_WORN], int dancers)
{
    if (!programs.trace) { take_programs(); return false; }
    if (textures_taken < s->textures.count) { take_texture((struct hall_texture *)s->textures.at + textures_taken); return false; }
    take_shapes(s);
    hall_dancers_take(figures, dancers);
    hall_set_free(s);
    return true;
}

static void release(void *thing)           /* a resource or a program, or NULL */
{
    if (thing) IUnknown_Release((IUnknown *)thing);
}

static void release_pictures(void)
{
    release(made.gathered);
    for (int i = 0; i < GLOW_PICTURES; i++) release(made.glow[i]);
    release(made.shown);
    memset(&made, 0, sizeof made);
}

void hall_draw_free(void)
{
    release_pictures();
    hall_dancers_free();
    hall_list_free(&people);
    free(standing);
    for (int i = 0; i < HALL_KINDS; i++) release(hall.shapes[i]);
    release(hall.first_triangles); release(hall.corners); release(hall.materials_of); release(hall.vertices); release(hall.materials); release(hall.lamps);
    release(programs.trace); release(programs.take); release(programs.smaller); release(programs.larger); release(programs.lay);
}

/* ---- One picture ---- */

static void make_pictures(UINT width, UINT height)
{
    if (made.width == width && made.height == height) return;
    gpu_finish();                          /* the last picture may still be drawn from them */
    release_pictures();
    made.width = width; made.height = height;
    made.gathered = gpu_rays_buffer((size_t)width * height * sizeof(float4));
    for (UINT i = 0; i < GLOW_PICTURES; i++)
        made.glow[i] = gpu_rays_picture(GLOW_NUMBER + (int)i, DXGI_FORMAT_R16G16B16A16_FLOAT, max(width >> (i + 1), 1), max(height >> (i + 1), 1));
    made.shown = gpu_rays_picture(SHOWN_NUMBER, DXGI_FORMAT_R8G8B8A8_UNORM, width, height);
}

static struct hall_frame seen_now(struct camera_values v, struct picture_size picture, struct hall_beat beat)
{
    return (struct hall_frame){
        .eye = v.eye, .right = v.right, .up = v.up, .forward = v.forward, .half_height = 1 / v.upwards, .shape = v.upwards / v.across,
        .haze_density = HAZE_DENSITY, .haze_forward = HAZE_FORWARD, .haze_from = HAZE_FROM, .haze_to = HAZE_TO, .sky = SKY,
        .lamps = lamp_count, .width = (uint)picture.width, .height = (uint)picture.height, .beats = beat.beats,
    };
}

/* All that stands in the hall in this picture. */
static D3D12_GPU_VIRTUAL_ADDRESS put_up(struct hall_beat beat)
{
    const size_t crowd_ends = STAY + STAND_FOR_EACH * people.count;
    hall_crowd_put(&people, beat, hall.shapes, standing + STAY);
    return gpu_rays_around(standing, (UINT)crowd_ends + (UINT)hall_dancers_standing(standing + crowd_ends));
}

static UINT groups(UINT pixels) { return (pixels + GROUP - 1) / GROUP; }

static void trace(ID3D12GraphicsCommandList *list, struct hall_frame frame, const struct camera_values *values, struct hall_beat beat)
{
    frame.seed = seed;
    frame.first_sample = samples;
    frame.samples = min(SAMPLES_A_PICTURE, MOST_SAMPLES - samples);
    D3D12_GPU_VIRTUAL_ADDRESS place;
    memcpy(gpu_for_this_picture(sizeof frame, &place), &frame, sizeof frame);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(list, ROOT_FRAME, place);
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, ROOT_AROUND, put_up(beat));
    const struct { int root; ID3D12Resource *buffer; } reads[] = {
        { ROOT_FIRST_TRIANGLES, hall.first_triangles }, { ROOT_CORNERS, hall.corners }, { ROOT_MATERIALS_OF, hall.materials_of },
        { ROOT_VERTICES, hall.vertices }, { ROOT_MATERIALS, hall.materials }, { ROOT_LAMPS, hall.lamps } };
    for (int i = 0; i < _countof(reads); i++) ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, reads[i].root, ID3D12Resource_GetGPUVirtualAddress(reads[i].buffer));
    hall_dancers_hand_over(list, ROOT_DANCERS, values);
    gpu_rays_run(programs.trace, groups(made.width), groups(made.height));
    samples += frame.samples;
}

static void finish_step(ID3D12GraphicsCommandList *list, ID3D12PipelineState *program, int from, int to)
{
    const struct hall_finish asked = { made.width, made.height, (uint)from, (uint)to, GLOW_PICTURES, 0 };
    const int smaller = to == SHOWN_NUMBER ? 0 : to - GLOW_NUMBER + 1;    /* so many times half as large */
    ID3D12GraphicsCommandList_SetComputeRoot32BitConstants(list, ROOT_FINISH, sizeof asked / 4, &asked, 0);
    gpu_rays_run(program, groups(max(made.width >> smaller, 1)), groups(max(made.height >> smaller, 1)));
}

static void finish(ID3D12GraphicsCommandList *list)
{
    finish_step(list, programs.take, GLOW_NUMBER, GLOW_NUMBER);
    for (int i = 1; i < GLOW_PICTURES; i++) finish_step(list, programs.smaller, GLOW_NUMBER + i - 1, GLOW_NUMBER + i);
    for (int i = GLOW_PICTURES - 1; i > 0; i--) finish_step(list, programs.larger, GLOW_NUMBER + i, GLOW_NUMBER + i - 1);
    finish_step(list, programs.lay, GLOW_NUMBER, SHOWN_NUMBER);
}

void hall_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, const struct hall_who *who, struct picture_size picture, struct area where, struct hall_beat beat)
{
    const struct camera_values values = camera_values(camera, picture);
    const struct hall_frame frame = seen_now(values, picture, beat);
    const bool moved = hall_dancers_changed(who, &values);
    if (!samples || moved || memcmp(&frame, &last, sizeof frame)) {
        last = frame;
        samples = 0;
        seed++;                            /* or a camera that moves would drag the same specks along */
    }
    make_pictures(frame.width, frame.height);
    if (samples < MOST_SAMPLES) {
        gpu_rays_begin();
        if (moved) hall_dancers_place(list, ROOT_DANCERS, who, &values);
        ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(list, ROOT_GATHERED, ID3D12Resource_GetGPUVirtualAddress(made.gathered));
        trace(list, frame, &values, beat);
        finish(list);
        gpu_rays_end();
    }
    gpu_copy_into_window(made.shown, where.left, where.top);
}

void hall_draw_anew(void) { samples = 0; }
unsigned hall_draw_samples(void) { return samples; }
