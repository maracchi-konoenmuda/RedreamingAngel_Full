/* hall_draw.c: has the graphics card draw the hall by rays. Each picture builds on those before it; while nothing changes it adds samples to them, and so becomes clean.
 * In:     the hall as hall_set.c read it, the dancers, the camera, and how far the song has come
 * Out:    its picture in the window
 * Test:   tests/5_play/test_hall.c */
#include "hall_draw.h"
#include "gpu_dlss.h"
#include "gpu_rays.h"
#include "hall_grain.h"
#include "report.h"
#include "trace_cs.h"
#include "hand_cs.h"
#include "reach_cs.h"
#include "take_cs.h"
#include "smaller_cs.h"
#include "larger_cs.h"
#include "lay_cs.h"
#include "pour_cs.h"
#include <math.h>
#include <string.h>

/* The accepted look of the air: dark, with a haze that shows the beams. */
static const float3 SKY = { 0.006f, 0.004f, 0.015f };
static const float HAZE_DENSITY = 0.0028f;    /* of the light, in a metre */
static const float HAZE_FORWARD = 0.35f;
static const float3 HAZE_FROM = { -50, -4, -49 }, HAZE_TO = { 50, 32, 41 };    /* m */

enum { SAMPLES_A_PICTURE = 4 };            /* as many as the accepted design has while it plays */
enum { FOLLOWED_A_PICTURE = 2 };           /* of these; one alone tells too little of what has changed, so that shadows trail behind */
enum { FILM_TAKES = 4 };                   /* times as many of both for a film, which has time */
enum { NUMBERS = 1 << 16 };                /* then they begin again; much larger ones would no longer be spread evenly in a float */
/* What is further from the picture before than this shows something else, and takes nothing from it: another moment of the song, or another place of the camera. */
static const float JUMP_IN_SONG = 0.5f;    /* beats; at 156 a minute a fifth of a second */
static const float JUMP_OF_EYE = 1;        /* m */
static const float JUMP_OF_LOOK = 0.94f;   /* the cosine of 20 degrees */
enum { MOST_SAMPLES = 4096 };              /* then the picture is as clean as the eye can see, and the card may rest */
/* For DLSS, which itself builds on the pictures before. */
enum { SAMPLES_FOR_RAYS = 2, MORE_FOR_RAYS = 10 };   /* for each pixel of the little picture, all of them followed on; with 10 it takes about as long as our own cleaning, 4 to 5 ms at 1920 by 1080 */
enum { GATHERED_UNSEEN = 64 };             /* so many samples are gathered at rest before they take the place of its last picture: with fewer, grain would be seen */
enum { GLOW_PICTURES = 6 };                /* each half as large as the one before, the first half as large as the hall's picture */
enum { GROUP = 8 };                        /* pixels, each way, that a program works on at once: numthreads in the shaders */

/* The numbers under which the programs find them. */
enum { GLOW_NUMBER, SHOWN_NUMBER = GLOW_NUMBER + GLOW_PICTURES, HANDED_NUMBER, ENLARGED_NUMBER = HANDED_NUMBER + HANDED_ALL, TEXTURE_NUMBER };
/* The order of HALL_ROOTS in hall_layout.h. */
enum { ROOT_FRAME, ROOT_FINISH, ROOT_AROUND, ROOT_FIRST_TRIANGLES, ROOT_CORNERS, ROOT_MATERIALS_OF, ROOT_VERTICES, ROOT_MATERIALS, ROOT_LAMPS, ROOT_STOOD, ROOT_PLACED_BEFORE, ROOT_REACH, ROOT_CLEAR, ROOT_GRAINY, ROOT_COLORS, ROOT_WAYS, ROOT_CAME_FROM, ROOT_DANCERS };

static struct { ID3D12PipelineState *reach, *trace, *take, *smaller, *larger, *lay, *hand, *pour; } programs;
static struct { ID3D12Resource *first_triangles, *corners, *materials_of, *vertices, *materials, *lamps, *reach, *shapes[HALL_KINDS]; } hall;
static UINT lamp_count;
static bool reach_found;                   /* hall.reach is filled */
static struct hall_list people;            /* of struct hall_person */
static struct gpu_standing *standing;      /* all that stands in the hall: first what stays where it is, then the crowd, and then the dancers */
enum { STAY = 2 };
static size_t textures_taken;

static struct { ID3D12Resource *glow[GLOW_PICTURES], *shown; UINT width, height; } made;    /* as large as the picture */
static struct hall_frame last;             /* what was seen in the picture before */
static struct hall_stood *stood;           /* and where all but the dancers stood */
static struct counted { UINT samples, numbers; } seen_by_eye, followed;    /* for each pixel; numbers: of the samples that the pictures before had, since the last one that began with nothing: so that one is always the same */
static UINT times_as_many = 1;             /* samples in each picture: 1, or FILM_TAKES */
static bool anew = true;                   /* the next picture takes nothing from the one before */

static struct picture_size cleaned;        /* how large our own cleaning's pictures are */
static enum dlss_way asked_way, last_way;  /* who takes the grain out: as F9 says, and in the picture before */
static unsigned enlarged;                  /* so many pictures DLSS has made since it began anew */
static bool shows_enlarged;                /* its last picture is still seen, while at rest the samples are gathered */
static char why_not[REASON_ROOM];          /* empty, or why DLSS could not be used */

/* ---- Taking the hall over ---- */

static void take_programs(void)
{
    programs.reach = gpu_rays_program(reach_cs, sizeof reach_cs);
    programs.trace = gpu_rays_program(trace_cs, sizeof trace_cs);
    programs.take = gpu_rays_program(take_cs, sizeof take_cs);
    programs.smaller = gpu_rays_program(smaller_cs, sizeof smaller_cs);
    programs.larger = gpu_rays_program(larger_cs, sizeof larger_cs);
    programs.lay = gpu_rays_program(lay_cs, sizeof lay_cs);
    programs.hand = gpu_rays_program(hand_cs, sizeof hand_cs);
    programs.pour = gpu_rays_program(pour_cs, sizeof pour_cs);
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
    if (lamp_count > HALL_MOST_LAMPS) report_stop("The ray-traced stage has more than %d lamps.", HALL_MOST_LAMPS);
    hall.reach = gpu_rays_buffer(((size_t)HALL_CELLS * HALL_REACH_WORDS(lamp_count) + (HALL_MOST_LAMPS + 31) / 32) * sizeof(uint));
    reach_found = false;
    for (int i = 0; i < HALL_KINDS; i++)
        hall.shapes[i] = gpu_rays_shape(&(struct gpu_mesh){ hall.vertices, hall.corners, (UINT)s->vertices.count, sizeof(struct hall_vertex), 3 * s->first_triangles[i], 3 * s->triangles[i] });
    people = s->people;                    /* taken over, and not to be freed with the rest */
    s->people = (struct hall_list){ 0 };
    static const struct matrix WHERE_IT_IS = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } };
    standing = room_for(STAY + STAND_FOR_EACH * people.count + HALL_MOST_DANCERS * HERS_ALL, sizeof *standing);
    stood = room_for(STAY + STAND_FOR_EACH * people.count, sizeof *stood);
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
    for (int i = 0; i < GLOW_PICTURES; i++) release(made.glow[i]);
    release(made.shown);
    memset(&made, 0, sizeof made);
}

void hall_draw_free(void)
{
    release_pictures();
    dlss_stop();
    hall_dancers_free();
    hall_list_free(&people);
    free(standing);
    free(stood);
    hall_grain_stop();
    for (int i = 0; i < HALL_KINDS; i++) release(hall.shapes[i]);
    release(hall.first_triangles); release(hall.corners); release(hall.materials_of); release(hall.vertices); release(hall.materials); release(hall.lamps); release(hall.reach);
    release(programs.reach); release(programs.trace); release(programs.take); release(programs.smaller); release(programs.larger); release(programs.lay); release(programs.hand); release(programs.pour);
}

/* ---- One picture ---- */

static void make_pictures(UINT width, UINT height)
{
    if (made.width == width && made.height == height) return;
    gpu_finish();                          /* the last picture may still be drawn from them */
    release_pictures();
    made.width = width; made.height = height;
    for (UINT i = 0; i < GLOW_PICTURES; i++)
        made.glow[i] = gpu_rays_picture(GLOW_NUMBER + (int)i, DXGI_FORMAT_R16G16B16A16_FLOAT, max(width >> (i + 1), 1), max(height >> (i + 1), 1));
    made.shown = gpu_rays_picture(SHOWN_NUMBER, DXGI_FORMAT_R8G8B8A8_UNORM, width, height);
}

/* Our own cleaning works on so large a picture from now on. */
static void clean_at(UINT width, UINT height)
{
    if ((UINT)cleaned.width == width && (UINT)cleaned.height == height) return;
    gpu_finish();
    hall_grain_size(width, height);
    cleaned = (struct picture_size){ (int)width, (int)height };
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
static D3D12_GPU_VIRTUAL_ADDRESS put_up(ID3D12GraphicsCommandList *list, struct hall_beat beat)
{
    const size_t crowd_ends = STAY + STAND_FOR_EACH * people.count;
    D3D12_GPU_VIRTUAL_ADDRESS before;
    memcpy(gpu_for_this_picture(crowd_ends * sizeof *stood, &before), stood, crowd_ends * sizeof *stood);
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, ROOT_STOOD, before);
    hall_crowd_put(&people, beat, hall.shapes, standing + STAY);
    _Static_assert(sizeof *stood == sizeof standing->at, "a matrix is three rows of four");
    for (size_t i = 0; i < crowd_ends; i++) memcpy(&stood[i], &standing[i].at, sizeof *stood);
    const UINT count = (UINT)crowd_ends + (UINT)hall_dancers_standing(standing + crowd_ends);
    return gpu_rays_around(standing, count, count);
}

/* Once, in the first picture: up to some 400 million rays, but only a hundredth of a second. The crowd and the dancers are not there, as they move. */
static void find_reach(ID3D12GraphicsCommandList *list)
{
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, ROOT_AROUND, gpu_rays_around(standing, STAY, STAY + STAND_FOR_EACH * (UINT)people.count + HALL_MOST_DANCERS * HERS_ALL));
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, ROOT_LAMPS, ID3D12Resource_GetGPUVirtualAddress(hall.lamps));
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(list, ROOT_CLEAR, ID3D12Resource_GetGPUVirtualAddress(hall.reach));
    gpu_rays_run(programs.reach, HALL_CELLS_ACROSS * HALL_CELLS_UP, HALL_CELLS_ACROSS);
    gpu_rays_written(hall.reach);
    reach_found = true;
}

static UINT groups(UINT pixels) { return (pixels + GROUP - 1) / GROUP; }

/* Which samples each pixel gets. */
static struct hall_frame counted_on(struct hall_frame frame, UINT samples, UINT followed_on)
{
    frame.numbers_from = seen_by_eye.numbers;
    frame.first_sample = seen_by_eye.samples;
    frame.samples = min(times_as_many * samples, MOST_SAMPLES - seen_by_eye.samples);
    frame.followed_from = followed.numbers;
    frame.first_followed = followed.samples;
    frame.followed = min(frame.samples, times_as_many * followed_on);
    return frame;
}

static void trace(ID3D12GraphicsCommandList *list, ID3D12PipelineState *program, struct hall_frame frame, const struct camera_values *values, struct hall_beat beat)
{
    D3D12_GPU_VIRTUAL_ADDRESS place;
    memcpy(gpu_for_this_picture(sizeof frame, &place), &frame, sizeof frame);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(list, ROOT_FRAME, place);
    if (!reach_found) find_reach(list);
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, ROOT_AROUND, put_up(list, beat));
    const struct { int root; ID3D12Resource *buffer; } reads[] = {
        { ROOT_FIRST_TRIANGLES, hall.first_triangles }, { ROOT_CORNERS, hall.corners }, { ROOT_MATERIALS_OF, hall.materials_of },
        { ROOT_VERTICES, hall.vertices }, { ROOT_MATERIALS, hall.materials }, { ROOT_LAMPS, hall.lamps }, { ROOT_REACH, hall.reach } };
    static const struct { int root; enum light_buffer which; } WRITES[] = {
        { ROOT_CLEAR, LIGHT_CLEAR }, { ROOT_GRAINY, LIGHT_GRAINY }, { ROOT_COLORS, LIGHT_COLORS }, { ROOT_WAYS, LIGHT_WAYS }, { ROOT_CAME_FROM, LIGHT_CAME_FROM } };
    for (int i = 0; i < _countof(reads); i++) ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, reads[i].root, ID3D12Resource_GetGPUVirtualAddress(reads[i].buffer));
    for (int i = 0; i < _countof(WRITES); i++) ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(list, WRITES[i].root, hall_grain_buffer(WRITES[i].which));
    ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(list, ROOT_PLACED_BEFORE, hall_dancers_before());
    hall_dancers_hand_over(list, ROOT_DANCERS, values);
    gpu_rays_run(program, groups(frame.width), groups(frame.height));
    seen_by_eye.samples += frame.samples;
    followed.samples += frame.followed;
}

static void run_finish(ID3D12GraphicsCommandList *list, ID3D12PipelineState *program, struct hall_finish asked, UINT width, UINT height)
{
    ID3D12GraphicsCommandList_SetComputeRoot32BitConstants(list, ROOT_FINISH, sizeof asked / 4, &asked, 0);
    gpu_rays_run(program, groups(width), groups(height));
}

static void finish_step(ID3D12GraphicsCommandList *list, ID3D12PipelineState *program, int from, int to, int light)
{
    const int smaller = to == SHOWN_NUMBER ? 0 : to - GLOW_NUMBER + 1;    /* so many times half as large */
    run_finish(list, program, (struct hall_finish){ made.width, made.height, (uint)from, (uint)to, GLOW_PICTURES, (uint)light }, max(made.width >> smaller, 1), max(made.height >> smaller, 1));
}

/* light: the number of the picture that holds it, or 0 for what our own cleaning has made. */
static void finish(ID3D12GraphicsCommandList *list, int light)
{
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(list, ROOT_CLEAR, hall_grain_buffer(LIGHT_CLEANED));
    finish_step(list, programs.take, GLOW_NUMBER, GLOW_NUMBER, light);
    for (int i = 1; i < GLOW_PICTURES; i++) finish_step(list, programs.smaller, GLOW_NUMBER + i - 1, GLOW_NUMBER + i, light);
    for (int i = GLOW_PICTURES - 1; i > 0; i--) finish_step(list, programs.larger, GLOW_NUMBER + i, GLOW_NUMBER + i - 1, light);
    finish_step(list, programs.lay, GLOW_NUMBER, SHOWN_NUMBER, light);
}

static bool jumped(const struct hall_frame *now, const struct hall_frame *before)
{
    const float3 a = now->eye, b = before->eye, f = now->forward, g = before->forward;
    return fabsf(now->beats - before->beats) >= JUMP_IN_SONG || hypotf(hypotf(a.x - b.x, a.y - b.y), a.z - b.z) >= JUMP_OF_EYE || f.x * g.x + f.y * g.y + f.z * g.z <= JUMP_OF_LOOK;
}

static enum light_film film_of(const struct hall_frame *frame, enum hall_dancers_since since)
{
    if (anew || since == DANCERS_CHANGED || frame->width != last.width || frame->height != last.height || jumped(frame, &last)) return LIGHT_BEGINS;
    return since == DANCERS_THE_SAME && !memcmp(frame, &last, sizeof *frame) ? LIGHT_RESTS : LIGHT_GOES_ON;
}

static struct hall_frame with_before(struct hall_frame frame)
{
    frame.eye_before = last.eye; frame.half_height_before = last.half_height;
    frame.right_before = last.right; frame.shape_before = last.shape;
    frame.up_before = last.up;
    frame.forward_before = last.forward;
    return frame;
}

static void go_on(struct counted *c, enum light_film film) { *c = (struct counted){ .numbers = film == LIGHT_BEGINS ? 0 : (c->numbers + c->samples) % NUMBERS }; }

/* What a picture is made of, from whoever takes its grain out. */
struct wanted { ID3D12GraphicsCommandList *list; struct hall_frame frame; const struct camera_values *values; struct hall_beat beat; enum light_film film; };

static void clean(const struct wanted *w)
{
    clean_at(made.width, made.height);
    trace(w->list, programs.trace, counted_on(w->frame, SAMPLES_A_PICTURE, w->film == LIGHT_RESTS ? SAMPLES_A_PICTURE : FOLLOWED_A_PICTURE), w->values, w->beat);
    gpu_part_ends("rays");
    hall_grain_take_out(w->film, seen_by_eye.samples, followed.samples);
    gpu_part_ends("grain");
    if (shows_enlarged && seen_by_eye.samples < GATHERED_UNSEEN) return;
    shows_enlarged = false;
    finish(w->list, 0);
}

/* dlss_ready came before. If it fails now, the picture before stays for this once. */
static void enlarge(const struct wanted *w)
{
    const struct dlss_size size = dlss_size();
    const bool begins = w->film == LIGHT_BEGINS, cleans = dlss_cleans(asked_way);
    enlarged = begins ? 0 : enlarged + 1;
    const float2 aside = dlss_aside(enlarged);
    const UINT for_rays = asked_way == DLSS_RAYS_MORE ? MORE_FOR_RAYS : SAMPLES_FOR_RAYS;
    struct hall_frame little = w->frame;
    little.finer = log2f((float)size.height / (float)little.height);    /* textures as sharp as the large picture shows them */
    little.width = size.width; little.height = size.height;
    little.handed = HANDED_NUMBER; little.cleaned_first = !cleans;
    little.aside_x = aside.x; little.aside_y = aside.y;
    if (!cleans || !cleaned.width) clean_at(size.width, size.height);
    trace(w->list, programs.hand, cleans ? counted_on(little, for_rays, for_rays) : counted_on(little, FOLLOWED_A_PICTURE, FOLLOWED_A_PICTURE), w->values, w->beat);
    gpu_part_ends("rays");
    if (!cleans) {
        hall_grain_take_out(w->film, seen_by_eye.samples, followed.samples);
        ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(w->list, ROOT_CLEAR, hall_grain_buffer(LIGHT_CLEANED));
        run_finish(w->list, programs.pour, (struct hall_finish){ .width = size.width, .height = size.height, .to = HANDED_NUMBER + HANDED_LIGHT }, size.width, size.height);
        gpu_part_ends("grain");
    }
    shows_enlarged = true;
    if (!dlss_enlarge(w->list, aside, begins, why_not)) { asked_way = DLSS_NOT; return; }
    gpu_part_ends("dlss");
    finish(w->list, ENLARGED_NUMBER);
}

void hall_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, const struct hall_who *who, struct picture_size picture, struct area where, struct hall_beat beat)
{
    const struct camera_values values = camera_values(camera, picture);
    const struct hall_frame frame = seen_now(values, picture, beat);
    const enum hall_dancers_since since = hall_dancers_since_last(who, &values);
    enum light_film film = film_of(&frame, since);
    const bool rests = film == LIGHT_RESTS;
    make_pictures(frame.width, frame.height);
    if (!rests || seen_by_eye.samples < MOST_SAMPLES) {
        gpu_rays_begin();
        if (!rests && asked_way != DLSS_NOT && !dlss_ready(list, asked_way, made.width, made.height, HANDED_NUMBER, why_not)) asked_way = DLSS_NOT;
        const enum dlss_way way = rests ? DLSS_NOT : asked_way;    /* at rest our own gathering is the cleanest there is */
        const bool from_elsewhere = film == LIGHT_BEGINS;
        if (way != last_way) film = LIGHT_BEGINS;    /* what is remembered is another's */
        if (film != LIGHT_RESTS) {
            go_on(&seen_by_eye, film);
            go_on(&followed, film);
        }
        if (since != DANCERS_THE_SAME) hall_dancers_place(list, ROOT_DANCERS, who, &values, from_elsewhere);
        gpu_part_ends("dancers");
        const struct wanted wanted = { list, with_before(frame), &values, beat, film };
        if (way == DLSS_NOT) { if (!rests) shows_enlarged = false; clean(&wanted); }
        else enlarge(&wanted);
        gpu_rays_end();
        gpu_part_ends("glow");
        last_way = way;
    }
    last = frame;
    anew = false;
    gpu_copy_into_window(made.shown, where.left, where.top);
}

void hall_draw_anew(void) { anew = true; }
void hall_draw_for_film(bool is) { times_as_many = is ? FILM_TAKES : 1; }
unsigned hall_draw_samples(void) { return seen_by_eye.samples; }

void hall_draw_clean_by(enum dlss_way way) { asked_way = way; why_not[0] = 0; }
enum dlss_way hall_draw_cleaned_by(void) { return asked_way; }
const char *hall_draw_why_no_dlss(void) { return why_not; }
