/* way.c: the way of a body from one movement into another and back: softly, and with no foot that slides where it stands.
 * In:     how one dancer goes in some frames in both movements; how much of the other is there in each of them
 * Out:    how she goes: wholly as in the other movement where all of it is there
 * Test:   tests/2_bring/test_bring.c
 *
 * Both go on while the one becomes the other, so nothing stops or sets out for it. Hips and turns go over evenly. Each foot goes over by itself, by a step that src/2_change/feet.c
 * puts where the foot is in the air anyway in both movements, if there is such a place; and the leg bends for where the foot is. Between two poses a leg may be too short for
 * that, though it reaches in both: there the hips come down. */
#include "way.h"
#include "agreed.h"
#include "even.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

void way_begin(struct way *w, int count, int comes, int goes)
{
    *w = (struct way){ count, comes, goes, room_for(count, sizeof *w->share) };
    for (int f = 0; f < count; f++) w->share[f] = eased((double)f / comes) * eased((double)(count - 1 - f) / goes);
}
void way_end(struct way *w) { free(w->share); }

/* A turn and the rest of the round the other way about come to the same, but the way there does not: so the shorter one is taken where the other movement is wholly there, and kept from frame to frame from there on. */
static void mix_turns_of(const struct way *w, const struct quat *was, const struct quat *to, struct quat *goes)
{
    struct quat *by = room_for(w->count, sizeof *by);
    const int middle = w->count / 2;
    for (int f = 0; f < w->count; f++) by[f] = both(to[f], back(was[f]));
    by[middle] = near_to(by[middle], NO_TURN);
    for (int f = middle + 1; f < w->count; f++) by[f] = near_to(by[f], f >= w->count - 1 - w->goes ? by[f - 1] : NO_TURN);
    for (int f = middle - 1; f >= 0; f--) by[f] = near_to(by[f], f <= w->comes ? by[f + 1] : NO_TURN);
    for (int f = 0; f < w->count; f++) goes[f] = w->share[f] == 1 ? to[f] : w->share[f] == 0 ? was[f] : unit_quat(both(body_share(by[f], w->share[f]), was[f]));
    free(by);
}

static void see_feet(const struct way *w, const struct skeleton *s, const struct moves *m, struct foot_way feet[SIDES])
{
    struct posed p;
    posed_begin(&p, s);
    for (int side = 0; side < SIDES; side++) foot_way_begin(&feet[side], w->count);
    for (int f = 0; f < w->count; f++) {
        posed_take(&p, m, f);
        for (int side = 0; side < SIDES; side++) {
            feet[side].ankle[f] = p.at[s->is[on_side(FOOT, side)]];
            feet[side].ball[f] = p.at[s->is[on_side(TOE, side)]];
            feet[side].turn[f] = p.round[s->is[on_side(FOOT, side)]];
        }
    }
    posed_end(&p);
}

/* Bends a leg for where its foot is, with the small bones round its joints. Gives back by how much it is too short, m. */
static double put_leg(const struct skeleton *s, const struct small_bones *small_ones, int side, const struct foot_way *to, int f, struct posed *p, struct quat *turns, struct moves *goes)
{
    const struct limb leg = limb_of(s, THIGH, side);
    const int bones[] = { leg.upper, leg.lower, leg.end };
    memcpy(turns, p->turn, s->count * sizeof *turns);
    const double lacks = limb_put(p, leg, to->ankle[f]);
    p->turn[leg.end] = unit_quat(both(back(p->round[leg.lower]), near_to(to->turn[f], p->round[leg.end])));
    small_follow(small_ones, LEGS, side, turns, p);
    for (int k = 0, bone; small_is_on(small_ones, LEGS, side, k, &bone); k++) body_store(p, bone, goes, f);
    for (int k = 0; k < _countof(bones); k++) body_store(p, bones[k], goes, f);
    posed_follow(p);
    return lacks;
}

enum { DOWN = 8 };                                   /* frames in which hips come down for a leg that is too short, and rise again */

/* By how much a hip is too high for its foot, m; 0 if the leg reaches. */
static double too_high(const struct skeleton *s, const struct posed *p, int side, struct vec ankle)
{
    static const double STRAIGHTEST = 0.9995;        /* of a leg's length; a little less than src/shared/bend.c lets it be, so that none is left to fall short */
    const struct vec down = minus(p->at[s->is[on_side(THIGH, side)]], ankle);
    const double reach = leg_long(s, side) * STRAIGHTEST;
    return fmax(down.y - sqrt(fmax(reach * reach - down.x * down.x - down.z * down.z, 0)), 0);
}

/* By how much the hips come down in each frame, m: soon enough before, and so long after, that they never drop at once; and not at all where one of the two movements is wholly there. */
static double *comes_down(const struct way *w, const struct skeleton *s, const struct moves *goes, const struct foot_way feet[SIDES])
{
    double *lacks = room_for(w->count, sizeof *lacks), *wide = room_for(w->count, sizeof *wide), weights[2 * DOWN + 1], all = 0;
    struct posed p;
    posed_begin(&p, s);
    for (int f = 1; f < w->count - 1; f++) {
        if (w->share[f] == 1) continue;
        posed_take(&p, goes, f);
        for (int side = 0; side < SIDES; side++) lacks[f] = fmax(lacks[f], too_high(s, &p, side, feet[side].ankle[f]));
    }
    posed_end(&p);
    for (int k = -DOWN; k <= DOWN; k++) all += weights[k + DOWN] = 1 + cos(HALF_ROUND * k / (DOWN + 1));
    for (int k = 0; k <= 2 * DOWN; k++) weights[k] /= all;
    largest_near(lacks, w->count, 2 * DOWN + 1, wide);
    even_by(wide, w->count, 1, weights, DOWN, true, lacks);
    for (int f = 0; f < w->count; f++) {
        const int first = f <= w->comes ? 0 : w->count - 1 - w->goes, last = f <= w->comes ? w->comes : w->count - 1;    /* of the way that it is on */
        lacks[f] *= w->share[f] == 1 ? 0 : eased((double)(f - first) / DOWN) * eased((double)(last - f) / DOWN);
    }
    free(wide);
    return lacks;
}

void way_lead(const struct way *w, const struct body *her, const struct small_bones *small_ones, const struct moves *was, const struct moves *to, struct moves *goes, struct way_told told[SIDES])
{
    const struct skeleton *s = &her->s;
    struct foot_way were[SIDES], would[SIDES], feet[SIDES];
    struct quat *turns = room_for(s->count, sizeof *turns);
    bool *taken = room_for(w->count, sizeof *taken);
    struct posed p;
    for (int i = 0; i < s->count; i++) {
        if (goes->turns[i]) mix_turns_of(w, was->turns[i], to->turns[i], goes->turns[i]);
        for (int f = 0; goes->places[i] && f < w->count; f++) goes->places[i][f] = w->share[f] == 1 ? to->places[i][f] : mix_vecs(was->places[i][f], to->places[i][f], w->share[f]);
    }
    see_feet(w, s, was, were);
    see_feet(w, s, to, would);
    for (int side = 0; side < SIDES; side++) {
        const struct footing of = { .count = w->count, .leg = s->leg, .ball_stands = s->at[s->is[on_side(TOE, side)]].y, .share = w->share, .whole = { w->comes, w->count - 1 - w->goes }, .feet = FEET_GO_OVER };
        foot_way_begin(&feet[side], w->count);
        told[side] = (struct way_told){ .steps = foot_goes(&of, &were[side], &would[side], taken, &feet[side]).steps };
    }
    double *lower = comes_down(w, s, goes, feet);
    posed_begin(&p, s);
    for (int f = 1; f < w->count - 1; f++) {
        if (w->share[f] == 1) continue;              /* there the feet are where the other movement has them */
        posed_take(&p, goes, f);
        body_put_place(&p, s->is[HIPS], minus(p.at[s->is[HIPS]], (struct vec){ 0, lower[f], 0 }));
        posed_follow(&p);
        body_store(&p, s->is[HIPS], goes, f);
        for (int side = 0; side < SIDES; side++) told[side].short_by = fmax(told[side].short_by, put_leg(s, small_ones, side, &feet[side], f, &p, turns, goes));
    }
    posed_end(&p);
    for (int side = 0; side < SIDES; side++) { foot_way_end(&were[side]); foot_way_end(&would[side]); foot_way_end(&feet[side]); }
    free(lower);
    free(turns);
    free(taken);
}
