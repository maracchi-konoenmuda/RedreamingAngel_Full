/* presses.c: a side of a dancer's chest gives way to an arm that comes against it: set back as one piece, or turned inwards, no further than the arm asks and than it may.
 * In:     a dancer's body, chest and arms in each frame of a section
 * Out:    how far each side gives way in each frame, laid on these poses
 * Test:   tests/3_clear/test_chest.c */
#include "presses.h"
#include "even.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

/* m, how deep an arm may be in her, a forearm or a hand besides what her chest gives there: skin on skin; an upper arm where hardly any of what it is in is her chest, near where it hangs on her; and one in her chest itself, as in her own clips. */
static const double MAY_TOUCH = 0.001, MAY_TOUCH_SIDE = 0.017, MAY_BE_IN = 0.03, HARDLY_ANY = 0.3;
static const double MAY_PRESS = 0.01;                        /* m; and so an upper arm in a side that can still turn */
static const double FROM_THE_SIDE = 0.5;                     /* of 1: to what comes more from the side a forearm's side does not give way, or the two would be pushed into one another */
static const double SOME_CHEST = 0.05;                       /* of 1; less of it is none */
static const double TURN_GAINS = 0.02, TURN_AT_ONCE = 0.08;  /* m for each rad below which a side is not asked to turn; rad in one try */
enum { SET_BACK_EVENED = 5, TURN_EVENED = 9 };               /* frames on both sides over which that comes and goes */
enum { TRIES_IN_A_FRAME = 4 };

double too_deep(const struct shots *s, const struct within *p)
{
    return p->near_by.far - (!s->is_upper[p->point] ? MAY_TOUCH : s->of_chest[p->near_by.triangle] < HARDLY_ANY ? MAY_TOUCH_SIDE : MAY_BE_IN);
}

/* Has each side give way in one frame, by what of her arms was found to be in her. False if nothing has to. */
static bool press(const struct shots *s, struct shot *shot)
{
    static const double SPREAD_LEAST = 0.1;                  /* a spot that the four hardly carry is not to pull them far */
    struct ahead_of of = shot_seen(s, &shot->pose);
    struct quat spine = worn_round(s->her, &shot->pose, s->spine);
    struct vec back_by[SIDES] = { 0 };
    double weighs[SIDES] = { 0 }, more[SIDES] = { 0 };
    for (int i = 0; i < shot->found_count; i++) {
        const struct within *p = &shot->found[i];
        const struct nearest *n = &p->near_by;
        bool upper = s->is_upper[p->point];
        double much = upper ? n->far - MAY_PRESS : too_deep(s, p), sideways = inner(n->way, of.aside), left = 1 - sideways * sideways, by[SIDES] = { 0 };
        if (much <= 0 || s->of_chest[n->triangle] < SOME_CHEST || (!upper && left < FROM_THE_SIDE)) continue;
        for (int c = 0; c < 3; c++) for (int side = 0; side < SIDES; side++) by[side] += n->share[c] * s->by_side[s->body.corners[n->triangle][c]][side];
        if (upper) {
            /* The spot of her skin that the upper arm is nearest to is to come to it: how far it goes that way for each radian that the side turns. */
            struct vec spot = plus_times(p->place, n->way, n->far), hangs = bone_in(&shot->pose, s->spine);
            for (int side = 0; side < SIDES; side++) {
                if (by[side] <= 0 || shot->giving[side].turned >= CHEST_TURNS / DEGREES) continue;
                struct vec from = minus(spot, plus(hangs, turn_vec(spine, s->chests[side].base)));
                double gains = -inner(across(turn_vec(spine, s->inwards[side]), from), n->way) * by[side];
                if (gains > TURN_GAINS) more[side] = fmax(more[side], fmin(much / gains, TURN_AT_ONCE));
            }
            continue;
        }
        struct vec way = times(minus(n->way, times(of.aside, sideways)), -much / left);
        double spread = fmax(by[LEFT] * by[LEFT] + by[RIGHT] * by[RIGHT], SPREAD_LEAST);
        for (int side = 0; side < SIDES; side++) {
            if (by[side] <= 0) continue;
            back_by[side] = plus_times(back_by[side], way, by[side] / spread * much * by[side]);
            weighs[side] += much * by[side];
        }
    }
    if (fmax(weighs[LEFT], weighs[RIGHT]) <= 0 && fmax(more[LEFT], more[RIGHT]) <= 0) return false;
    for (int side = 0; side < SIDES; side++) {
        struct giving *g = &shot->giving[side];
        if (weighs[side] > 0) g->set_back = plus(g->set_back, turn_vec(back(worn_round(s->her, &shot->pose, s->chests[side].parent)), times(back_by[side], 1 / weighs[side])));
        g->turned += more[side];
    }
    return true;
}

/* ---- All frames ---- */

/* What came of a frame when its chest began to give way from so far: it is the same again as long as its arms are where they were. All frames are evened again and again, and in
 * most of them nothing is new. */
enum { MOST_KNOWN = 32 };                                    /* of a frame. If there are more it begins anew, which only takes longer */
struct pressed { int count; struct { struct giving from[SIDES], to[SIDES]; bool any; } known[MOST_KNOWN]; };

struct at_press {
    struct pressed *pressed;
    bool *open, *asked, *any;                                /* of each frame: it is still at it; it was at all; something had to give way */
    struct giving (*from)[SIDES];
};

struct at_press *press_begin(const struct shots *s)
{
    struct at_press *a = room_for(1, sizeof *a);
    *a = (struct at_press){ room_for(s->count, sizeof *a->pressed), room_for(s->count, sizeof *a->open), room_for(s->count, sizeof *a->asked), room_for(s->count, sizeof *a->any), room_for(s->count, sizeof *a->from) };
    return a;
}
void press_end(struct at_press *a)
{
    if (!a) return;
    free(a->pressed);
    free(a->open);
    free(a->asked);
    free(a->any);
    free(a->from);
    free(a);
}
void press_anew(struct at_press *a, int frame) { a->pressed[frame].count = 0; }

static bool is_known(const struct pressed *p, struct shot *shot, bool *any)
{
    for (int i = 0; i < p->count; i++) if (!memcmp(p->known[i].from, shot->giving, sizeof shot->giving)) { memcpy(shot->giving, p->known[i].to, sizeof shot->giving); *any = p->known[i].any; return true; }
    return false;
}
static void keep_known(struct pressed *p, const struct giving *from, const struct giving *to, bool any)
{
    if (p->count == MOST_KNOWN) p->count = 0;                /* then it is found out again */
    memcpy(p->known[p->count].from, from, sizeof p->known[0].from);
    memcpy(p->known[p->count].to, to, sizeof p->known[0].to);
    p->known[p->count++].any = any;
}

static void set_chests(struct shots *s, const bool *those)   /* NULL: all */
{
    int f;
#pragma omp parallel
    {
        struct at_work k = work_begin(s);
#pragma omp for schedule(dynamic, 4)
        for (f = 0; f < s->count; f++) if (!those || those[f]) shot_set_chest(s, &s->of[f], &k);
        work_end(&k);
    }
}

/* Has the chest give way in each frame, a few times, from where it is now. All frames go on side by side, so that what has to be asked is asked of all at once. */
static bool press_from_here(struct shots *s, struct at_press *a)
{
    int f, count = s->count, open = 0;
    bool any = false;
    for (f = 0; f < count; f++) {
        memcpy(a->from[f], s->of[f].giving, sizeof a->from[f]);
        a->any[f] = false;
        a->open[f] = !is_known(&a->pressed[f], &s->of[f], &a->any[f]);
        a->asked[f] = a->open[f];
        open += a->open[f];
    }
    for (int time = 0; time < TRIES_IN_A_FRAME && open; time++) {
        set_chests(s, a->open);
        shots_find_within(s, a->open);
        open = 0;
#pragma omp parallel for schedule(dynamic, 4) reduction(+ : open)
        for (f = 0; f < count; f++) {
            if (!a->open[f]) continue;
            a->open[f] = press(s, &s->of[f]);
            a->any[f] = a->any[f] || a->open[f];
            open += a->open[f];
        }
    }
    for (f = 0; f < count; f++) {
        if (a->asked[f]) keep_known(&a->pressed[f], a->from[f], s->of[f].giving, a->any[f]);
        any = any || a->any[f];
    }
    return any;
}

void bell(int reach, double *weights) { for (int i = -reach; i <= reach; i++) weights[i + reach] = (1 + cos(i * HALF_ROUND / (reach + 1))) / (2 * reach + 2); }

void press_none(struct shots *s)
{
    for (int f = 0; f < s->count; f++) memset(s->of[f].giving, 0, sizeof s->of[f].giving);
    set_chests(s, NULL);
}

/* How far a side gives way comes and goes over a few frames. Evened out it is less than it has to be, so it is asked again. */
enum { BACK_NUMBERS = 3 * SIDES };
void press_all(struct shots *s, struct at_press *a, int tries)
{
    if (!s->has_chest) { set_chests(s, NULL); return; }
    int count = s->count;
    double *back_raw = room_for((size_t)count * BACK_NUMBERS, sizeof *back_raw), *back_now = room_for((size_t)count * BACK_NUMBERS, sizeof *back_now);
    double *turn_raw = room_for((size_t)count * SIDES, sizeof *turn_raw), *turn_now = room_for((size_t)count * SIDES, sizeof *turn_now), back_bell[2 * SET_BACK_EVENED + 1], turn_bell[2 * TURN_EVENED + 1];
    bell(SET_BACK_EVENED, back_bell);
    bell(TURN_EVENED, turn_bell);
    for (int time = 0; time <= tries; time++) {
        even_by(back_raw, count, BACK_NUMBERS, back_bell, SET_BACK_EVENED, true, back_now);
        even_by(turn_raw, count, SIDES, turn_bell, TURN_EVENED, true, turn_now);
        for (int f = 0; f < count; f++) for (int side = 0; side < SIDES; side++) s->of[f].giving[side] = (struct giving){ vec_of(back_now + (size_t)f * BACK_NUMBERS + 3 * side), turn_now[(size_t)f * SIDES + side] };
        if (time == tries || !press_from_here(s, a)) break;
        for (int f = 0; f < count; f++) for (int side = 0; side < SIDES && a->any[f]; side++) {
            const struct giving *g = &s->of[f].giving[side];
            size_t at = (size_t)f * BACK_NUMBERS + 3 * side;
            for (int axis = 0; axis < 3; axis++) back_raw[at + axis] += (&g->set_back.x)[axis] - back_now[at + axis];
            turn_raw[(size_t)f * SIDES + side] += g->turned - turn_now[(size_t)f * SIDES + side];
        }
    }
    set_chests(s, NULL);
    free(back_raw);
    free(back_now);
    free(turn_raw);
    free(turn_now);
}
