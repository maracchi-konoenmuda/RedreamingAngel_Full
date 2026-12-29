/* chest.cu: works out how a soft chest gives way to arms, in all frames of a dance at once: a launch does one stage for some two thousand frames.
 * In:     the bones in each frame, which go over once, and what hangs on the outfit alone
 * Out:    how far each column of the chest goes, and how deep an arm is still in it
 * Test:   tests/shared/test_soft_chest.c
 *
 * All that is worked out stands in src/shared/soft_deep.h, soft_spread.h and soft_behind.h, and in which order in soft_run.h; C reads them too. Where several threads write to one number they keep
 * the greatest: so it does not matter which is done first, and the same input gives the same bytes. */
#include "chest.h"
#include "kept_room.h"
#include "soft_run.h"
#include <new>

enum { FRAMES_IN_A_PART = 2048 };                            /* some 400 MB, and no launch is near a tenth of a second */
enum { TEAM = 256 };                                         /* threads that have one frame together */
enum { MOST_ROOMS = 32 };                                    /* rows of struct soft_at: 19 */

struct on_card {
    struct soft_at s;                                        /* its rows lie on the card */
    void *rooms[MOST_ROOMS];
    int room_count;
    cudaStream_t queue;
    cudaEvent_t done;                                        /* to wait for it */
};

template <typename T> static bool row_there(on_card *c, T *&to, const T *from, size_t count)    /* from: NULL: it is 0 at first */
{
    void *got = NULL;
    const size_t bytes = (count ? count : 1) * sizeof(T);
    if (c->room_count == MOST_ROOMS || failed(cudaMalloc(&got, bytes))) return false;
    c->rooms[c->room_count++] = got;
    to = (T *)got;
    return !failed(from && count ? cudaMemcpyAsync(got, from, bytes, cudaMemcpyHostToDevice, c->queue) : cudaMemsetAsync(got, 0, bytes, c->queue));
}
template <typename T> static bool known_there(on_card *c, const T *&to, const T *from, size_t count)
{
    T *there = NULL;
    const bool right = row_there(c, there, from, count);
    to = there;
    return right;
}
/* The core sleeps meanwhile: cudaStreamSynchronize would keep it turning. */
static bool waits(on_card *c) { return !failed(cudaEventRecord(c->done, c->queue)) && !failed(cudaEventSynchronize(c->done)); }

/* ---- Each thing by itself: a thread does one of a frame ---- */

template <int STAGE> __global__ void each(struct soft_at s, int things)
{
    const size_t i = (size_t)blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= (size_t)s.count * things) return;
    const int f = (int)(i / things), n = (int)(i % things);
    if (STAGE == SOFT_PLACES) soft_place(&s, f, n);
    if (STAGE == SOFT_COLUMNS) soft_column(&s, f, n);
    if (STAGE == SOFT_NEEDS) soft_needs(&s, f, n);
    if (STAGE == SOFT_BEHIND) soft_behind(&s, f, n, false);
    if (STAGE == SOFT_TELLS) soft_behind(&s, f, n, true);
    if (STAGE == SOFT_TELLS_FAR) soft_far_behind(&s, f, n);
}
template <int WHAT> __global__ void each_in_time(struct soft_at s)
{
    const size_t i = (size_t)blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= (size_t)s.frames * s.columns) return;
    if (WHAT == SOFT_TIMES) s.steps[i] = soft_steps(s.goes[i]);
    else s.spare[i] = soft_in_time(&s, WHAT, s.goes, (int)(i / s.columns), (int)(i % s.columns));
}

/* ---- A frame for a team ---- */

/* The runs come in their order, however many threads look: so of two equally near triangles always the same one counts. */
__global__ void near_ones(struct soft_at s)
{
    __shared__ struct soft_box boxes[TEAM];
    __shared__ int is_near[TEAM];
    const int f = blockIdx.x, t = threadIdx.x, runs = soft_runs(&s);
    const struct vecf *at = soft_points_of(&s, f);
    struct soft_box own = soft_no_box();
    for (int n = t; n < 2 * s.columns; n += TEAM) if (soft_node_counts(&s, n)) own = soft_box_and(own, at[n]);
    boxes[t] = own;
    __syncthreads();
    for (int half = TEAM / 2; half; half /= 2) {
        if (t < half) boxes[t] = soft_box_both(boxes[t], boxes[t + half]);
        __syncthreads();
    }
    const struct soft_box cage = soft_box_wider(boxes[0], SOFT_SEES);
    int found = 0;
    for (int first = 0; first < runs; first += TEAM) {
        const int run = first + t;
        bool near_her = false;
        if (run < runs) { own = soft_run_box(&s, f, run); near_her = !soft_apart(&own, &cage); }
        is_near[t] = near_her;
        __syncthreads();
        int before = 0, all = 0;
        for (int k = 0; k < TEAM; k++) { before += k < t ? is_near[k] : 0; all += is_near[k]; }
        if (near_her) soft_keep_run(&s, f, found + before, run, own);
        found += all;
        __syncthreads();
    }
    if (t == 0) s.near_count[f] = found;
}
__global__ void slopes(struct soft_at s)
{
    __shared__ float need[SOFT_COLUMNS_ON_CARD], most[SOFT_COLUMNS_ON_CARD];
    const int f = blockIdx.x, t = threadIdx.x;
    float *needs = s.need + soft_row(&s, f);
    const float *mosts = s.most + soft_row_of_all(&s, f);
    for (int n = t; n < s.columns; n += TEAM) { need[n] = needs[n]; most[n] = mosts[n]; }
    __syncthreads();
    for (int turn = 0; turn < SOFT_SLOPE_TURNS; turn++) {
        for (int n = t; n < s.columns; n += TEAM) soft_slope(s.size, soft_points_of(&s, f) + s.columns, need, most, n, turn);
        __syncthreads();
    }
    for (int n = t; n < s.columns; n += TEAM) needs[n] = need[n];
}
__global__ void spreads(struct soft_at s)
{
    __shared__ float goes[SOFT_COLUMNS_ON_CARD], need[SOFT_COLUMNS_ON_CARD], most[SOFT_COLUMNS_ON_CARD];
    const int f = blockIdx.x, t = threadIdx.x;
    float *to = s.goes + soft_row_of_all(&s, f);
    for (int n = t; n < s.columns; n += TEAM) { need[n] = s.need[soft_row(&s, f) + n]; most[n] = s.most[soft_row_of_all(&s, f) + n]; goes[n] = most_float(to[n], need[n]); }
    __syncthreads();
    for (int turn = 0; turn < SOFT_SPREADS; turn++) {
        for (int n = t; n < s.columns; n += TEAM) soft_spread(s.size, goes, need, most, n, turn);
        __syncthreads();
    }
    for (int n = t; n < s.columns; n += TEAM) to[n] = goes[n];
}

/* ---- One stage after another ---- */

static void begin_part(void *with, int first, int count) { on_card *c = (on_card *)with; c->s.first = first; c->s.count = count; }
static bool do_stage(void *with, int stage, int which)
{
    on_card *c = (on_card *)with;
    struct soft_at &s = c->s;
#define EACH(things) teams_for((size_t)s.count * (things)), THREADS, 0, c->queue>>>(s, things)
#define OF_ALL teams_for((size_t)s.frames * s.columns), THREADS, 0, c->queue>>>(s)
    switch (stage) {
    case SOFT_PLACES: each<SOFT_PLACES><<<EACH(s.points); break;
    case SOFT_COLUMNS: each<SOFT_COLUMNS><<<EACH(s.columns); break;
    case SOFT_NEAR: near_ones<<<s.count, TEAM, 0, c->queue>>>(s); break;
    case SOFT_NEEDS: each<SOFT_NEEDS><<<EACH(s.columns); break;
    case SOFT_SLOPES: slopes<<<s.count, TEAM, 0, c->queue>>>(s); break;
    case SOFT_SPREAD_OUT: spreads<<<s.count, TEAM, 0, c->queue>>>(s); break;
    case SOFT_BEHIND: if (s.hers) each<SOFT_BEHIND><<<EACH(s.hers); break;
    case SOFT_TELLS: if (s.hers) each<SOFT_TELLS><<<EACH(s.hers); break;
    case SOFT_TELLS_FAR: each<SOFT_TELLS_FAR><<<EACH(s.columns); break;
    case SOFT_IN_STEPS: each_in_time<SOFT_TIMES><<<OF_ALL; break;
    case SOFT_IN_TIME:
        if (which == SOFT_NO_FASTER) each_in_time<SOFT_NO_FASTER><<<OF_ALL;
        if (which == SOFT_MOST_AROUND) each_in_time<SOFT_MOST_AROUND><<<OF_ALL;
        if (which == SOFT_MEAN_AROUND) each_in_time<SOFT_MEAN_AROUND><<<OF_ALL;
        { float *was = s.goes; s.goes = s.spare; s.spare = was; }
        break;
    }
    return !failed(cudaGetLastError());
}

static bool solve(on_card *c, const struct soft_at *of)
{
    struct soft_at *s = &c->s;
    const int part = s->frames < FRAMES_IN_A_PART ? s->frames : FRAMES_IN_A_PART;
    bool right = true;
#define GIVEN_ROW(type, name, count) right = right && known_there<type>(c, s->name, of->name, count);
#define OWN_ROW(type, name, count) right = right && row_there<type>(c, s->name, NULL, count);
    SOFT_GIVEN(GIVEN_ROW)
    SOFT_OF_PART(OWN_ROW, part)
    SOFT_OF_ALL(OWN_ROW)
    return right && soft_run(begin_part, do_stage, c, s->frames, part) && waits(c) &&
           !failed(cudaMemcpyAsync(of->steps, s->steps, (size_t)s->frames * s->columns * sizeof *s->steps, cudaMemcpyDeviceToHost, c->queue)) &&
           !failed(cudaMemcpyAsync(of->left, s->left, s->frames * sizeof *s->left, cudaMemcpyDeviceToHost, c->queue)) && waits(c);
}
bool chest_solve(const struct soft_at *of)
{
    on_card *c = new (std::nothrow) on_card();
    if (!c) return !failed(cudaErrorMemoryAllocation);
    c->s = *of;
    if (failed(cudaStreamCreate(&c->queue))) { delete c; return false; }
    if (failed(cudaEventCreateWithFlags(&c->done, cudaEventBlockingSync | cudaEventDisableTiming))) { cudaStreamDestroy(c->queue); delete c; return false; }
    const bool right = solve(c, of);
    waits(c);
    for (int k = 0; k < c->room_count; k++) cudaFree(c->rooms[k]);
    cudaEventDestroy(c->done);
    cudaStreamDestroy(c->queue);
    delete c;
    return right;
}
