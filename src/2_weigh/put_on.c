/* put_on.c: puts the numbers that were worked out for a dancer into her dance, in one outfit.
 * In:     her numbers, her figure, and her dance in that outfit
 * Out:    the dance with them; the small bones round her joints go along. What did not change stays to the last bit
 * Test:   tests/2_weigh/test_weigh.c */
#include "put_on.h"
#include "memory.h"
#include "weighed_pose.h"
#include <stdlib.h>
#include <string.h>

static bool is_none(const double *u) { return u[0] == 0 && u[1] == 0 && u[2] == 0; }

/* One frame. was: her pose; to: the same, to be changed. */
static void turn_all(const struct body *b, const struct w_figure *fig, const double *u, const struct posed *was, struct posed *to)
{
    struct quat rounds[WEIGHED_BONES];
    for (int k = 0; k < WEIGHED_BONES; k++) {
        const int bone = b->s.is[WEIGHED_PART[k]], on = k ? b->s.is[WEIGHED_PART[fig->parent[k]]] : -1;
        const struct quat above = k ? rounds[fig->parent[k]] : NO_TURN, local = both(k ? back(was->round[on]) : NO_TURN, was->round[bone]);
        rounds[k] = unit_quat(both(above, both(w_turn_of(w_vec(u + 3 + 3 * k)), local)));
        if (!is_none(u + 3 + 3 * k)) body_turn(to, bone, both(rounds[k], back(to->round[bone])));
    }
    if (!is_none(u)) { body_put_place(to, b->s.is[HIPS], plus(was->at[b->s.is[HIPS]], w_vec(u))); posed_follow(to); }
}

static bool store(const struct body *b, const struct moves *was, const struct moves *goes, int first, struct tracks *tracks, bool borrows, char *why)
{
    for (int i = 0; i < goes->bones; i++) for (int places = 0; places < 2; places++) {
        float *keys = NULL;
        for (int f = 0; (places ? goes->places[i] != NULL : goes->turns[i] != NULL) && f < goes->frames; f++) {
            if (places ? same_vec(was->places[i][f], goes->places[i][f]) : same_quat(was->turns[i][f], goes->turns[i][f])) continue;
            if (!keys && !(keys = tracks_keys(tracks, i, places ? TRACK_POSITION : TRACK_TURN))) {
                if (borrows) break;                          /* it comes from the dance of the default outfit, in which it is changed */
                return refuse(why, "the dance has nothing to move %s by.", b->s.names[i]);
            }
            float *k = keys + (size_t)(first + f) * (places ? 3 : 4);
            const struct vec p = places ? goes->places[i][f] : (struct vec){ 0 };
            const struct quat t = places ? NO_TURN : near_to(goes->turns[i][f], (struct quat){ k[0], k[1], k[2], k[3] });
            if (places) k[0] = (float)p.x, k[1] = (float)p.y, k[2] = (float)p.z;
            else k[0] = (float)t.x, k[1] = (float)t.y, k[2] = (float)t.z, k[3] = (float)t.w;
        }
    }
    return true;
}

void put_on_moves(const struct body *b, const struct w_figure *figure, const struct small_bones *small_ones, const double *is, const struct moves *was, struct moves *goes)
{
    int f;
#pragma omp parallel
    {
        struct posed before, p;
        struct quat *turns = room_for(b->s.count, sizeof *turns);
        posed_begin(&before, &b->s);
        posed_begin(&p, &b->s);
#pragma omp for schedule(static)
        for (f = 0; f < was->frames; f++) {
            const double *u = is + (size_t)f * NUMBERS;
            bool any = false;
            for (int i = 0; i < NUMBERS; i++) any |= u[i] != 0;
            if (!any) continue;
            posed_take(&before, was, f);
            posed_take(&p, was, f);
            memcpy(turns, p.turn, b->s.count * sizeof *turns);
            turn_all(b, figure, u, &before, &p);
            for (int limb = 0; limb < LIMB_KINDS; limb++) for (int side = 0; side < SIDES; side++) {
                small_follow(small_ones, limb, side, turns, &p);
                for (int s = 0, bone; small_is_on(small_ones, limb, side, s, &bone); s++) body_store(&p, bone, goes, f);
            }
            for (int w = 0; w < WEIGHED_BONES; w++) if (!w || !is_none(u + 3 + 3 * w)) body_store(&p, b->s.is[WEIGHED_PART[w]], goes, f);
        }
        posed_end(&before);
        posed_end(&p);
        free(turns);
    }
}

bool put_on(const struct body *b, const struct known *k, int her, const double *is, int first, struct tracks *tracks, bool borrows, char *why)
{
    const int n = k->w.frames;
    struct moves was, goes;
    body_take(b, first, n, &was);
    moves_copy(&was, 0, n, &goes);
    put_on_moves(b, &k->figures[her], small_learn(b), is + (size_t)her * n * NUMBERS, &was, &goes);
    const bool right = store(b, &was, &goes, first, tracks, borrows, why);
    moves_free(&was);
    moves_free(&goes);
    return right;
}
