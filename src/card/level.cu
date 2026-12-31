/* level.cu: puts the depth maps of all frames on one scale: a team of threads has a frame, a single thread a spot of the picture in all frames.
 * In:     of each frame the value of its map at each spot, which goes over once, and targets
 * Out:    lines, what most frames agree on, and how far the room moves from frame to frame
 * Test:   tests/1_maps/test_scale.c
 *
 * What decides stands in src/shared/line_fit.h, which C reads too. Heaps are counted in whole numbers, so it does not matter which thread adds first; each lane of the sums has one thread. */
#include "level.h"
#include "kept_room.h"
#include <new>

enum { FRAMES_AT_A_TIME = 1024 };                            /* no launch is near a tenth of a second */

struct card_level {
    int frames, spots;
    kept_room<float, ON_CARD> seen, targets, agreed, moved;
    kept_room<struct line_fit, ON_CARD> lines, by;
    kept_room<int, ON_CARD> chosen;
};

/* ---- A frame for a team ---- */

/* The middle of value(n) of all spots n; NAN does not count, and there are so many others. */
template <typename V> __device__ static float middle_of_team(const V &value, int spots, int count, int *heaps)
{
    struct middle m = middle_value(count);
    const int t = threadIdx.x;
    while (m.shift >= 0) {
        for (int k = t; k < MIDDLE_HEAPS; k += FIT_LANES) heaps[k] = 0;
        __syncthreads();
        for (int n = t; n < spots; n += FIT_LANES) {
            const float is = value(n);
            const int heap = is_number(is) ? middle_heap(&m, is) : -1;
            if (heap >= 0) atomicAdd(&heaps[heap], 1);
        }
        __syncthreads();
        middle_next(&m, heaps);
        __syncthreads();
    }
    return from_ordered(m.found);
}
__device__ static int count_of_team(int own, int *counts)
{
    int all = 0;
    counts[threadIdx.x] = own;
    __syncthreads();
    for (int k = 0; k < FIT_LANES; k++) all += counts[k];
    __syncthreads();
    return all;
}

struct off_the_line {
    const float *v, *t;
    struct line_fit line;
    __device__ float operator()(int n) const { return is_number(v[n]) && is_number(t[n]) ? (float)fabs(off_line(&line, v[n], t[n])) : NAN; }
};
__global__ void fits(const float *seen, const float *targets, bool own_targets, int spots, struct line_fit *to)
{
    __shared__ struct fit_sums lanes[FIT_LANES];
    __shared__ int heaps[MIDDLE_HEAPS];
    const int f = blockIdx.x, t = threadIdx.x;
    struct off_the_line off;
    off.v = seen + (size_t)f * spots;
    off.t = targets + (own_targets ? (size_t)f * spots : 0);
    off.line.a = off.line.b = off.line.off = 0;
    int own = 0;
    for (int n = t; n < spots; n += FIT_LANES) own += is_number(off.v[n]) && is_number(off.t[n]);
    off.line.spots = count_of_team(own, heaps);
    for (int turn = 0; off.line.spots && turn < FIT_TURNS; turn++) {
        struct fit_sums sums = no_sums();
        for (int n = t; n < spots; n += FIT_LANES) if (is_number(off.v[n]) && is_number(off.t[n])) fit_add(&sums, &off.line, turn, off.v[n], off.t[n]);
        lanes[t] = sums;
        __syncthreads();
        sums = no_sums();
        for (int k = 0; k < FIT_LANES; k++) fit_add_sums(&sums, &lanes[k]);
        __syncthreads();
        fit_line(&off.line, &sums);
        fit_off(&off.line, middle_of_team(off, spots, off.line.spots, heaps));
    }
    if (t == 0) to[f] = off.line;
}

struct moved_there {
    const float *v, *next;
    const struct line_fit *by;
    __device__ float operator()(int n) const { return moved_at(&by[0], &by[1], v[n], next[n]); }
};
__global__ void moves(const float *seen, const struct line_fit *by, int spots, float *to)
{
    __shared__ int heaps[MIDDLE_HEAPS];
    const int f = blockIdx.x, t = threadIdx.x;
    const struct moved_there moved = { seen + (size_t)f * spots, seen + (size_t)(f + 1) * spots, by + f };
    int own = 0;
    for (int n = t; n < spots; n += FIT_LANES) own += is_number(moved(n));
    const int count = count_of_team(own, heaps);
    const float middle = count ? middle_of_team(moved, spots, count, heaps) : NAN;
    if (t == 0) to[f] = middle;
}

/* ---- A spot in all frames for a thread ---- */

__global__ void agrees(const float *seen, const int *frames, int count, const struct line_fit *by, int least, int spots, float *to)
{
    const int n = blockIdx.x * blockDim.x + threadIdx.x;
    if (n >= spots) return;
    int there = 0;
    for (int k = 0; k < count; k++) there += is_number(seen[(size_t)frames[k] * spots + n]);
    to[n] = NAN;
    if (there < least) return;
    struct middle m = middle_value(there);
    while (m.shift >= 0) {
        int heaps[MIDDLE_HEAPS] = { 0 };
        for (int k = 0; k < count; k++) {
            const float v = seen[(size_t)frames[k] * spots + n];
            const int heap = is_number(v) ? middle_heap(&m, (float)(by[k].a * v + by[k].b)) : -1;
            if (heap >= 0) heaps[heap]++;
        }
        middle_next(&m, heaps);
    }
    to[n] = from_ordered(m.found);
}

/* ---- What is asked ---- */

template <typename T> static bool put_there(kept_room<T, ON_CARD> &to, const T *from, size_t count) { return to.for_so_many(count) && !failed(cudaMemcpy(to.at, from, count * sizeof(T), cudaMemcpyHostToDevice)); }
template <typename T> static bool fetch(T *to, const kept_room<T, ON_CARD> &from, size_t count) { return !failed(cudaMemcpy(to, from.at, count * sizeof(T), cudaMemcpyDeviceToHost)); }

struct card_level *level_begin(const float *seen, int frames, int spots)
{
    struct card_level *l = new (std::nothrow) card_level();
    if (!l) { failed(cudaErrorMemoryAllocation); return NULL; }
    l->frames = frames;
    l->spots = spots;
    if (put_there(l->seen, seen, (size_t)frames * spots) && l->agreed.for_so_many(spots)) return l;
    level_end(l);
    return NULL;
}

bool level_fit(struct card_level *l, int first, int count, const float *targets, struct line_fit *to)
{
    for (int done = 0; done < count; done += FRAMES_AT_A_TIME) {
        const int some = count - done < FRAMES_AT_A_TIME ? count - done : FRAMES_AT_A_TIME;
        if ((targets && !put_there(l->targets, targets + (size_t)done * l->spots, (size_t)some * l->spots)) || !l->lines.for_so_many(some)) return false;
        fits<<<some, FIT_LANES>>>(l->seen.at + (size_t)(first + done) * l->spots, targets ? l->targets.at : l->agreed.at, targets != NULL, l->spots, l->lines.at);
        if (failed(cudaGetLastError()) || !fetch(to + done, l->lines, some)) return false;
    }
    return true;
}

bool level_agree(struct card_level *l, const int *frames, int count, const struct line_fit *by, int least, float *to)
{
    if (!put_there(l->chosen, frames, count) || !put_there(l->by, by, count)) return false;
    agrees<<<teams_for(l->spots), THREADS>>>(l->seen.at, l->chosen.at, count, l->by.at, least, l->spots, l->agreed.at);
    return !failed(cudaGetLastError()) && fetch(to, l->agreed, l->spots);
}

bool level_apart(struct card_level *l, const struct line_fit *by, float *to)
{
    if (!put_there(l->by, by, l->frames) || !l->moved.for_so_many(l->frames)) return false;
    for (int done = 0; done < l->frames - 1; done += FRAMES_AT_A_TIME) {
        const int some = l->frames - 1 - done < FRAMES_AT_A_TIME ? l->frames - 1 - done : FRAMES_AT_A_TIME;
        moves<<<some, FIT_LANES>>>(l->seen.at + (size_t)done * l->spots, l->by.at + done, l->spots, l->moved.at + done);
        if (failed(cudaGetLastError())) return false;
    }
    return fetch(to, l->moved, l->frames - 1);
}

void level_end(struct card_level *l)
{
    l->seen.leave();
    l->targets.leave();
    l->agreed.leave();
    l->moved.leave();
    l->lines.leave();
    l->by.leave();
    l->chosen.leave();
    delete l;
}
