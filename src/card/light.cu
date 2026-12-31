/* light.cu: takes the grain out of the light of the ray-traced stage, by the pictures before and by the pixels around.
 * In:     Direct3D's buffers and its fence (light_asks.h)
 * Out:    the picture without grain, in another of these buffers
 * Test:   tests/5_play/test_hall_motion.c
 *
 * Both work in the same memory, one after the other. The fence keeps the order, on the card itself.
 *
 * First each pixel looks up where that which it shows was in the picture before, and takes its light along from there. What was seen there is brought within what is seen
 * around the pixel now, so that a shadow or a light that has gone on leaves no trail. Then the grainy light is evened out over the neighbors: three rounds, each looking twice as far as the
 * one before (Dammertz and others 2010, "Edge-Avoiding A-Trous Wavelet Transform"). A neighbor counts the less, the more its color, the way it faces or how far away it is differ,
 * none of which has grain; and the more its light differs than its own grain explains. */
#include "light.h"
#include "kept_room.h"
#include <cuda_fp16.h>
#include <string.h>

/* How many pictures are averaged. Few for what moves by itself, or it turns soft; more for what only the camera moves; most for what stands still, and for all grainy light. */
#define MOST_PICTURES 32.0f
#define MOST_WHEN_SEEN_FROM_ELSEWHERE 6.0f
#define AS_FAR 0.04f                   /* the same thing is as far away as before but for this part, and 2 cm */
#define SPREAD_KEPT 1.25f              /* standard deviations of the grainy light around: so far off may be what comes from before */
/* A shadow or a beam that has gone on: then the mean of the pixels around is another than it was, by more than chance explains. In standard errors of that mean: so far off is chance, and so far off
 * is a change, after which nothing counts of what was. */
#define OFF_BY_CHANCE 2.0f
#define OFF_BY_CHANGE 6.0f
#define FILM_GONE_AFTER 256.0f         /* samples of a picture at rest: then nothing of the pictures before is left in it */
#define LEFT_ALONE_AFTER 1024.0f       /* and then nothing is evened out any more: it is the mean of its samples */
#define KNOWS_ITS_GRAIN 8.0f           /* samples: with fewer a pixel cannot tell how grainy it is, and goes by those around it */
#define ROUNDS 3

__device__ __forceinline__ float4 operator+(float4 a, float4 b) { return make_float4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); }
__device__ __forceinline__ float4 operator-(float4 a, float4 b) { return make_float4(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w); }
__device__ __forceinline__ float4 operator*(float4 a, float b) { return make_float4(a.x * b, a.y * b, a.z * b, a.w * b); }
__device__ __forceinline__ float4 squared(float4 a) { return make_float4(a.x * a.x, a.y * a.y, a.z * a.z, a.w * a.w); }
__device__ __forceinline__ float4 rooted(float4 a) { return make_float4(sqrtf(fmaxf(a.x, 0)), sqrtf(fmaxf(a.y, 0)), sqrtf(fmaxf(a.z, 0)), sqrtf(fmaxf(a.w, 0))); }
__device__ __forceinline__ float4 lower(float4 a, float4 b) { return make_float4(fminf(a.x, b.x), fminf(a.y, b.y), fminf(a.z, b.z), fminf(a.w, b.w)); }
__device__ __forceinline__ float4 higher(float4 a, float4 b) { return make_float4(fmaxf(a.x, b.x), fmaxf(a.y, b.y), fmaxf(a.z, b.z), fmaxf(a.w, b.w)); }
__device__ __forceinline__ float bright(float4 a) { return 0.2126f * a.x + 0.7152f * a.y + 0.0722f * a.z; }
__host__ __device__ __forceinline__ float share_of(float x) { return fminf(fmaxf(x, 0), 1); }
/* Between pixels by Catmull and Rom's cubic: edges stay sharp however often a picture is moved. */
__device__ __forceinline__ float cubic(float x)
{
    x = fabsf(x);
    return x < 1 ? (1.5f * x - 2.5f) * x * x + 1 : x < 2 ? ((-0.5f * x + 2.5f) * x - 4) * x + 2 : 0;
}

struct extent { int wide, high; __device__ __forceinline__ bool holds(int x, int y) const { return x >= 0 && y >= 0 && x < wide && y < high; } };
/* What the pictures so far came to. w of clear: how far away, m, below 0 where something that moves by itself was seen, or just beside it. samples: how many are in each of the two, the clear light first. */
struct film { float4 *clear, *grainy; float2 *samples; };
struct light { const float4 *clear, *grainy, *colors, *ways, *came_from; };

/* ---- What the pictures before saw ---- */

/* The nearest thing in the pixel or beside it says where to look: so the edge of whoever moves goes along with her, and does not stay behind on the floor. */
__device__ __forceinline__ float4 came_from(const struct light &l, extent s, int x, int y)
{
    float4 best = l.came_from[y * s.wide + x];
    best.x -= x; best.y -= y;
    for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) {
        if (!s.holds(x + i, y + j)) continue;
        const float4 m = l.came_from[(y + j) * s.wide + x + i];
        if (fabsf(m.w) < fabsf(best.w)) best = make_float4(m.x - (x + i), m.y - (y + j), m.z, m.w);
    }
    best.x += x; best.y += y;
    return best;
}

/* The most pictures that are averaged where something moves by itself: two with four samples in each, five with one. */
__device__ __forceinline__ float most_when_it_moves(float samples) { return 1 + 4 / samples; }

/* What lies around a pixel, now and where it was. */
struct around {
    float4 low, high;                      /* of the clear light */
    float4 mean, spread, mean_before;      /* of the grainy light; spread: its standard deviation */
    float nearest, farthest, nearest_before, farthest_before;    /* m; now: how far away these things were then */
    float count;
};

__device__ __forceinline__ struct around look_around(const struct light &now, const struct film &was, extent s, int x, int y, int bx, int by, bool moves)
{
    const float4 none = make_float4(0, 0, 0, 0), own = now.clear[y * s.wide + x];
    struct around a = { own, own, none, none, none, 1e9f, 0, 1e9f, 0, 0 };
    float4 squares = none;
    int before = 0;
    for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) {
        if (!s.holds(x + i, y + j)) continue;
        const int p = (y + j) * s.wide + x + i, then = (by + j) * s.wide + bx + i;
        const bool beside = abs(i) <= 1 && abs(j) <= 1, seen_then = s.holds(bx + i, by + j);
        a.mean = a.mean + now.grainy[p]; squares = squares + squared(now.grainy[p]); a.count++;
        if (seen_then) { a.mean_before = a.mean_before + was.grainy[then]; before++; }
        /* A thin line far away is hit by few samples only: where nothing moves by itself it is looked for a little further away. */
        if (beside || !moves) { a.low = lower(a.low, now.clear[p]); a.high = higher(a.high, now.clear[p]); }
        if (!beside) continue;
        a.nearest = fminf(a.nearest, now.came_from[p].z); a.farthest = fmaxf(a.farthest, now.came_from[p].z);
        if (!seen_then) continue;
        const float far_then = fabsf(was.clear[then].w);
        a.nearest_before = fminf(a.nearest_before, far_then); a.farthest_before = fmaxf(a.farthest_before, far_then);
    }
    a.mean = a.mean * (1 / a.count);
    a.spread = rooted(squares * (1 / a.count) - squared(a.mean));
    a.mean_before = a.mean_before * (1.0f / before);    /* the pixel itself is one of them */
    return a;
}

/* What the pictures before saw at a place between pixels. samples: how many are in each of the two, the clear light first. */
struct seen { float4 clear, grainy; float2 samples; };

/* False: there was nothing to be seen. */
__device__ __forceinline__ bool look_there(const struct film &was, extent s, float mx, float my, struct seen *there)
{
    struct seen sum = {};
    float all = 0, all_grainy = 0;
    const int left = (int)floorf(mx), top = (int)floorf(my);
    for (int j = -1; j <= 2; j++) for (int i = -1; i <= 2; i++) {
        if (!s.holds(left + i, top + j)) continue;
        const int p = (top + j) * s.wide + left + i;
        const float dx = mx - (left + i), dy = my - (top + j), k = cubic(dx) * cubic(dy), l = fmaxf(0, 1 - fabsf(dx)) * fmaxf(0, 1 - fabsf(dy));
        sum.clear = sum.clear + was.clear[p] * k;
        all += k;
        if (l <= 0) continue;
        sum.grainy = sum.grainy + was.grainy[p] * l;
        sum.samples.x += was.samples[p].x * l; sum.samples.y += was.samples[p].y * l;
        all_grainy += l;
    }
    if (all < 0.1f || all_grainy < 0.1f) return false;
    *there = { sum.clear * (1 / all), sum.grainy * (1 / all_grainy), make_float2(sum.samples.x / all_grainy, sum.samples.y / all_grainy) };
    return true;
}

/* From 0 to 1: how much of the grainy light of before still holds. As much as the grain of now or that of before explains is chance: where light is rare, the few samples of now may well have missed it. */
__device__ __forceinline__ float still_holds(const struct around &a, float spread_before)
{
    const float4 off = a.mean - a.mean_before;
    const float by_chance = (fmaxf(bright(a.spread), spread_before) + 1e-4f) / sqrtf(a.count);
    return 1 - share_of((fmaxf(fabsf(off.x), fmaxf(fabsf(off.y), fabsf(off.z))) / by_chance - OFF_BY_CHANCE) / (OFF_BY_CHANGE - OFF_BY_CHANCE));
}

/* One pixel's light from the pictures before, brought within what is seen around it now. False: they did not see it. */
__device__ __forceinline__ bool from_before(const struct light &now, const struct film &was, extent s, int x, int y, float4 m, float samples, float followed, struct seen *there)
{
    const int bx = (int)floorf(m.x + 0.5f), by = (int)floorf(m.y + 0.5f);
    const bool moves = m.w < 0, still = !moves && fabsf(m.x - x) < 0.01f && fabsf(m.y - y) < 0.01f;
    if (!s.holds(bx, by) || (was.clear[by * s.wide + bx].w < 0) != moves) return false;    /* something that moves has just come or gone */
    const struct around a = look_around(now, was, s, x, y, bx, by, moves);
    const int at = y * s.wide + x;
    if (still) *there = { was.clear[at], was.grainy[at], was.samples[at] };    /* what does not move is where it was, if the camera stands still */
    else {
        const bool same_distance = a.farthest_before > a.nearest * (1 - AS_FAR) - 0.02f && a.nearest_before < a.farthest * (1 + AS_FAR) + 0.02f;
        if (!same_distance || !look_there(was, s, m.x, m.y, there)) return false;
        there->clear = lower(higher(there->clear, a.low), a.high);
    }
    /* How much the few samples of one picture were apart before; they may by chance have missed now what is there but rare, as a beam in the haze, so that much more may be kept. */
    const float spread_before = sqrtf(fmaxf(a.mean_before.w - bright(a.mean_before) * bright(a.mean_before), 0) / followed), by_chance = OFF_BY_CHANCE * spread_before / sqrtf(a.count), squares = there->grainy.w;
    const float4 kept = a.spread * SPREAD_KEPT + make_float4(by_chance, by_chance, by_chance, 0);
    there->grainy = lower(higher(there->grainy, a.mean - kept), a.mean + kept);
    there->grainy.w = squares;
    there->samples.x = fminf(there->samples.x, samples * ((still ? MOST_PICTURES : moves ? most_when_it_moves(samples) : MOST_WHEN_SEEN_FROM_ELSEWHERE) - 1));
    there->samples.y = fminf(there->samples.y * still_holds(a, spread_before), followed * (MOST_PICTURES - 1));
    return true;
}

__global__ void remember(extent s, float samples, float followed, bool begins, struct light now, struct film was, struct film to)
{
    const int x = blockIdx.x * blockDim.x + threadIdx.x, y = blockIdx.y * blockDim.y + threadIdx.y;
    if (x >= s.wide || y >= s.high) return;
    const int at = y * s.wide + x;
    const float4 m = came_from(now, s, x, y);
    struct seen there;
    if (begins || !from_before(now, was, s, x, y, m, samples, followed, &there)) there = {};
    const float2 all = make_float2(there.samples.x + samples, there.samples.y + followed);
    float4 clear = there.clear * (there.samples.x / all.x) + now.clear[at] * (samples / all.x);
    clear.w = copysignf(now.came_from[at].w, m.w);
    to.clear[at] = clear;
    to.grainy[at] = there.grainy * (there.samples.y / all.y) + now.grainy[at] * (followed / all.y);
    to.samples[at] = all;
}

/* At rest the film so far gives way, little by little, to the samples of this one picture. */
__global__ void rest(int count, float samples, float followed, struct light now, struct film was, struct film to)
{
    const int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= count) return;
    const float left = fmaxf(0, 1 - samples / FILM_GONE_AFTER);
    const float2 all = make_float2(samples + was.samples[i].x * left, followed + was.samples[i].y * left);
    const float part_clear = samples / all.x, part = followed / all.y;
    float4 clear = was.clear[i] * (1 - part_clear) + now.clear[i] * part_clear;
    clear.w = was.clear[i].w;
    to.clear[i] = clear;
    to.grainy[i] = was.grainy[i] * (1 - part) + now.grainy[i] * part;
    to.samples[i] = all;
}

/* ---- What the pixels around say ---- */

/* What goes from round to round, in half floats: that is as much as anybody sees, and most of the time of a round goes into fetching it. w: how far the mean of a pixel's samples may be off. */
struct alignas(8) halves { half2 xy, zw; };
__device__ __forceinline__ halves in_half(float4 a) { return { __float22half2_rn(make_float2(a.x, a.y)), __float22half2_rn(make_float2(a.z, a.w)) }; }
__device__ __forceinline__ float4 in_full(halves a) { const float2 b = __half22float2(a.xy), c = __half22float2(a.zw); return make_float4(b.x, b.y, c.x, c.y); }
__device__ __forceinline__ float square_apart(half2 a, half2 b) { const float2 one = __half22float2(a), other = __half22float2(b); return (one.x - other.x) * (one.x - other.x) + (one.y - other.y) * (one.y - other.y); }

/* What tells neighbors apart, each number as large as it counts: color and whether it is a dancer; which way it faces, and how far away, m. */
struct alignas(16) guide { half2 red_green, blue_hers, way_xy, way_z_far; };
#define COLORS_COUNT 20.0f             /* the square root of 400: neighbors that are 0.05 of a color apart count e times less */
#define WAYS_COUNT 5.477f              /* of 30: so do those that face 10 degrees apart */
/* Light and distance count beside these, in the same measure: neighbors that are 1 apart count e times less. */
#define GRAIN_APART 4.0f               /* light: 1 is so many times as much as chance puts the pixel off */
#define LEAST_GRAIN 1e-4f              /* and this much more, or where there is no grain the least change would part neighbors */
#define DISTANCE_APART 0.02f           /* 1 is this part of the distance to the eye, times the step of the round: a floor seen from the side goes away so fast */
#define NEAREST 0.1f                   /* m; what is nearer counts as there */
#define LEAST_DISTANCE_APART 1e-3f     /* m; and this much more */
#define MOST_BY_DISTANCE 8.0f          /* what is further apart counts as so many, */
#define DISTANCE_COUNTS 0.5f           /* and each of them this much */
#define E_AS_POWER_OF_2 1.442695f      /* e is 2 to this: the card has a power of 2 of its own */

__global__ void begin_evening(extent s, struct light now, struct film film, halves *to, struct guide *guides)
{
    const int x = blockIdx.x * blockDim.x + threadIdx.x, y = blockIdx.y * blockDim.y + threadIdx.y;
    if (x >= s.wide || y >= s.high) return;
    const int at = y * s.wide + x;
    const float4 a = now.colors[at], n = now.ways[at];
    const halves color = in_half(make_float4(share_of(a.x), share_of(a.y), share_of(a.z), share_of(a.w)) * COLORS_COUNT), way = in_half(make_float4(n.x * WAYS_COUNT, n.y * WAYS_COUNT, n.z * WAYS_COUNT, n.w));
    guides[at] = { color.xy, color.zw, way.xy, way.zw };

    float own_sum = 0, lights = 0, squares = 0;
    int around = 0;
    for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) {
        if (!s.holds(x + i, y + j)) continue;
        const float4 c = film.grainy[(y + j) * s.wide + x + i];
        const float l = bright(c);
        own_sum += fmaxf(0, c.w - l * l); lights += l; squares += c.w; around++;
    }
    float4 c = film.grainy[at];
    const float each = fmaxf(film.samples[at].y, 1);
    const float by_samples = own_sum / around, by_neighbors = fmaxf(0, squares / around - lights / around * (lights / around));
    c.w = sqrtf(fmaxf((by_neighbors + (by_samples - by_neighbors) * share_of(each / KNOWS_ITS_GRAIN)) / each, 0));
    to[at] = in_half(c);
}

__global__ void even_out(extent s, int step, const halves *from, const struct guide *guides, halves *to)
{
    const int x = blockIdx.x * blockDim.x + threadIdx.x, y = blockIdx.y * blockDim.y + threadIdx.y;
    if (x >= s.wide || y >= s.high) return;
    static const float KERNEL[3] = { 0.375f, 0.25f, 0.0625f };
    const int at = y * s.wide + x;
    const float4 c = in_full(from[at]);
    const struct guide g = guides[at];
    const float2 g_last = __half22float2(g.way_z_far);
    const float l = bright(c), by_grain = 1 / (GRAIN_APART * c.w + LEAST_GRAIN), by_distance = 1 / (DISTANCE_APART * fmaxf(g_last.y, NEAREST) * step + LEAST_DISTANCE_APART);
    float4 sum = make_float4(0, 0, 0, 0);
    float all = 0;
    for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) {
        const int px = x + i * step, py = y + j * step;
        if (!s.holds(px, py)) continue;
        const int p = py * s.wide + px;
        const float4 q = in_full(from[p]);
        const struct guide b = guides[p];
        const float2 b_last = __half22float2(b.way_z_far);
        const float apart = square_apart(g.red_green, b.red_green) + square_apart(g.blue_hers, b.blue_hers) + square_apart(g.way_xy, b.way_xy) + (g_last.x - b_last.x) * (g_last.x - b_last.x)
                          + fminf(fabsf(g_last.y - b_last.y) * by_distance, MOST_BY_DISTANCE) * DISTANCE_COUNTS + fabsf(l - bright(q)) * by_grain;
        const float k = KERNEL[abs(i)] * KERNEL[abs(j)] * exp2f(-E_AS_POWER_OF_2 * apart);
        sum.x += q.x * k; sum.y += q.y * k; sum.z += q.z * k; sum.w += q.w * q.w * k * k;
        all += k;
    }
    to[at] = in_half(make_float4(sum.x / all, sum.y / all, sum.z / all, sqrtf(sum.w) / all));
}

/* At an edge a pixel is like none around it, and nothing evens it out. But it never is darker or brighter than all of them, once these are clean. */
__device__ __forceinline__ float4 as_around(extent s, int x, int y, const halves *light)
{
    float4 low = make_float4(1e9f, 1e9f, 1e9f, 0), high = make_float4(0, 0, 0, 0);
    for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) if ((i || j) && s.holds(x + i, y + j)) {
        const float4 q = in_full(light[(y + j) * s.wide + x + i]);
        low = lower(low, q); high = higher(high, q);
    }
    return lower(higher(in_full(light[y * s.wide + x]), low), high);
}

/* evened: how much of the evened light there is; the rest is as it was gathered. */
__global__ void put_together(extent s, float evened, const halves *light, struct film film, float4 *to)
{
    const int x = blockIdx.x * blockDim.x + threadIdx.x, y = blockIdx.y * blockDim.y + threadIdx.y;
    if (x >= s.wide || y >= s.high) return;
    const int i = y * s.wide + x;
    const float4 a = film.grainy[i], c = film.clear[i];
    const float4 b = evened > 0 ? a * (1 - evened) + as_around(s, x, y, light) * evened : a;
    to[i] = make_float4(b.x + c.x, b.y + c.y, b.z + c.z, 1);
}

/* ---- What C calls ---- */

static int device;
static cudaStream_t stream;            /* our own: whatever else is asked of the card meanwhile does not wait for this, nor this for it */
static cudaExternalSemaphore_t fence;
static struct { cudaExternalMemory_t memory; void *at; } shared[LIGHT_BUFFERS];
static struct extent size;
static kept_room<float4, ON_CARD> clears[2], grainies[2];
static kept_room<halves, ON_CARD> passes[2];
static kept_room<float2, ON_CARD> counts[2];
static kept_room<struct guide, ON_CARD> guides;
static int latest;                     /* which of the two films is that of the picture before */
static bool rested;                    /* the other one is newer: what came of it at rest */

bool light_begin(const void *luid, void *handle)
{
    int count = 0;
    if (failed(cudaGetDeviceCount(&count))) return false;
    for (device = 0; device < count; device++) {
        cudaDeviceProp about;
        if (failed(cudaGetDeviceProperties(&about, device))) return false;
        if (!memcmp(about.luid, luid, sizeof about.luid)) break;
    }
    if (device == count) { failed(cudaErrorInvalidDevice); return false; }
    cudaExternalSemaphoreHandleDesc about;
    memset(&about, 0, sizeof about);
    about.type = cudaExternalSemaphoreHandleTypeD3D12Fence;
    about.handle.win32.handle = handle;
    cudaGetLastError();                /* light_clean asks for it, and an error of an earlier try is none of this one */
    if (!failed(cudaSetDevice(device)) && !failed(cudaStreamCreateWithFlags(&stream, cudaStreamNonBlocking)) && !failed(cudaImportExternalSemaphore(&fence, &about))) return true;
    light_end();
    return false;
}

static void let_go(void)
{
    for (int i = 0; i < LIGHT_BUFFERS; i++) {
        if (shared[i].at) cudaFree(shared[i].at);
        if (shared[i].memory) cudaDestroyExternalMemory(shared[i].memory);
        shared[i] = {};
    }
}

bool light_room(int wide, int high, void *const handles[LIGHT_BUFFERS])
{
    let_go();
    size = { wide, high };
    const size_t pixels = (size_t)wide * high;
    for (int i = 0; i < LIGHT_BUFFERS; i++) {
        cudaExternalMemoryHandleDesc about;
        memset(&about, 0, sizeof about);
        about.type = cudaExternalMemoryHandleTypeD3D12Resource;
        about.handle.win32.handle = handles[i];
        about.size = pixels * sizeof(float4);
        about.flags = cudaExternalMemoryDedicated;    /* as CUDA's guide asks for a resource of Direct3D */
        cudaExternalMemoryBufferDesc whole;
        memset(&whole, 0, sizeof whole);
        whole.size = about.size;
        if (failed(cudaImportExternalMemory(&shared[i].memory, &about)) || failed(cudaExternalMemoryGetMappedBuffer(&shared[i].at, shared[i].memory, &whole))) return false;
    }
    for (int i = 0; i < 2; i++) if (!clears[i].for_so_many(pixels) || !grainies[i].for_so_many(pixels) || !passes[i].for_so_many(pixels) || !counts[i].for_so_many(pixels)) return false;
    return guides.for_so_many(pixels);
}

static struct film film_of(int which) { return { clears[which].at, grainies[which].at, counts[which].at }; }

static void clean(const struct light_asked *asked)
{
    const dim3 block(16, 16), blocks((size.wide + 15) / 16, (size.high + 15) / 16);
    const int pixels = size.wide * size.high;
    const float samples = (float)asked->samples, followed = (float)asked->followed;
    const struct light now = { (float4 *)shared[LIGHT_CLEAR].at, (float4 *)shared[LIGHT_GRAINY].at, (float4 *)shared[LIGHT_COLORS].at, (float4 *)shared[LIGHT_WAYS].at, (float4 *)shared[LIGHT_CAME_FROM].at };
    if (asked->film != LIGHT_RESTS && rested) { latest = !latest; rested = false; }
    const int to = !latest;
    if (asked->film == LIGHT_RESTS) {
        rest<<<teams_for(pixels), THREADS, 0, stream>>>(pixels, samples, followed, now, film_of(latest), film_of(to));
        rested = true;
    } else {
        remember<<<blocks, block, 0, stream>>>(size, samples, followed, asked->film == LIGHT_BEGINS, now, film_of(latest), film_of(to));
        latest = to;
    }
    const struct film film = film_of(to);
    const float evened = 1 - share_of((samples - FILM_GONE_AFTER) / (LEFT_ALONE_AFTER - FILM_GONE_AFTER));
    if (evened > 0) {
        begin_evening<<<blocks, block, 0, stream>>>(size, now, film, passes[0].at, guides.at);
        for (int i = 0; i < ROUNDS; i++) even_out<<<blocks, block, 0, stream>>>(size, 1 << i, passes[i & 1].at, guides.at, passes[~i & 1].at);
    }
    put_together<<<blocks, block, 0, stream>>>(size, evened, passes[ROUNDS & 1].at, film, (float4 *)shared[LIGHT_CLEANED].at);
}

bool light_clean(const struct light_asked *asked)
{
    cudaExternalSemaphoreWaitParams waits;
    cudaExternalSemaphoreSignalParams done;
    memset(&waits, 0, sizeof waits);
    memset(&done, 0, sizeof done);
    waits.params.fence.value = asked->after;
    done.params.fence.value = asked->then;
    if (failed(cudaSetDevice(device)) || failed(cudaWaitExternalSemaphoresAsync(&fence, &waits, 1, stream))) return false;
    clean(asked);
    return !failed(cudaGetLastError()) && !failed(cudaSignalExternalSemaphoresAsync(&fence, &done, 1, stream));
}

/* Whoever calls this has waited for Direct3D, which waits for all that was asked here. */
void light_end(void)
{
    if (stream) cudaStreamSynchronize(stream);    /* if light_clean failed half-way, nobody waits for what it had asked for till then */
    let_go();
    for (int i = 0; i < 2; i++) { clears[i].leave(); grainies[i].leave(); passes[i].leave(); counts[i].leave(); }
    guides.leave();
    if (fence) cudaDestroyExternalSemaphore(fence);
    if (stream) cudaStreamDestroy(stream);
    fence = NULL;
    stream = NULL;
}
