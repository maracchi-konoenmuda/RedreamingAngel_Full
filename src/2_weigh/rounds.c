/* rounds.c: works out, round by round, by which numbers the pulls on the dancers become as weak as they can be: on the graphics card if there is one, and otherwise in C.
 * In:     what is known of the dancers, and which of their frames are free
 * Out:    their numbers, the same to the last bit either way; and what is still wrong
 * Test:   tests/2_weigh/test_weigh.c
 *
 * What a stage does is in src/shared/weighed_solve.h, for C and the card. Here is only in which order they come. If the card fails on the way, all begins again in C. */
#include "rounds.h"
#include "card.h"
#include "memory.h"
#include "weighed_solve.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

enum { ROUNDS = 60, STEPS = 200, PEEKS = 10, TRIES = 4 };    /* pulls are taken anew so often at the most; steps of the method in each round at the most, and after so many it looks whether they are enough; and so often a step is halved that made nothing better */
static const double ENOUGH = 1e-4;                           /* of what the first step had left to do: with less left, another step is not worth it */
static const double HARDLY = 1e-3;                           /* of all that pulls: after three rounds that win less it is done */
static const double CAREFUL_FIRST = 1, BOLDER = 3, MOST_CAREFUL = 1e6;    /* how firmly a step is kept small: less after one that was good as a whole, more after one of which only a share was */

struct doer { struct weighed w; const struct card_asks *asks; struct card_weighed *there; bool failed; int asked, stops_after; };    /* stops_after: only for a test */

/* ---- Room, and one stage ---- */

static void take_room(struct weighed *w)
{
    const size_t all = w_all(w), numbers = all * NUMBERS;
    double **const rows[] = { &w->is, &w->was, &w->step, &w->left, &w->guess, &w->along, &w->pushed };
    for (int k = 0; k < _countof(rows); k++) *rows[k] = room_for(numbers, sizeof(double));
    w->poses = room_for(all, sizeof *w->poses);
    w->pulls = room_for(all, sizeof *w->pulls);
    w->goes = room_for(all, sizeof *w->goes);
    w->nears = room_for(all, sizeof *w->nears);
    w->bands = room_for(2 * all, sizeof *w->bands);
    w->halves = room_for(2 * numbers, sizeof *w->halves);
    w->spots = room_for(w->stand_count, sizeof *w->spots);
    w->parts = room_for(all, sizeof *w->parts);
    w->sums = room_for(all / W_SUMS + 1, sizeof *w->sums);
    w->scalars = room_for(W_SCALARS, sizeof *w->scalars);
}
static void leave_room(struct weighed *w)
{
    void *const rows[] = { w->is, w->was, w->step, w->left, w->guess, w->along, w->pushed, w->poses, w->pulls, w->goes, w->nears, w->bands, w->halves, w->spots, w->parts, w->sums, w->scalars };
    for (int k = 0; k < _countof(rows); k++) free(rows[k]);
}

static void now(struct doer *d, enum w_stage stage, double by)
{
    int i, count = w_count_of(&d->w, stage);
    if (d->failed) return;
    if (d->asks) { d->failed = !d->asks->weighed_do(d->there, stage, by) || ++d->asked == d->stops_after; return; }
    if (count <= W_SUMS / 2) { for (i = 0; i < count; i++) w_do(&d->w, stage, i, by); return; }
#pragma omp parallel for schedule(static)
    for (i = 0; i < count; i++) w_do(&d->w, stage, i, by);
}
static const double *scalars_of(struct doer *d)
{
    if (d->asks && !d->failed) d->failed = !d->asks->weighed_scalars(d->there, d->w.scalars);
    return d->w.scalars;
}
static double all_that_pulls(struct doer *d, bool first)
{
    now(d, W_POSES, !first);
    now(d, W_SPOTS, 0);
    now(d, W_PULLS, 0);
    now(d, W_SOME, 0);
    now(d, W_ALL_IS, 0);
    return scalars_of(d)[W_IS];
}

/* ---- The rounds ---- */

static void find_step(struct doer *d, double careful)
{
    now(d, W_BACK_OF_PULLS, 0);
    now(d, W_BEGIN, 0);
    now(d, W_NEARS, careful);
    now(d, W_BANDS, 0);
    double first = 0;
    for (int k = 0; k < STEPS && !d->failed; k++) {
        now(d, W_GUESS, 0);
        now(d, W_LEFTS, 0);
        now(d, W_SOME, 0);
        now(d, W_ALL_LEFT, k);
        if (k % PEEKS == 0) {
            const double left = scalars_of(d)[W_LEFT];
            if (!k) first = left;
            else if (left <= ENOUGH * first) return;
        }
        now(d, W_ALONG, 0);
        now(d, W_GOES, 0);
        now(d, W_PULLED, 0);
        now(d, W_BACK_OF_STEP, careful);
        now(d, W_SOME, 0);
        now(d, W_ALL_PUSHED, 0);
        now(d, W_STEPPED, 0);
    }
}

static void go_through(struct doer *d, struct worked_out *out)
{
    double careful = CAREFUL_FIRST;
    int hardly = 0;
    out->was = out->now = all_that_pulls(d, true);
    for (out->rounds = 0; out->rounds < ROUNDS && hardly < 3 && !d->failed; out->rounds++) {
        double share = 1, before = out->now;
        find_step(d, careful);
        now(d, W_KEEP, 0);
        for (int t = 0; ; t++, share /= 2) {
            now(d, W_TRY, t < TRIES ? share : 0);
            out->now = all_that_pulls(d, false);
            if (out->now < before || t == TRIES || d->failed) break;
        }
        const bool better = out->now < before;
        hardly = before - out->now > HARDLY * before ? 0 : hardly + (better || careful == MOST_CAREFUL);
        careful = share == 1 ? careful / BOLDER : fmin(careful / share, MOST_CAREFUL);
    }
}

static void begin_at(struct weighed *w, const double *start)
{
    const size_t bytes = (size_t)w_all(w) * NUMBERS * sizeof *w->is;
    if (start) memcpy(w->is, start, bytes); else memset(w->is, 0, bytes);
}

void rounds_work(const struct known *k, const double *start, bool by_cores, struct worked_out *out)
{
    const char *stops = getenv("CARD_STOPS_AFTER");          /* so many stages: so a test sees what happens if the card fails on the way */
    struct doer d = { .w = k->w, .asks = by_cores ? NULL : card(), .stops_after = stops ? atoi(stops) : 0 };
    const ULONGLONG began = GetTickCount64();
    *out = (struct worked_out){ 0 };
    take_room(&d.w);
    begin_at(&d.w, start);
    if (d.asks) {
        card_is_asked();
        d.there = d.asks->weighed_begin(&d.w);
        d.failed = !d.there;
        if (!d.failed) go_through(&d, out);
        if (!d.failed) d.failed = !d.asks->weighed_numbers(d.there, d.w.is);
        if (d.there) d.asks->weighed_end(d.there);
        card_has_answered();
        out->by_card = !d.failed;
        if (d.failed) { card_failed(); d.asks = NULL; d.failed = false; begin_at(&d.w, start); }
    }
    if (!out->by_card) go_through(&d, out);
    out->took = (GetTickCount64() - began) / 1000.0;
    out->is = d.w.is;
    d.w.is = NULL;
    leave_room(&d.w);
}

double *rounds_together(const struct known *k, double *first, double *then)
{
    if (!first) return then;
    for (int i = 0; i < w_all(&k->w); i++) {
        double *was = first + (size_t)i * NUMBERS;
        const double *u = then + (size_t)i * NUMBERS;
        w_to(was, plus(w_vec(was), w_vec(u)));
        for (int b = 1; b <= WEIGHED_BONES; b++) {
            const struct vec more = w_vec(u + 3 * b);
            if (more.x == 0 && more.y == 0 && more.z == 0) continue;
            const struct quat q = w_both(w_turn_of(more), w_turn_of(w_vec(was + 3 * b)));
            w_to(was + 3 * b, times(vec_is(q.x, q.y, q.z), 2 / q.w));
        }
    }
    free(then);
    return first;
}

struct vec *rounds_spots(const struct known *k, const double *is)
{
    struct doer d = { .w = k->w };
    take_room(&d.w);
    begin_at(&d.w, is);
    now(&d, W_POSES, 0);
    now(&d, W_SPOTS, 0);
    struct vec *spots = d.w.spots;
    d.w.spots = NULL;
    leave_room(&d.w);
    return spots;
}

struct w_pulls *rounds_look(const struct known *k, const struct w_limits *limits, const double *is)
{
    struct doer d = { .w = k->w };
    take_room(&d.w);
    d.w.limits = *limits;
    d.w.sees_all = true;
    begin_at(&d.w, is);
    all_that_pulls(&d, true);
    struct w_pulls *pulls = d.w.pulls;
    d.w.pulls = NULL;
    leave_room(&d.w);
    return pulls;
}
