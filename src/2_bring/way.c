/* way.c: the way of a body from one movement into another and back: softly, and with no foot that slides where it stands.
 * In:     how one dancer goes in some frames in both movements; how much of the other is there in each of them
 * Out:    how she goes: wholly as in the other movement where all of it is there
 * Test:   tests/2_bring/test_bring.c
 *
 * Both go on while the one becomes the other, so nothing stops or sets out for it. Hips and turns go over evenly. Each foot goes over by itself, by a step that src/2_change/feet.c
 * puts where the foot is in the air anyway in both movements, if there is such a place; and the leg bends for where the foot is. The hips are as high as that leaves her knees as they are
 * between the two. */
#include "way.h"
#include "agreed.h"
#include "even.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>

void way_begin(struct way *w, int count, int comes, int goes)
{
    *w = (struct way){ count, comes, goes, room_for(count, sizeof *w->share) };
    for (int f = 0; f < count; f++) w->share[f] = eased((double)f / comes) * eased((double)(count - 1 - f) / goes);
}
void way_end(struct way *w) { free(w->share); }

/* A turn and the rest of the round the other way about come to the same, but the way there does not: so the shorter one is taken where the other movement is wholly there, and kept from frame to frame from there on. */
static void mix_turns_of(const struct way *w, int bone, const struct danced *was, const struct danced *to, struct danced *goes)
{
    struct quat *by = room_for(w->count, sizeof *by);
    const int middle = w->count / 2;
    for (int f = 0; f < w->count; f++) by[f] = both(danced_at(to, f)[bone].turn, back(danced_at(was, f)[bone].turn));
    by[middle] = near_to(by[middle], NO_TURN);
    for (int f = middle + 1; f < w->count; f++) by[f] = near_to(by[f], f >= w->count - 1 - w->goes ? by[f - 1] : NO_TURN);
    for (int f = middle - 1; f >= 0; f--) by[f] = near_to(by[f], f <= w->comes ? by[f + 1] : NO_TURN);
    for (int f = 0; f < w->count; f++) {
        const struct quat before = danced_at(was, f)[bone].turn, there = danced_at(to, f)[bone].turn;
        danced_at(goes, f)[bone].turn = w->share[f] == 1 ? there : w->share[f] == 0 ? before : unit_quat(both(body_share(by[f], w->share[f]), before));
    }
    free(by);
}

static void see_feet(const struct way *w, const struct skeleton *s, const struct danced *m, struct foot_way feet[SIDES])
{
    struct posed p;
    posed_begin(&p, s);
    for (int side = 0; side < SIDES; side++) foot_way_begin(&feet[side], w->count);
    for (int f = 0; f < w->count; f++) {
        posed_anew(&p, m, f);
        for (int side = 0; side < SIDES; side++) {
            feet[side].ankle[f] = p.at[s->is[on_side(FOOT, side)]];
            feet[side].ball[f] = p.at[s->is[on_side(TOE, side)]];
            feet[side].turn[f] = p.round[s->is[on_side(FOOT, side)]];
        }
    }
    posed_end(&p);
}

/* A foot that is far from the floor in both all the way needs no step: it goes over evenly, as all of her does. */
static void in_the_air(const struct way *w, double ball_stands, const struct foot_way *was, const struct foot_way *would, const struct foot_way *evenly, struct foot_way *goes)
{
    static const double FAR_UP = 0.1;                /* m, of the ball of the foot */
    const struct frames ways[] = { { 1, w->comes }, { w->count - 1 - w->goes, w->count - 2 } };
    for (int way = 0; way < _countof(ways); way++) {
        double lowest = INFINITY;
        for (int f = ways[way].first; f <= ways[way].last; f++) lowest = fmin(lowest, fmin(was->ball[f].y, would->ball[f].y));
        for (int f = ways[way].first; lowest > ball_stands + FAR_UP && f <= ways[way].last; f++) { goes->ankle[f] = evenly->ankle[f]; goes->turn[f] = evenly->turn[f]; }
    }
}

/* Bends a leg for where its foot is, with the small bones round its joints. Gives back by how much it is too short, m. */
static double put_leg(const struct skeleton *s, const struct small_bones *small_ones, int side, const struct foot_way *to, int f, struct posed *p, struct danced *goes)
{
    const struct limb leg = limb_of(s, THIGH, side);
    const int bones[] = { leg.upper, leg.lower, leg.end };
    struct quat before[LIMB_JOINTS];
    small_joints(small_ones, LEGS, side, p, before);
    const double lacks = limb_put(p, leg, to->ankle[f]);
    p->turn[leg.end] = unit_quat(both(back(p->round[leg.lower]), near_to(to->turn[f], p->round[leg.end])));
    small_follow(small_ones, LEGS, side, before, p);
    for (int k = 0, bone; small_is_on(small_ones, LEGS, side, k, &bone); k++) danced_store(p, bone, goes, f);
    for (int k = 0; k < _countof(bones); k++) danced_store(p, bones[k], goes, f);
    posed_follow(p);
    return lacks;
}

/* How far a hip is from its foot. */
static double leg_goes(const struct skeleton *s, const struct posed *p, int side, struct vec ankle) { return long_is(minus(p->at[s->is[on_side(THIGH, side)]], ankle)); }

struct hips_down { double comes_down, least; };           /* m, of the hips: by how much they are to come down, and by how much at least so that both legs reach; below 0 if they rise */

/* Two who bounce at other times have their hips in the middle and their feet elsewhere, so that a knee would be straighter than in either. So each leg is to be as long as lies between both movements,
 * and what the leg asks for that she stands on counts. */
static struct hips_down legs_ask(const struct skeleton *s, const struct posed poses[2], const struct posed *now, const struct foot_way feet[SIDES], double share, int f)
{
    static const double AS_LOW = 0.03;               /* m; a foot that is so much higher than the other carries a third as much of her */
    static const double STRAIGHTEST = 0.9995;        /* of a leg's length; a little less than src/shared/bend.c lets it be, so that none falls short */
    double low = fmin(feet[LEFT].ankle[f].y, feet[RIGHT].ankle[f].y), sum = 0, all = 0, least = -s->leg;
    for (int side = 0; side < SIDES; side++) {
        const struct vec down = minus(now->at[s->is[on_side(THIGH, side)]], feet[side].ankle[f]);
        double is_long[2], carries = exp((low - feet[side].ankle[f].y) / AS_LOW), aside = down.x * down.x + down.z * down.z;
        for (int k = 0; k < 2; k++) is_long[k] = leg_goes(s, &poses[k], side, poses[k].at[s->is[on_side(FOOT, side)]]);
        const double leg = is_long[0] + (is_long[1] - is_long[0]) * share, reach = fmax(leg_long(s, side) * STRAIGHTEST, leg);
        sum += carries * (down.y - sqrt(fmax(leg * leg - aside, 0)));
        all += carries;
        least = fmax(least, down.y - sqrt(fmax(reach * reach - aside, 0)));
    }
    return (struct hips_down){ sum / all, least };
}

/* The same over all frames, a little evened, as what she stands on may change within a frame or two. */
static double *comes_down(const struct way *w, const struct skeleton *s, const struct danced *was, const struct danced *to, const struct danced *goes, const struct foot_way feet[SIDES])
{
    enum { EVENED = 3 };                             /* frames to each side */
    double *asked = room_for(w->count, sizeof *asked), *least = room_for(w->count, sizeof *least), *wide = room_for(w->count, sizeof *wide), *down = room_for(w->count, sizeof *down), weights[2 * EVENED + 1], all = 0;
    struct posed now, poses[2];
    posed_begin(&now, s);
    for (int k = 0; k < 2; k++) posed_begin(&poses[k], s);
    for (int f = 0; f < w->count; f++) {
        least[f] = -s->leg;
        if (w->share[f] == 1 || w->share[f] == 0) continue;
        posed_anew(&now, goes, f);
        posed_anew(&poses[0], was, f);
        posed_anew(&poses[1], to, f);
        const struct hips_down is = legs_ask(s, poses, &now, feet, w->share[f], f);
        asked[f] = is.comes_down;
        least[f] = is.least;
    }
    for (int k = -EVENED; k <= EVENED; k++) all += weights[k + EVENED] = 1 + cos(HALF_ROUND * k / (EVENED + 1));
    for (int k = 0; k <= 2 * EVENED; k++) weights[k] /= all;
    even_by(asked, w->count, 1, weights, EVENED, true, down);
    largest_near(least, w->count, 2 * EVENED + 1, wide);
    even_by(wide, w->count, 1, weights, EVENED, true, least);
    for (int f = 0; f < w->count; f++) down[f] = w->share[f] == 1 || w->share[f] == 0 ? 0 : fmax(down[f], least[f]);
    posed_end(&now);
    for (int k = 0; k < 2; k++) posed_end(&poses[k]);
    free(asked);
    free(least);
    free(wide);
    return down;
}

void way_lead(const struct way *w, const struct body *her, const struct small_bones *small_ones, const struct danced *was, const struct danced *to, struct danced *goes, struct way_told told[SIDES])
{
    const struct skeleton *s = &her->s;
    struct foot_way were[SIDES], would[SIDES], evenly[SIDES], feet[SIDES];
    bool *taken = room_for(w->count, sizeof *taken);
    struct posed p;
    for (int i = 0; i < s->count; i++) {
        if (goes->turned[i]) mix_turns_of(w, i, was, to, goes);
        for (int f = 0; goes->placed[i] && f < w->count; f++) {
            const struct vec there = danced_at(to, f)[i].place;
            danced_at(goes, f)[i].place = w->share[f] == 1 ? there : mix_vecs(danced_at(was, f)[i].place, there, w->share[f]);
        }
    }
    see_feet(w, s, was, were);
    see_feet(w, s, to, would);
    see_feet(w, s, goes, evenly);
    for (int side = 0; side < SIDES; side++) {
        const struct footing of = { .count = w->count, .leg = s->leg, .ball_stands = s->at[s->is[on_side(TOE, side)]].y, .share = w->share, .whole = { w->comes, w->count - 1 - w->goes }, .feet = FEET_GO_OVER };
        foot_way_begin(&feet[side], w->count);
        told[side] = (struct way_told){ .steps = foot_goes(&of, &were[side], &would[side], taken, &feet[side]).steps };
        in_the_air(w, of.ball_stands, &were[side], &would[side], &evenly[side], &feet[side]);
    }
    double *lower = comes_down(w, s, was, to, goes, feet);
    posed_begin(&p, s);
    for (int f = 1; f < w->count - 1; f++) {
        if (w->share[f] == 1) continue;              /* there the feet are where the other movement has them */
        posed_anew(&p, goes, f);
        body_put_place(&p, s->is[HIPS], minus(p.at[s->is[HIPS]], (struct vec){ 0, lower[f], 0 }));
        posed_follow(&p);
        danced_store(&p, s->is[HIPS], goes, f);
        for (int side = 0; side < SIDES; side++) told[side].short_by = fmax(told[side].short_by, put_leg(s, small_ones, side, &feet[side], f, &p, goes));
    }
    posed_end(&p);
    for (int side = 0; side < SIDES; side++) { foot_way_end(&were[side]); foot_way_end(&would[side]); foot_way_end(&evenly[side]); foot_way_end(&feet[side]); }
    free(lower);
    free(taken);
}
