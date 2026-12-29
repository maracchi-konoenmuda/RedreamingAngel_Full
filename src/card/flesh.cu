/* flesh.cu: has flesh give way to arms: all things of a stage of the work at once, one for each thread.
 * In:     what never changes, copied once when it begins; where flesh and arms would be in the next frame; and which stage is next
 * Out:    how far each node goes
 * Test:   tests/4_press/test_flesh.c
 *
 * All that is worked out stands in src/shared/pressed_do.h and the headers that it reads, and C reads them too; the order within a step in pressed_run.h beside it. Where several threads write to one number, they add whole numbers, or keep the least
 * or the greatest: so it does not matter which is done first, and the same input gives the same bytes. */
#include "flesh.h"
#include "kept_room.h"
#include "pressed_do.h"
#define CCCL_IGNORE_MSVC_TRADITIONAL_PREPROCESSOR_WARNING    /* these headers would like cl to have /Zc:preprocessor; what is used of them here needs none */
#include <cooperative_groups.h>
#include <new>
#include <string.h>

enum { MOST_ROOMS = 64 };                    /* rows of struct flesh_at: 17 that never change, and 27 that do */
struct card_flesh {
    struct flesh_at at;                      /* its rows lie on the card */
    void *rooms[MOST_ROOMS];
    int room_count;
    cudaStream_t queue;                      /* its own, so that several can be worked on at once */
    cudaEvent_t done;                        /* to wait for it */
    kept_room<struct near_pair, ON_CARD> pairs;
    kept_room<struct vecf, FETCHED> asked, told;    /* a frame, and what comes of it */
    kept_room<struct flesh_counted, FETCHED> counted;
};

template <typename T> static bool row_on_card(card_flesh *c, T *&to, const T *from, int count, bool known)    /* known: it never changes; otherwise it is 0 at first */
{
    void *got = NULL;
    const size_t bytes = (count ? count : 1) * sizeof(T);
    if (c->room_count == MOST_ROOMS || failed(cudaMalloc(&got, bytes))) return false;
    c->rooms[c->room_count++] = got;
    to = (T *)got;
    return !failed(known && count ? cudaMemcpyAsync(got, from, bytes, cudaMemcpyHostToDevice, c->queue) : cudaMemsetAsync(got, 0, bytes, c->queue));
}

/* Until all is done that it was given. The core sleeps meanwhile: cudaStreamSynchronize would keep it turning, one for each dancer in each outfit. */
static bool waits(card_flesh *c) { return !failed(cudaEventRecord(c->done, c->queue)) && !failed(cudaEventSynchronize(c->done)); }

struct card_flesh *flesh_begin(const struct flesh_at *f)
{
    card_flesh *c = new (std::nothrow) card_flesh();
    if (!c) return NULL;
    c->at = *f;
    c->at.pairs = NULL;
    c->at.pair_room = c->at.pair_count = 0;
    if (failed(cudaStreamCreate(&c->queue))) { delete c; return NULL; }
    if (failed(cudaEventCreateWithFlags(&c->done, cudaEventBlockingSync | cudaEventDisableTiming))) { cudaStreamDestroy(c->queue); delete c; return NULL; }
    bool right = c->asked.for_so_many((size_t)f->nodes + f->arm_points) && c->told.for_so_many(f->nodes) && c->counted.for_so_many(1);
#define KNOWN_ROW(type, name, count) right = right && row_on_card<type>(c, c->at.name, f->name, count, true);
#define CHANGING_ROW(type, name, count) right = right && row_on_card<type>(c, c->at.name, NULL, count, false);
    FLESH_KNOWN(KNOWN_ROW)
    FLESH_CHANGES(CHANGING_ROW)
    if (right && waits(c)) return c;
    flesh_end(c);
    return NULL;
}

bool flesh_frame(struct card_flesh *c, const float (*rest)[3], const float (*arms)[3])
{
    const struct flesh_at *f = &c->at;
    if (!waits(c)) return false;       /* the frame before may still be on its way */
    memcpy(c->asked.at, rest, f->nodes * sizeof(struct vecf));
    if (f->arm_points) memcpy(c->asked.at + f->nodes, arms, f->arm_points * sizeof(struct vecf));
    return !failed(cudaMemcpyAsync(f->rest_to, c->asked.at, f->nodes * sizeof(struct vecf), cudaMemcpyHostToDevice, c->queue)) &&
           (!f->arm_points || !failed(cudaMemcpyAsync(f->arm_to, c->asked.at + f->nodes, f->arm_points * sizeof(struct vecf), cudaMemcpyHostToDevice, c->queue)));
}

template <int STAGE> __global__ void do_flesh(struct flesh_at f, int which, float by, int count)
{
    const int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < count) flesh_do_one(&f, STAGE, which, by, i);
}
/* The nodes of a colour take most of the time by far, as each has 24 cells: so a few threads do each. */
enum { NODES_IN_A_TEAM = THREADS / LANES };
/* Each stage is a program of its own on the card, so that none carries what only another needs. */
template <int STAGE> static void start(cudaStream_t queue, const struct flesh_at *f, int stage, int which, float by, int count)
{
    if (stage == STAGE) do_flesh<STAGE><<<teams_for(count), THREADS, 0, queue>>>(*f, which, by, count);
    else if constexpr (STAGE + 1 < FLESH_STAGES) start<STAGE + 1>(queue, f, stage, which, by, count);
}
bool flesh_do(struct card_flesh *c, int stage, int which, float by, int count)
{
    if (count <= 0) return true;
    start<0>(c->queue, &c->at, stage, which, by, count);
    return !failed(cudaGetLastError());
}

/* ---- A whole run of steps in one question ---- */

/* So many teams at the most: each thread does thing after thing of a stage, and then all wait for each other, which takes the longer the more there are. */
enum { TEAMS_IN_A_RUN = 64 };
struct running { cooperative_groups::grid_group all; int *pairs; };
__device__ static bool is_of_pairs(int stage) { return stage == F_PAIR_PUSHES || stage == F_PAIR_BACK || stage == F_PAIR_CUTS; }
__device__ static void nodes_of(const struct flesh_at *f, int colour, float drag)
{
    __shared__ struct pulled lanes[NODES_IN_A_TEAM][LANES];
    __shared__ struct vecf to[NODES_IN_A_TEAM];
    __shared__ float shares[NODES_IN_A_TEAM][LANES];
    const int own = threadIdx.x / LANES, lane = threadIdx.x % LANES, first = f->colour_from[colour], count = f->colour_from[colour + 1] - first;
    for (int team = blockIdx.x; team * NODES_IN_A_TEAM < count; team += gridDim.x) {
        const int i = team * NODES_IN_A_TEAM + own, n = i < count ? f->by_colour[first + i] : -1;
        const struct block block = block_of(f, n < 0 ? 0 : n, lane);
        if (n >= 0) lanes[own][lane] = flesh_lane(f, n, lane, &block);
        __syncthreads();
        if (n >= 0 && lane == 0) to[own] = flesh_step(f, n, flesh_all_lanes(f, n, lanes[own]), drag);
        __syncthreads();
        if (n >= 0) shares[own][lane] = flesh_step_share(f, lane, &block, to[own]);
        __syncthreads();
        if (n >= 0 && lane == 0) {
            float share = 1;
            for (int k = 0; k < LANES; k++) share = least_float(share, shares[own][k]);
            f->now[n] = vecf_towards(f->now[n], to[own], share);
        }
        __syncthreads();
    }
}
template <int STAGE> __device__ static void all_of(const struct flesh_at *f, struct running *r, int which, float by)
{
    if (STAGE == F_NODES) nodes_of(f, which, by);
    else {
        const int count = is_of_pairs(STAGE) ? *r->pairs : flesh_things(f, STAGE, which), of = gridDim.x * blockDim.x;
        for (int i = blockIdx.x * blockDim.x + threadIdx.x; i < count; i += of) flesh_do_one(f, STAGE, which, by, i);
    }
    r->all.sync();
}
__device__ static bool pairs_have_room(const struct flesh_at *f, struct running *r) { *r->pairs = (int)f->bits[BIT_PAIRS]; return *r->pairs <= f->pair_room; }
#define RUNS __device__ static
#define WITH const struct flesh_at *f, struct running *r
#define GIVEN f, r
#define ALL_OF(stage, which, by) all_of<stage>(f, r, which, by)
#define FLESH_BIT(bit) (f->bits[bit])
#define PAIRS_HAVE_ROOM pairs_have_room(f, r)
#define LOOK_AGAIN false                                     /* flesh.c makes room, and asks again from that step on */
#include "pressed_run.h"
__global__ void do_run(struct flesh_at f, struct flesh_run run, int pairs)
{
    struct running r = { cooperative_groups::this_grid(), &pairs };
    const int no_room = one_run(&f, &r, &run);
    if (blockIdx.x == 0 && threadIdx.x == 0) f.bits[BIT_NO_ROOM] = (uint32_t)(no_room + 1);
}
bool flesh_run(struct card_flesh *c, const struct flesh_run *run)
{
    int teams = 0, cores = 0;
    void *given[] = { &c->at, (void *)run, &c->at.pair_count };
    if (failed(cudaOccupancyMaxActiveBlocksPerMultiprocessor(&teams, do_run, THREADS, 0)) || failed(cudaDeviceGetAttribute(&cores, cudaDevAttrMultiProcessorCount, 0))) return false;
    teams = teams * cores < TEAMS_IN_A_RUN ? teams * cores : TEAMS_IN_A_RUN;
    return !failed(cudaLaunchCooperativeKernel((const void *)do_run, teams, THREADS, given, 0, c->queue));
}

bool flesh_counted(struct card_flesh *c, struct flesh_counted *to)
{
    if (failed(cudaMemcpyAsync(c->counted.at->bits, c->at.bits, sizeof to->bits, cudaMemcpyDeviceToHost, c->queue)) || failed(cudaMemcpyAsync(c->counted.at->wholes, c->at.wholes, sizeof to->wholes, cudaMemcpyDeviceToHost, c->queue)) ||
        !waits(c)) return false;
    *to = *c->counted.at;
    c->at.pair_count = (int)to->bits[BIT_PAIRS];
    return true;
}
bool flesh_pairs(struct card_flesh *c, int room)
{
    if (!waits(c) || !c->pairs.for_so_many(room)) return false;
    c->at.pairs = c->pairs.at;
    c->at.pair_room = room;
    return true;
}
bool flesh_goes(struct card_flesh *c, float (*goes)[3])
{
    const size_t bytes = c->at.nodes * sizeof(struct vecf);
    if (failed(cudaMemcpyAsync(c->told.at, c->at.goes, bytes, cudaMemcpyDeviceToHost, c->queue)) || !waits(c)) return false;
    memcpy(goes, c->told.at, bytes);
    return true;
}
void flesh_end(struct card_flesh *c)
{
    waits(c);
    for (int k = 0; k < c->room_count; k++) cudaFree(c->rooms[k]);
    c->pairs.leave();
    c->asked.leave();
    c->told.leave();
    c->counted.leave();
    cudaEventDestroy(c->done);
    cudaStreamDestroy(c->queue);
    delete c;
}
