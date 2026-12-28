/* weighing.cu: gives dancers their weight: every piece of a stage of the work at once, one for each thread.
 * In:     what is known of them, copied once when it begins; and which stage is next
 * Out:    their numbers, the same to the last bit as C works them out
 * Test:   tests/2_weigh/test_weigh.c
 *
 * All that is worked out stands in src/shared/weighed_solve.h, and C reads it too. No two pieces of a stage write to the same place, and none adds to what another has written: each gathers what
 * it needs itself, in an order that is always the same, and sums are made of the same frames in the same order. So it does not matter which thread is done first. */
#include "weighing.h"
#include "kept_room.h"
#include "weighed_solve.h"
#include <new>

/* The largest are the pulls and the nears, some 16 kB for each frame of each dancer: for a whole dance of three that is a tenth of what the owner's card has. */
struct card_weighed {
    struct weighed w;                        /* its rows lie on the card */
    void *rooms[24];
    int room_count;
};

template <typename T> static bool room_on_card(card_weighed *c, T *&to, const T *from, size_t count)    /* from: NULL: it is 0 at first */
{
    void *got = NULL;
    const size_t bytes = (count ? count : 1) * sizeof(T);
    if (failed(cudaMalloc(&got, bytes))) return false;
    c->rooms[c->room_count++] = got;
    to = (T *)got;
    return !failed(from && count ? cudaMemcpy(got, from, bytes, cudaMemcpyHostToDevice) : cudaMemset(got, 0, bytes));
}
template <typename T> static bool known_on_card(card_weighed *c, const T *&to, const T *from, size_t count)
{
    T *there = NULL;
    const bool right = room_on_card(c, there, from, count);
    to = there;
    return right;
}

struct card_weighed *weighed_begin(const struct weighed *w)
{
    const size_t all = w_all(w), numbers = all * NUMBERS;
    card_weighed *c = new (std::nothrow) card_weighed;
    if (!c) return NULL;
    c->w = *w;
    c->room_count = 0;
    struct weighed *t = &c->w;
    if (known_on_card(c, t->figures, w->figures, w->dancers) && known_on_card(c, t->given, w->given, all) && known_on_card(c, t->stands, w->stands, w->stand_count) &&
        room_on_card(c, t->spots, (const struct vec *)NULL, w->stand_count) && room_on_card(c, t->is, w->is, numbers) && room_on_card(c, t->was, (const double *)NULL, numbers) &&
        room_on_card(c, t->step, (const double *)NULL, numbers) && room_on_card(c, t->left, (const double *)NULL, numbers) && room_on_card(c, t->guess, (const double *)NULL, numbers) &&
        room_on_card(c, t->along, (const double *)NULL, numbers) && room_on_card(c, t->pushed, (const double *)NULL, numbers) && room_on_card(c, t->poses, (const struct w_pose *)NULL, all) &&
        room_on_card(c, t->pulls, (const struct w_pulls *)NULL, all) && room_on_card(c, t->goes, (const struct w_goes *)NULL, all) && room_on_card(c, t->nears, (const struct w_near *)NULL, all) &&
        room_on_card(c, t->bands, (const struct w_band *)NULL, 2 * all) && room_on_card(c, t->halves, (const double *)NULL, 2 * numbers) && room_on_card(c, t->parts, (const double *)NULL, all) && room_on_card(c, t->sums, (const double *)NULL, all / W_SUMS + 1) &&
        room_on_card(c, t->scalars, (const double *)NULL, W_SCALARS)) return c;
    weighed_end(c);
    return NULL;
}

template <int STAGE> __global__ void do_stage(struct weighed w, int count, double by)
{
    const int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < count) w_do(&w, STAGE, i, by);
}

/* Each stage is a program of its own on the card, so that none carries what only another needs. */
template <int STAGE> static void start(const struct weighed *w, int stage, double by)
{
    if (stage == STAGE) { const int count = w_count_of(w, stage); if (count) do_stage<STAGE><<<teams_for(count), THREADS>>>(*w, count, by); }
    else if constexpr (STAGE + 1 < W_STAGES) start<STAGE + 1>(w, stage, by);
}

bool weighed_do(struct card_weighed *c, int stage, double by)
{
    start<0>(&c->w, stage, by);
    return !failed(cudaGetLastError());
}

bool weighed_scalars(struct card_weighed *c, double *scalars) { return !failed(cudaMemcpy(scalars, c->w.scalars, W_SCALARS * sizeof *scalars, cudaMemcpyDeviceToHost)); }
bool weighed_numbers(struct card_weighed *c, double *is) { return !failed(cudaMemcpy(is, c->w.is, (size_t)w_all(&c->w) * NUMBERS * sizeof *is, cudaMemcpyDeviceToHost)); }

void weighed_end(struct card_weighed *c)
{
    for (int k = 0; k < c->room_count; k++) cudaFree(c->rooms[k]);
    delete c;
}
